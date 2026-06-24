#include "RedisMgr.h"
#include "ConfigMgr.h"


RedisMgr::RedisMgr() {
	auto & gCfgMgr = ConfigMgr::Inst();
	//ConfigMgr gCgMgr;
	std::string host = gCfgMgr["Redis"]["host"];
	std::string port = gCfgMgr["Redis"]["port"];
	std::string	pwd = gCfgMgr["Redis"]["password"];
	_con_pool.reset(new RedisConPool(5, host.c_str(), std::stoi(port), pwd.c_str())); // 创建连接池对象，连接池大小为5
}

// 析构函数：目前的实现为空，资源的管理主要在Close方法中进行
RedisMgr::~RedisMgr()
{
}

// 连接Redis服务器
// 参数: host(服务器地址), port(端口号)
// 返回值: 连接成功返回true，失败返回false
//bool RedisMgr::Connect(const std::string& host, int port)
//{
//	auto connect = _con_pool->getConnection();
//	if (connect == nullptr) {
//		return false;
//	}
//	auto reply = redisConnect(host.c_str(), port);
//	// 检查连接对象是否为空，或者连接是否发生错误
//	if (connect != NULL && connect->err)
//	{
//		std::cout << "connect error " << connect->errstr << std::endl;
//		return false;
//	}
//	return true;
//}

// 获取指定Key的字符串值
// 参数: key(键名), value(用于接收获取到的值)
// 返回值: 获取成功返回true，失败返回false
bool RedisMgr::Get(const std::string& key, std::string& value)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});

	// 执行 GET 命令
	auto reply = (redisReply*)redisCommand(connect, "GET %s", key.c_str());
	
	// 如果返回值为NULL，说明网络可能断开或者命令执行失败
	if (reply == NULL) {
		std::cout << "[ GET  " << key << " ] failed" << std::endl;
		//freeReplyObject(reply); // 释放reply内存，避免内存泄漏
		return false;
	}

	// 验证返回的数据类型是否为字符串
	if (reply->type != REDIS_REPLY_STRING) {
		std::cout << "[ GET  " << key << " ] failed" << std::endl;
		freeReplyObject(reply);
		return false;
	}

	// 赋值给传出参数value
	value = reply->str;
	freeReplyObject(reply); // 成功获取后也要释放内存

	std::cout << "Succeed to execute command [ GET " << key << "  ]" << std::endl;
	_con_pool->returnConnection(connect);
	return true;
}

// 设置指定Key的字符串值
// 参数: key(键名), value(键值)
// 返回值: 设置成功返回true，失败返回false
bool RedisMgr::Set(const std::string& key, const std::string& value) {
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	// 执行SET命令
	auto reply = (redisReply*)redisCommand(connect, "SET %s %s", key.c_str(), value.c_str());

	// 如果返回NULL则说明命令执行失败
	if (NULL == reply)
	{
		std::cout << "Execut command [ SET " << key << "  " << value << " ] failure ! " << std::endl;
		//freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	// 检查返回值类型是否为状态类型（REDIS_REPLY_STATUS），且返回值内容是否为OK或ok
	if (!(reply->type == REDIS_REPLY_STATUS && (strcmp(reply->str, "OK") == 0 || strcmp(reply->str, "ok") == 0)))
	{
		std::cout << "Execut command [ SET " << key << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	// 执行成功，释放redisCommand执行后返回的redisReply所占用的内存
	freeReplyObject(reply);
	std::cout << "Execut command [ SET " << key << "  " << value << " ] success ! " << std::endl;
	_con_pool->returnConnection(connect);
	return true;
}

// 密码验证
// 参数: password(数据库密码)
// 返回值: 认证成功返回true，失败返回false
bool RedisMgr::Auth(const std::string& password)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		_con_pool->returnConnection(connect);
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	// 执行AUTH命令验证密码
	auto reply = (redisReply*)redisCommand(connect, "AUTH %s", password.c_str());
	
	// 判断返回类型是否为错误类型
	if (reply->type == REDIS_REPLY_ERROR) {
		std::cout << "认证失败" << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	else {
		// 认证成功 释放redisReply内存
		freeReplyObject(reply);
		std::cout << "认证成功" << std::endl;
		_con_pool->returnConnection(connect);
		return true;
	}
}

// 从List的左侧(头部)插入元素
// 参数: key(列表名), value(插入的值)
bool RedisMgr::LPush(const std::string& key, const std::string& value)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		_con_pool->returnConnection(connect);
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "LPUSH %s %s", key.c_str(), value.c_str());
	if (NULL == reply)
	{
		std::cout << "Execut command [ LPUSH " << key << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	// LPUSH 成功会返回整数（表示当前列表的长度），如果返回类型不是整数或小于等于0，即视为失败
	if (reply->type != REDIS_REPLY_INTEGER || reply->integer <= 0) {
		std::cout << "Execut command [ LPUSH " << key << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	std::cout << "Execut command [ LPUSH " << key << "  " << value << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 从List的左侧(头部)弹出元素
// 参数: key(列表名), value(弹出的值)
bool RedisMgr::LPop(const std::string& key, std::string& value) {
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		_con_pool->returnConnection(connect);
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	
	auto reply = (redisReply*)redisCommand(connect, "LPOP %s ", key.c_str());
	
	// 判断结果是否为空，或者是否为 Nil（代表列表为空或不存在）
	if (reply == nullptr || reply->type == REDIS_REPLY_NIL) {
		std::cout << "Execut command [ LPOP " << key << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	
	value = reply->str;
	std::cout << "Execut command [ LPOP " << key << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 从List的右侧(尾部)插入元素
// 参数: key(列表名), value(插入的值)
bool RedisMgr::RPush(const std::string& key, const std::string& value) {
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "RPUSH %s %s", key.c_str(), value.c_str());
	if (NULL == reply)
	{
		std::cout << "Execut command [ RPUSH " << key << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	// RPUSH 返回值为插入后列表的长度，需要是整型且大于0
	if (reply->type != REDIS_REPLY_INTEGER || reply->integer <= 0) {
		std::cout << "Execut command [ RPUSH " << key << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}

	std::cout << "Execut command [ RPUSH " << key << "  " << value << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 从List的右侧(尾部)弹出元素
// 参数: key(列表名), value(弹出的值)
bool RedisMgr::RPop(const std::string& key, std::string& value) {
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "RPOP %s ", key.c_str());
	
	// 判断结果是否为空，或者是否为 Nil（代表列表为空或不存在）
	if (reply == nullptr || reply->type == REDIS_REPLY_NIL) {
		std::cout << "Execut command [ RPOP " << key << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	
	value = reply->str;
	std::cout << "Execut command [ RPOP " << key << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 设置Hash表中的字段值
// 参数: key(哈希表名), hkey(字段名), value(字段值)
bool RedisMgr::HSet(const std::string& key, const std::string& hkey, const std::string& value) {
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return "";
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "HSET %s %s %s", key.c_str(), hkey.c_str(), value.c_str());
	
	// HSET 返回值为整型，代表新创建字段或更新已有字段的状态
	if (reply == nullptr || reply->type != REDIS_REPLY_INTEGER) {
		std::cout << "Execut command [ HSet " << key << "  " << hkey << "  " << value << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return "";
	}
	
	std::cout << "Execut command [ HSet " << key << "  " << hkey << "  " << value << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return "";
}

// 重载的HSet，支持存放二进制数据或指定长度的字符串 (规避中间的 '\0' 中断)
// 参数: key(哈希表名), hkey(字段名), hvalue(字段数据指针), hvaluelen(数据长度)
bool RedisMgr::HSet(const char* key, const char* hkey, const char* hvalue, size_t hvaluelen)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	// 使用 redisCommandArgv 构造命令，避免遇到特殊字符发生截断错误
	const char* argv[4];
	size_t argvlen[4];
	
	argv[0] = "HSET";
	argvlen[0] = 4;
	
	argv[1] = key;
	argvlen[1] = strlen(key);
	
	argv[2] = hkey;
	argvlen[2] = strlen(hkey);
	
	argv[3] = hvalue;
	argvlen[3] = hvaluelen;
	
	auto reply = (redisReply*)redisCommandArgv(connect, 4, argv, argvlen);
	if (reply == nullptr || reply->type != REDIS_REPLY_INTEGER) {
		std::cout << "Execut command [ HSet " << key << "  " << hkey << "  " << hvalue << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	std::cout << "Execut command [ HSet " << key << "  " << hkey << "  " << hvalue << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 获取Hash表中的特定字段值
// 参数: key(哈希表名), hkey(字段名)
// 返回值: 成功返回字符串结果，失败返回空字符串 ""
std::string RedisMgr::HGet(const std::string& key, const std::string& hkey)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return "";
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	// 同样使用 redisCommandArgv 提高安全性并保证处理含有空格的 key 等情况
	const char* argv[3];
	size_t argvlen[3];
	
	argv[0] = "HGET";
	argvlen[0] = 4;
	
	argv[1] = key.c_str();
	argvlen[1] = key.length();
	
	argv[2] = hkey.c_str();
	argvlen[2] = hkey.length();
	
	auto reply = (redisReply*)redisCommandArgv(connect, 3, argv, argvlen);
	
	// 判断返回是否为空或不存在 (Nil)
	if (reply == nullptr || reply->type == REDIS_REPLY_NIL) {
		freeReplyObject(reply);
		std::cout << "Execut command [ HGet " << key << " " << hkey << "  ] failure ! " << std::endl;
		return "";
	}

	std::string value = reply->str;
	freeReplyObject(reply);
	std::cout << "Execut command [ HGet " << key << " " << hkey << " ] success ! " << std::endl;
	_con_pool->returnConnection(connect);
	return value;
}

// 删除指定的键 
// 参数: key(要删除的键)
// 返回值: 成功删除返回true，键不存在或异常失败返回false
bool RedisMgr::Del(const std::string& key)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "DEL %s", key.c_str());
	
	// DEL 返回值为被删除key的数量，因此应该是整型
	if (reply == nullptr || reply->type != REDIS_REPLY_INTEGER) {
		std::cout << "Execut command [ Del " << key << " ] failure ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	
	std::cout << "Execut command [ Del " << key << " ] success ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 检查指定的Key是否存在
// 参数: key(要检查的键名)
// 返回值: 存在返回true，不存在返回false
bool RedisMgr::ExistsKey(const std::string& key)
{
	auto connect = _con_pool->getConnection();
	if (connect == nullptr) {
		return false;
	}
	Defer defer([&connect, this]() {
		_con_pool->returnConnection(connect);
		});
	auto reply = (redisReply*)redisCommand(connect, "exists %s", key.c_str());
	
	// EXISTS 命令返回整型，1表示存在，0表示不存在
	if (reply == nullptr || reply->type != REDIS_REPLY_INTEGER || reply->integer == 0) {
		std::cout << "Not Found [ Key " << key << " ]  ! " << std::endl;
		freeReplyObject(reply);
		_con_pool->returnConnection(connect);
		return false;
	}
	
	std::cout << " Found [ Key " << key << " ] exists ! " << std::endl;
	freeReplyObject(reply);
	_con_pool->returnConnection(connect);
	return true;
}

// 释放并关闭Redis连接
void RedisMgr::Close()
{	
	// 释放 hiredis 分配的上下文和底层套接字资源
	//redisFree(_connect);
	_con_pool->Close(); // 关闭连接池，释放所有连接资源
}
