	#pragma once
	#include "const.h"
	#include "Singleton.h"
	#include "ConfigMgr.h"
	#include <grpcpp/grpcpp.h> 
	#include "message.grpc.pb.h"
	#include "message.pb.h"
	#include <queue>

	using grpc::Channel;
	using grpc::Status;
	using grpc::ClientContext;

	using message::AddFriendReq;
	using message::AddFriendRsp;

	using message::GetChatServerRsp;
	using message::LoginRsp;
	using message::LoginReq;
	using message::ChatService;

	// gRPC 聊天服务连接池类
	class ChatConPool {
	public:
		// 构造函数，初始化并预创建指定数量的 gRPC 连接
		ChatConPool(size_t poolSize, std::string host, std::string port)
			: poolSize_(poolSize), host_(host), port_(port), b_stop_(false) {
			for (size_t i = 0; i < poolSize_; ++i) {

				std::shared_ptr<Channel> channel = grpc::CreateChannel(host + ":" + port,
					grpc::InsecureChannelCredentials());

				connections_.push(ChatService::NewStub(channel));
			}
		}

		// 析构函数，安全关闭并清空连接池
		~ChatConPool() {
			std::lock_guard<std::mutex> lock(mutex_);
			Close();
			while (!connections_.empty()) {
				connections_.pop();
			}
		}

		// 获取一个 gRPC 连接。如果连接池为空则阻塞等待
		std::unique_ptr<ChatService::Stub> getConnection() {
			std::unique_lock<std::mutex> lock(mutex_);
			cond_.wait(lock, [this] {
				if (b_stop_) {
					return true;
				}
				return !connections_.empty();
				});
			// 如果连接池已停止，则直接返回空指针
			if (b_stop_) {
				return  nullptr;
			}
			auto context = std::move(connections_.front());
			connections_.pop();
			return context;
		}

		// 将使用完毕的连接归还到连接池中，并唤醒一个等待的线程
		void returnConnection(std::unique_ptr<ChatService::Stub> context) {
			std::lock_guard<std::mutex> lock(mutex_);
			if (b_stop_) {
				return;
			}
			connections_.push(std::move(context));
			cond_.notify_one();
		}

		// 关闭连接池，设置停止标记并唤醒所有等待的线程
		void Close() {
			b_stop_ = true;
			cond_.notify_all();
		}

	private:
		std::atomic<bool> b_stop_; // 停止标记
		size_t poolSize_;          // 连接池大小
		std::string host_;         // 服务端主机名或IP
		std::string port_;         // 服务端端口号
		std::queue<std::unique_ptr<ChatService::Stub>> connections_; // 存放 gRPC 存根的队列
		std::mutex mutex_;         // 互斥锁，保护连接池的并发访问
		std::condition_variable cond_; // 条件变量，用于等待可用连接
	};

	// 聊天服务的 gRPC 客户端，单例模式设计
	class ChatGrpcClient : public Singleton<ChatGrpcClient>
	{
		friend class Singleton<ChatGrpcClient>;
	public:
		~ChatGrpcClient() {

		}

		// 发送添加好友通知的 gRPC 请求
		AddFriendRsp NotifyAddFriend(const AddFriendReq& req);

	private:
		ChatGrpcClient();
		// 存储不同主机/端口对应的连接池映射
		std::unordered_map<std::string, std::unique_ptr<ChatConPool>> _pools;
	};


