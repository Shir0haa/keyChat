#pragma once

#include "const.h"

// 前向声明HttpConnection类
class HttpConnection;

// 定义HTTP请求处理回调函数的类型
typedef std::function<void(std::shared_ptr<HttpConnection>)> HttpHandler;

// 继承自Singleton实现单例模式，用于注册和路由HTTP请求
class LogicSystem :public Singleton<LogicSystem>
{
	// 允许基类Singleton访问私有构造函数
	friend class Singleton<LogicSystem>;
public:
	~LogicSystem();

	// 处理GET请求，根据传入的URL查找并执行对应的处理函数
	bool HandleGet(std::string, std::shared_ptr<HttpConnection>);
	bool HandlePost(std::string, std::shared_ptr<HttpConnection>);

	// 注册GET请求路由，将URL路径与处理函数绑定
	void RegGet(std::string, HttpHandler handler);

	void RegPost(std::string, HttpHandler handler);
private:
	LogicSystem();

	// 存储POST请求的路由映射表 (URL -> 处理函数)
	std::map<std::string, HttpHandler> _post_handlers;

	// 存储GET请求的路由映射表 (URL -> 处理函数)
	std::map<std::string, HttpHandler> _get_handlers;
};
