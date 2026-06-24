	#pragma once
	#include "const.h"
	#include "Singleton.h"
	#include "ConfigMgr.h"
	#include <grpcpp/grpcpp.h> 
	#include "message.grpc.pb.h"
	#include "message.pb.h"
	#include <queue>
	#include "data.h"
	#include <json/json.h>
	#include <json/value.h>
	#include <json/reader.h>

	using grpc::Channel;
	using grpc::Status;
	using grpc::ClientContext;

	// 引入Protobuf生成的消息类型
	using message::AddFriendReq;
	using message::AddFriendRsp;

	using message::AuthFriendReq;
	using message::AuthFriendRsp;

	using message::GetChatServerRsp;
	using message::LoginRsp;
	using message::LoginReq;
	using message::ChatService;

	using message::TextChatMsgReq;
	using message::TextChatMsgRsp;
	using message::TextChatData;

	// Chat服务的gRPC连接池类，用于复用连接提高性能
	class ChatConPool {
	public:
		// 构造函数，初始化指定数量的gRPC连接(Stub)
		ChatConPool(size_t poolSize, std::string host, std::string port)
			: poolSize_(poolSize), host_(host), port_(port), b_stop_(false) {
			for (size_t i = 0; i < poolSize_; ++i) {
				// 创建无安全认证的gRPC通道
				std::shared_ptr<Channel> channel = grpc::CreateChannel(host + ":" + port,
					grpc::InsecureChannelCredentials());

				// 将创建的Stub存入队列
				connections_.push(ChatService::NewStub(channel));
			}
		}

		// 析构函数，释放所有连接
		~ChatConPool() {
			std::lock_guard<std::mutex> lock(mutex_);
			Close();
			while (!connections_.empty()) {
				connections_.pop();
			}
		}

		// 从连接池中获取一个连接
		std::unique_ptr<ChatService::Stub> getConnection() {
			std::unique_lock<std::mutex> lock(mutex_);
			// 如果连接池为空且未停止，则阻塞等待
			cond_.wait(lock, [this] {
				if (b_stop_) {
					return true;
				}
				return !connections_.empty();
				});
		
			// 如果已停止，则直接返回空指针
			if (b_stop_) {
				return  nullptr;
			}
		
			// 取出队首的连接并返回
			auto context = std::move(connections_.front());
			connections_.pop();
			return context;
		}

		// 将使用完毕的连接归还到连接池
		void returnConnection(std::unique_ptr<ChatService::Stub> context) {
			std::lock_guard<std::mutex> lock(mutex_);
			if (b_stop_) {
				return;
			}
			connections_.push(std::move(context));
			cond_.notify_one(); // 唤醒一个等待获取连接的线程
		}

		// 关闭连接池，唤醒所有等待的线程
		void Close() {
			b_stop_ = true;
			cond_.notify_all();
		}

	private:
		atomic<bool> b_stop_; // 停止标志位
		size_t poolSize_;     // 连接池大小
		std::string host_;    // 服务器IP
		std::string port_;    // 服务器端口
		std::queue<std::unique_ptr<ChatService::Stub> > connections_; // 存放Stub的队列
		std::mutex mutex_;    // 互斥锁，保护队列
		std::condition_variable cond_; // 条件变量，用于阻塞和唤醒
	};

	// 聊天gRPC客户端类，单例模式设计
	class ChatGrpcClient :public Singleton<ChatGrpcClient>
	{
		friend class Singleton<ChatGrpcClient>;
	public:
		~ChatGrpcClient() {

		}

		// 封装的gRPC远程调用接口
		// 通知添加好友
		AddFriendRsp NotifyAddFriend(std::string server_ip, const AddFriendReq& req);
		// 通知好友认证(同意/拒绝)
		AuthFriendRsp NotifyAuthFriend(std::string server_ip, const AuthFriendReq& req);
		// 获取用户基础信息
		bool GetBaseInfo(std::string base_key, int uid, std::shared_ptr<UserInfo>& userinfo);
		// 发送文本聊天消息
		TextChatMsgRsp NotifyTextChatMsg(std::string server_ip, const TextChatMsgReq& req, const Json::Value& rtvalue);
	
	private:
		ChatGrpcClient(); // 私有化构造函数，限制只能通过单例获取
	
		// 按服务器IP维护的不同缓存连接池集合
		// key: 服务器IP, value: 该服务器对应的连接池对象
		unordered_map<std::string, std::unique_ptr<ChatConPool>> _pools;
	};


