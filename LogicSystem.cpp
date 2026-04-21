#include "LogicSystem.h"
#include "HttpConnection.h"
#include "VarifyGrpcClient.h"

LogicSystem::LogicSystem() {
	RegGet("/get_test", [](std::shared_ptr<HttpConnection> connection) {
		beast::ostream(connection->_response.body()) << "receive get_test req" << std::endl;
		int i = 0;
		for (auto elem : connection->_get_params) {
			i++;
			beast::ostream(connection->_response.body()) << "param " << i << ": " << "key is :" << elem.first << std::endl;
			beast::ostream(connection->_response.body()) << "value is :" << elem.second << std::endl;
		}
	});

	// 注册一个处理POST请求的回调函数，路径为 "/get_varifycode"
	RegPost("/get_varifycode", [](std::shared_ptr<HttpConnection> connection) {
		// 1. 获取请求体中的数据，并将其转换为字符串
		auto body_str = boost::beast::buffers_to_string(connection->_request.body().data());
		std::cout << "receive body is " << body_str << std::endl;
		
		// 2. 设置HTTP响应的Content-Type头部为 "text/json"，告知客户端返回的是JSON数据
		connection->_response.set(http::field::content_type, "text/json");
		
		Json::Value root;         // 用于构建响应的JSON对象
		Json::Reader reader;      // JSON数据解析器
		Json::Value src_root;     // 用于存储从请求体解析出的JSON数据
		
		// 3. 尝试将字符串 body_str 解析为 src_root JSON对象
		bool parse_success = reader.parse(body_str, src_root);
		
		// 4. 解析失败的错误处理	
		if (!parse_success) {
			std::cout << "Failed to parse JSON data!" << std::endl;
			// 设置错误响应报文，错误码为 Error_Json
			root["error"] = ErrorCodes::Error_Json;
			// 将响应JSON对象转换为格式化的字符串
			std::string jsonstr = root.toStyledString();
			// 将响应字符串写入HTTP连接的响应体中
			beast::ostream(connection->_response.body()) << jsonstr;
			return true; // 返回true表示处理完成
		}

		// 5. 解析成功后的处理逻辑
		// 提取客户端发送的JSON中所包含的 "email" 字段
		auto email = src_root["email"].asString();
		GetVarifyRsp rsp = VarifyGrpcClient::GetInstance()->GetVarifyCode(email); // 调用 gRPC 客户端获取验证码，传入邮箱地址
		std::cout << "email is " << email << std::endl;
		
		// 构建成功状态的响应JSON对象
		root["error"] = 0;                     // 0 通常代表成功
		root["email"] = src_root["email"];     // 原样返回邮箱地址
		
		// 将最终构建的JSON转换为对象写入响应体中
		std::string jsonstr = root.toStyledString();
		beast::ostream(connection->_response.body()) << jsonstr;
		
		return true; // 返回true表示请求处理完成
		});
}


LogicSystem::~LogicSystem()
{
}

bool LogicSystem::HandleGet(std::string path, std::shared_ptr<HttpConnection> con)
{
	if (_get_handlers.find(path) == _get_handlers.end()) {
		return false;
	}

	_get_handlers[path](con);
	return true;
}

bool LogicSystem::HandlePost(std::string path, std::shared_ptr<HttpConnection> con) {
	if (_post_handlers.find(path) == _post_handlers.end()) {
		return false;
	}

	_post_handlers[path](con);
	return true;
}

void LogicSystem::RegGet(std::string url, HttpHandler handler)
{
    _get_handlers.insert(make_pair(url, handler));
}

void LogicSystem::RegPost(std::string url, HttpHandler handler) {
	_post_handlers.insert(make_pair(url, handler));
}