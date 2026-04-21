#pragma once

#include "const.h"

class CServer : public std::enable_shared_from_this<CServer>
{
public:
	CServer(boost::asio::io_context& ioc, unsigned short& prot);
	void Start();
private:
	//声明acceptor, 以及用于事件循环的上下文iocontext, 和构造函数
	tcp::acceptor _acceptor;
	net::io_context& _ioc;
	boost::asio::ip::tcp::socket _socket;
};

