//File: HttpConnection.cpp

#include "HttpConnection.h"
#include "LogicSystem.h"

//移动构造
HttpConnection::HttpConnection(boost::asio::io_context& ioc)
	: _socket(ioc) {
}

void HttpConnection::Start()
{
	// 使用 shared_from_this() 获取当前对象的智能指针，延长生命周期,
	// 防止在异步回调执行之前当前对象就被销毁了
	auto self = shared_from_this();

	// 发起异步读取操作：从 _socket 读取数据放入 _buffer，并解析成 HTTP 请求 _request
	// 当读取完成或发生错误时，会触发传入的 lambda 回调函数
	http::async_read(_socket, _buffer, _request, [self](beast::error_code ec, std::size_t bytes_transferred) {
		try {
			// 检查是否在读取过程中发生了错误（例如连接断开）
			if (ec) {
				std::cout << "http read err is " << ec.what() << std::endl;
				return; // 发生错误则直接返回，不再继续处理
			}

			// 处理读到的数据
			// 忽略 bytes_transferred 变量
			boost::ignore_unused(bytes_transferred);
			
			// 调用自定义的函数处理 HTTP 请求具体逻辑
			self->HandleReq();
			
			// 检查并设置超时/截止时间，防止恶意连接或半挂起连接占用资源
			self->CheckDeadline();
		}
		catch (std::exception& exp) {
			// 捕获处理请求过程中抛出的任何标准异常，防止程序崩溃
			std::cout << "exception is " << exp.what() << std::endl;
		}
		});
}

void HttpConnection::HandleReq() {
	// 设置 HTTP 响应的版本与请求版本保持一致
	_response.version(_request.version());
	// 设置为短连接，即响应完成后自动断开底层 TCP 连接
	_response.keep_alive(false);

	// 处理 GET 请求
	if (_request.method() == http::verb::get) {
		// 将 GET 请求的路由处理委托给 LogicSystem 单例
		// 传入请求的目标路径和当前连接对象的共享指针（用于在异步回调中继续操作该连接）
		PreParseGetParam(); // 预解析 GET 请求的 URL 和参数，方便后续处理
		bool success = LogicSystem::GetInstance()->HandleGet(_get_url, shared_from_this());

		// 如果没有找到对应的路由处理逻辑
		if (!success) {
			// 设置 HTTP 状态码为 404 Not Found
			_response.result(http::status::not_found);
			// 设置 HTTP 响应头 Content-Type 为普通文本
			_response.set(http::field::content_type, "text/plain");
			// 将错误提示信息写入响应体
			beast::ostream(_response.body()) << "url not found\r\n";
			// 异步发送响应给客户端
			WriteResponse();
			return;
		}
		// 此处设置 HTTP 状态码为 200 OK
		_response.result(http::status::ok);
		// 设置 HTTP 响应头 Server 字段
		_response.set(http::field::server, "GateServer");
		// 异步发送响应给客户端
		WriteResponse();
		return;
	}
	// 处理 POST 请求
	if (_request.method() == http::verb::post) {
		bool success = LogicSystem::GetInstance()->HandlePost(_request.target(), shared_from_this());
		if (!success) {
			_response.result(http::status::not_found);
			_response.set(http::field::content_type, "text/plain");
			beast::ostream(_response.body()) << "url not found\r\n";
			WriteResponse();
			return;
		}

		_response.result(http::status::ok);
		_response.set(http::field::server, "GateServer");
		WriteResponse();
		return;
	}
}

void HttpConnection::WriteResponse() {
	// 获取当前对象的智能指针，延长生命周期，确保在异步回调执行时对象依然存在
	auto self = shared_from_this();
	
	// 根据响应体(body)的大小，自动设置 HTTP 响应头部的 Content-Length 字段
	_response.content_length(_response.body().size());
	
	// 发起异步写操作，将构造好的 _response 发送给客户端
	http::async_write(
		_socket,
		_response,
		[self](beast::error_code ec, std::size_t)
		{
			// 异步发送完成后，优雅地关闭 socket 的发送端 (半关闭)
			// 这样客户端会收到 EOF，表明数据已经发送完毕
			self->_socket.shutdown(tcp::socket::shutdown_send, ec);
			
			// 响应已成功发送，取消与该连接关联的超时定时器
			self->deadline.cancel();
		});
}

void HttpConnection::CheckDeadline() {
	auto self = shared_from_this();
	deadline.async_wait([self](beast::error_code ec) {
		if (!ec) {
			// 如果定时器到期且没有被取消，说明连接超时了
			self->_socket.close(ec); // 关闭连接
		}
		});
}

//十进制转化为十六进制
unsigned char ToHex(unsigned char x)
{
	return  x > 9 ? x + 55 : x + 48;
}

//十六进制转化为十进制
unsigned char FromHex(unsigned char x)
{
	unsigned char y;
	if (x >= 'A' && x <= 'Z') y = x - 'A' + 10;
	else if (x >= 'a' && x <= 'z') y = x - 'a' + 10;
	else if (x >= '0' && x <= '9') y = x - '0';
	else assert(0);
	return y;
}

//URL编码函数，将字符串中的特殊字符转换为%加两位十六进制表示的形式
std::string UrlEncode(const std::string& str)
{
	std::string strTemp = "";
	size_t length = str.length();
	for (size_t i = 0; i < length; i++)
	{
		//判断是否仅有数字和字母构成
		if (isalnum((unsigned char)str[i]) ||
			(str[i] == '-') ||
			(str[i] == '_') ||
			(str[i] == '.') ||
			(str[i] == '~'))
			strTemp += str[i];
		else if (str[i] == ' ') //为空字符
			strTemp += "+";
		else
		{
			//其他字符需要提前加%并且高四位和低四位分别转为16进制
			strTemp += '%';
			strTemp += ToHex((unsigned char)str[i] >> 4);
			strTemp += ToHex((unsigned char)str[i] & 0x0F);
		}
	}
	return strTemp;
}

//解码URL编码的字符串，将%加两位十六进制表示的形式转换回原始字符
std::string UrlDecode(const std::string& str)
{
	std::string strTemp = "";
	size_t length = str.length();
	for (size_t i = 0; i < length; i++)
	{
		//还原+为空
		if (str[i] == '+') strTemp += ' ';
		//遇到%将后面的两个字符从16进制转为char再拼接
		else if (str[i] == '%')
		{
			assert(i + 2 < length);
			unsigned char high = FromHex((unsigned char)str[++i]);
			unsigned char low = FromHex((unsigned char)str[++i]);
			strTemp += high * 16 + low;
		}
		else strTemp += str[i];
	}
	return strTemp;
}

void HttpConnection::PreParseGetParam() {
	// 提取 URI  
	auto uri = _request.target();
	// 查找查询字符串的开始位置（即 '?' 的位置）  
	auto query_pos = uri.find('?');
	if (query_pos == std::string::npos) {
		_get_url = uri;
		return;
	}

	_get_url = uri.substr(0, query_pos);
	std::string query_string = uri.substr(query_pos + 1);
	std::string key;
	std::string value;
	size_t pos = 0;
	while ((pos = query_string.find('&')) != std::string::npos) {
		auto pair = query_string.substr(0, pos);
		size_t eq_pos = pair.find('=');
		if (eq_pos != std::string::npos) {
			key = UrlDecode(pair.substr(0, eq_pos)); // 假设有 url_decode 函数来处理URL解码  
			value = UrlDecode(pair.substr(eq_pos + 1));
			_get_params[key] = value;
		}
		query_string.erase(0, pos + 1);
	}
	// 处理最后一个参数对（如果没有 & 分隔符）  
	if (!query_string.empty()) {
		size_t eq_pos = query_string.find('=');
		if (eq_pos != std::string::npos) {
			key = UrlDecode(query_string.substr(0, eq_pos));
			value = UrlDecode(query_string.substr(eq_pos + 1));
			_get_params[key] = value;
		}
	}
}