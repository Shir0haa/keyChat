#pragma once

#include <grpcpp/grpcpp.h>
#include "message.grpc.pb.h"
#include "const.h"
#include "Singleton.h"

using grpc::Channel;
using grpc::Status;
using grpc::ClientContext;

using message::GetVarifyReq;
using message::GetVarifyRsp;
using message::VarifyService;

class RPConPool {
public:
    RPConPool(size_t poolSize, std::string host, std::string port)
        : poolSize_(poolSize), host_(host), port_(port), b_stop_(false) {

        for (size_t i = 0; i < poolSize_; ++i) {
            std::shared_ptr<Channel> channel = grpc::CreateChannel(host + ":" + port,
                grpc::InsecureChannelCredentials());
            connections_.push(VarifyService::NewStub(channel));
        }

        //std::cout << "RPConPool constructor: host = '" << host_ << "', port = '" << port_ << "'" << std::endl;

        //for (size_t i = 0; i < poolSize_; ++i) {
        //    std::string addr = host_ + ":" + port_;
        //    std::shared_ptr<Channel> channel = grpc::CreateChannel(addr, grpc::InsecureChannelCredentials());
        //    // 等待短时间看 channel 是否就绪（便于早期发现连接问题）
        //    if (!channel->WaitForConnected(std::chrono::system_clock::now() + std::chrono::seconds(2))) {
        //        std::cerr << "Warning: channel to " << addr << " not READY after 2s" << std::endl;
        //    }
        //    else {
        //        std::cout << "Channel to " << addr << " READY" << std::endl;
        //    }
        //    connections_.push(VarifyService::NewStub(channel));
        //}



    }
    ~RPConPool() {
        std::lock_guard<std::mutex> lock(mutex_);
        Close();
        while (!connections_.empty()) {
            connections_.pop();
        }
    }
    std::unique_ptr<VarifyService::Stub> getConnection() {
        std::unique_lock<std::mutex> lock(mutex_);
        cond_.wait(lock, [this] {
            if (b_stop_) {
                return true;
            }
            return !connections_.empty();
            });
        //如果停止则直接返回空指针
        if (b_stop_) {
            return  nullptr;
        }
        auto context = std::move(connections_.front());
        connections_.pop();
        return context;
    }
    void returnConnection(std::unique_ptr<VarifyService::Stub> context) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (b_stop_) {
            return;
        }
        connections_.push(std::move(context));
        cond_.notify_one();
    }
    void Close() {
        b_stop_ = true;
        cond_.notify_all();
    }
private:
    std::atomic<bool> b_stop_;
    size_t poolSize_;
    std::string host_;
    std::string port_;
    std::queue<std::unique_ptr<VarifyService::Stub>> connections_;
    std::mutex mutex_;
    std::condition_variable cond_;
};

/**
 * @brief 验证码 gRPC 客户端类，采用单例模式设计
 * 负责与后端的 Verification gRPC 服务进行通信，例如请求发送验证码
 */
class VarifyGrpcClient : public Singleton<VarifyGrpcClient>
{
	friend class Singleton<VarifyGrpcClient>;

public:
	/**
	 * @brief 获取验证码
	 * 
	 * 向 gRPC 服务端发送获取验证码的请求
	 * 
	 * @param email 目标用户的邮箱地址
	 * @return GetVarifyRsp 包含服务端响应结果或错误码的对象
	 */
	GetVarifyRsp GetVarifyCode(std::string email) {
		ClientContext context;
		GetVarifyReq request;
		GetVarifyRsp reply;
		request.set_email(email);
		auto stub = pool_->getConnection();

		// 调用 gRPC 存根方法与服务端通信
		Status status = stub->GetVarifyCode(&context, request, &reply);

		if (status.ok()) {
			pool_->returnConnection(std::move(stub));  
			return reply;
		}
		else {
            pool_->returnConnection(std::move(stub));
			reply.set_error(ErrorCodes::RPCFailed);
			return reply;
		}

       /*auto stub = pool_->getConnection();
        if (!stub) {
            std::cerr << "GetVarifyCode: getConnection returned null stub" << std::endl;
            reply.set_error(ErrorCodes::RPCFailed);
            return reply;
        }

        Status status = stub->GetVarifyCode(&context, request, &reply);

        if (!status.ok()) {
            std::cerr << "GetVarifyCode: RPC failed: code=" << static_cast<int>(status.error_code())
                << " msg=" << status.error_message() << std::endl;
            pool_->returnConnection(std::move(stub));
            reply.set_error(ErrorCodes::RPCFailed);
            return reply;
        }

        pool_->returnConnection(std::move(stub));*/

	}
private:
	/*VarifyGrpcClient() {
		std::shared_ptr<Channel> channel = grpc::CreateChannel("127.0.0.1:50051", grpc::InsecureChannelCredentials());
		stub_ = VarifyService::NewStub(channel);
	}*/
	//std::unique_ptr<VarifyService::Stub> stub_;
    VarifyGrpcClient();
	std::unique_ptr<RPConPool> pool_;

};

