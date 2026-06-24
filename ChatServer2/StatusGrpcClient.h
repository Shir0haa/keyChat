#pragma once
#include "const.h"
#include "Singleton.h"
#include "ConfigMgr.h"
#include "message.grpc.pb.h"
#include "message.pb.h"
#include <grpcpp/grpcpp.h>
#include <queue>
#include <condition_variable>

using grpc::Channel;
using grpc::Status;
using grpc::ClientContext;

using message::GetChatServerReq;
using message::GetChatServerRsp;
using message::LoginRsp;
using message::LoginReq;
using message::StatusService;

// RPC 状态服务连接池类，管理与 StatusServer 的 gRPC 连接
class StatusConPool {
public:
	// 构造函数：初始化特定数量的 gRPC 连接
	StatusConPool(size_t poolSize, std::string host, std::string port)
		: poolSize_(poolSize), host_(host), port_(port), b_stop_(false) {
		for (size_t i = 0; i < poolSize_; ++i) {
			// 创建针对目标地址的非加密通道
			std::shared_ptr<Channel> channel = grpc::CreateChannel(host + ":" + port,
				grpc::InsecureChannelCredentials());
			// 基于通道创建存根（Stub），存入连接队列
			connections_.push(StatusService::NewStub(channel));
		}
	}

	// 析构函数：释放所有连接并关闭连接池
	~StatusConPool() {
		std::lock_guard<std::mutex> lock(mutex_);
		Close();
		while (!connections_.empty()) {
			connections_.pop();
		}
	}

	// 获取一个可用的连接
	std::unique_ptr<StatusService::Stub> getConnection() {
		std::unique_lock<std::mutex> lock(mutex_);
		// 等待有可用连接或者连接池被要求停止
		cond_.wait(lock, [this] {
			if (b_stop_) {
				return true;
			}
			return !connections_.empty();
			});
		// 如果停止则直接返回空指针
		if (b_stop_) {
			return nullptr;
		}
		// 取出队头连接并从队列中移除
		auto context = std::move(connections_.front());
		connections_.pop();
		return context;
	}

	// 归还使用完毕的连接
	void returnConnection(std::unique_ptr<StatusService::Stub> context) {
		std::lock_guard<std::mutex> lock(mutex_);
		// 如果连接池已停止，不再接受归还
		if (b_stop_) {
			return;
		}
		// 将连接重新加入队列并唤醒一个等待的线程
		connections_.push(std::move(context));
		cond_.notify_one();
	}

	// 标记停止运作，唤醒所有阻塞在 wait 的线程
	void Close() {
		b_stop_ = true;
		cond_.notify_all();
	}

private:
	atomic<bool> b_stop_; // 停止标记
	size_t poolSize_;     // 连接池大小
	std::string host_;    // 服务器 IP / 域名
	std::string port_;    // 服务器端口
	std::queue<std::unique_ptr<StatusService::Stub>> connections_; // 连接存根队列
	std::mutex mutex_;            // 互斥锁，用于保护队列和条件变量
	std::condition_variable cond_;// 条件变量，用于同步连接的获取和归还
};

// StateServer 的 gRPC 客户端实现类，采用单例模式
class StatusGrpcClient : public Singleton<StatusGrpcClient>
{
	friend class Singleton<StatusGrpcClient>;
public:
	~StatusGrpcClient() {

	}
	
	// 请求分配可用的聊天服务器
	GetChatServerRsp GetChatServer(int uid);
	
	// 在状态服务器上完成客户端的登录验证
	LoginRsp Login(int uid, std::string token);
	
private:
	// 私有化构造函数（单例模式要求）
	StatusGrpcClient();
	std::unique_ptr<StatusConPool> pool_; // 保存连接池示例指针
};



