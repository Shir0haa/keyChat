#pragma once

#include "const.h"

//HttpConnection 类是一个继承自 std::enable_shared_from_this 的类，用于管理 HTTP 连接的生命周期和共享指针。
class HttpConnection : public std::enable_shared_from_this<HttpConnection>
{
public:
	friend class LogicSystem;
	HttpConnection(boost::asio::io_context & ioc);
	void Start();
	tcp::socket& GetSocket() { return _socket; }
private:
	void CheckDeadline();
	void WriteResponse();
	void HandleReq();
	void PreParseGetParam();

	std::string _get_url;
	std::unordered_map<std::string, std::string> _get_params;
	tcp::socket _socket; // 用于与客户端进行通信的 TCP 套接字

	beast::flat_buffer _buffer{ 8192 }; // 用于存储从客户端接收的数据的缓冲区
	http::request<http::dynamic_body> _request; // 用于存储解析后的 HTTP 请求
	http::response<http::dynamic_body> _response; // 用于存储要发送给客户端的 HTTP 响应
	
	net::steady_timer deadline{
		_socket.get_executor(), std::chrono::seconds(60)
	}; 
};

