#include "ChatServiceImpl.h"
#include "UserMgr.h"
#include "CSession.h"
#include <json/json.h>
#include <json/value.h>
#include <json/reader.h>
#include "RedisMgr.h"
#include "MysqlMgr.h"

ChatServiceImpl::ChatServiceImpl()
{

}

Status ChatServiceImpl::NotifyAddFriend(ServerContext* context, const AddFriendReq* request, AddFriendRsp* reply)
{
	// 判断目标用户是否在本服务器上（通过uid获取当前用户的session）
	auto touid = request->touid();
	auto session = UserMgr::GetInstance()->GetSession(touid);

	// 使用 Defer 技巧确保在函数退出时（无论是正常结束还是提早返回），都能正确设置响应(reply)字段
	Defer defer([request, reply]() {
		reply->set_error(ErrorCodes::Success);
		reply->set_applyuid(request->applyuid());
		reply->set_touid(request->touid());
		});

	// 用户如果不在线或者不在当前服务器，直接返回（可能在其他服务器或离线转由前端的其他逻辑处理）
	if (session == nullptr) {
		return Status::OK;
	}

	// 用户在当前服务器在线，通过长连接 session 直接发送通知给对方
	// 组装 JSON 格式的通知内容
	Json::Value  rtvalue;
	rtvalue["error"] = ErrorCodes::Success;
	rtvalue["applyuid"] = request->applyuid(); // 申请人的ID
	rtvalue["name"] = request->name();         // 申请人的名称
	rtvalue["desc"] = request->desc();         // 附加的验证信息/描述
	rtvalue["icon"] = request->icon();         // 申请人头像
	rtvalue["sex"] = request->sex();           // 申请人性别
	rtvalue["nick"] = request->nick();         // 申请人昵称

	std::string return_str = rtvalue.toStyledString();

	// 发送给目标用户，消息ID为 ID_NOTIFY_ADD_FRIEND_REQ
	session->Send(return_str, ID_NOTIFY_ADD_FRIEND_REQ);
	return Status::OK;
}

Status ChatServiceImpl::NotifyAuthFriend(ServerContext* context, const AuthFriendReq* request,
	AuthFriendRsp* reply) {
	// 获取目标用户(同意好友申请的那一方想要通知的人)和发送方(同意好友的人)的UID
	auto touid = request->touid();
	auto fromuid = request->fromuid();
	// 查找被通知方是否在当前服务器
	auto session = UserMgr::GetInstance()->GetSession(touid);

	// 同样使用 Defer 保证返回的 reply 总是被正确初始化
	Defer defer([request, reply]() {
		reply->set_error(ErrorCodes::Success);
		reply->set_fromuid(request->fromuid());
		reply->set_touid(request->touid());
		});

	// 用户不在线或不在当前服务器，直接返回
	if (session == nullptr) {
		return Status::OK;
	}

	// 组装验证通过的通知的 JSON 数据
	Json::Value  rtvalue;
	rtvalue["error"] = ErrorCodes::Success;
	rtvalue["fromuid"] = request->fromuid();
	rtvalue["touid"] = request->touid();

	// 拼接Redis中的用户信息Key
	std::string base_key = USER_BASE_INFO + std::to_string(fromuid);
	auto user_info = std::make_shared<UserInfo>();
	// 获取同意好友申请那一方的详细信息（先查Redis，查不到查MySQL）
	bool b_info = GetBaseInfo(base_key, fromuid, user_info);
	if (b_info) {
		// 查到了信息，完善 JSON 数据
		rtvalue["name"] = user_info->name;
		rtvalue["nick"] = user_info->nick;
		rtvalue["icon"] = user_info->icon;
		rtvalue["sex"] = user_info->sex;
	}
	else {
		// 信息获取失败，返回用户无效代号
		rtvalue["error"] = ErrorCodes::UidInvalid;
	}

	std::string return_str = rtvalue.toStyledString();

	// 将信息发送给被通知的用户
	session->Send(return_str, ID_NOTIFY_AUTH_FRIEND_REQ);
	return Status::OK;
}

Status ChatServiceImpl::NotifyTextChatMsg(::grpc::ServerContext* context,
	const TextChatMsgReq* request, TextChatMsgRsp* reply) {
	// 判断接收消息的目标用户是否在当前服务器
	auto touid = request->touid();
	auto session = UserMgr::GetInstance()->GetSession(touid);
	reply->set_error(ErrorCodes::Success);

	// 不在线直接返回成功(这里的grpc只是通知，如果不在线可能依赖后台的消息漫游/离线消息存储逻辑)
	if (session == nullptr) {
		return Status::OK;
	}

	// 在线，直接组装 JSON 推送给对方
	Json::Value  rtvalue;
	rtvalue["error"] = ErrorCodes::Success;
	rtvalue["fromuid"] = request->fromuid();
	rtvalue["touid"] = request->touid();

	// 将接收到的文本消息数组转换为 JSON 数组
	Json::Value text_array;
	for (auto& msg : request->textmsgs()) {
		Json::Value element;
		element["content"] = msg.msgcontent();
		element["msgid"] = msg.msgid();
		text_array.append(element);
	}
	rtvalue["text_array"] = text_array;

	std::string return_str = rtvalue.toStyledString();

	// 把实时聊天消息发给该用户
	session->Send(return_str, ID_NOTIFY_TEXT_CHAT_MSG_REQ);
	return Status::OK;
}


bool ChatServiceImpl::GetBaseInfo(std::string base_key, int uid, std::shared_ptr<UserInfo>& userinfo)
{
	// 优先查询 Redis 缓存中是否有该用户的信息
	std::string info_str = "";
	bool b_base = RedisMgr::GetInstance()->Get(base_key, info_str);
	if (b_base) {
		// Redis 命中缓存，解析 JSON 字符串
		Json::Reader reader;
		Json::Value root;
		reader.parse(info_str, root);
		userinfo->uid = root["uid"].asInt();
		userinfo->name = root["name"].asString();
		userinfo->pwd = root["pwd"].asString();
		userinfo->email = root["email"].asString();
		userinfo->nick = root["nick"].asString();
		userinfo->desc = root["desc"].asString();
		userinfo->sex = root["sex"].asInt();
		userinfo->icon = root["icon"].asString();
		std::cout << "user login uid is  " << userinfo->uid << " name  is "
			<< userinfo->name << " pwd is " << userinfo->pwd << " email is " << userinfo->email << endl;
	}
	else {
		// Redis 中没有查到，属于缓存未命中，需要兜底去查 MySQL 数据库
		std::shared_ptr<UserInfo> user_info = nullptr;
		user_info = MysqlMgr::GetInstance()->GetUser(uid);
		if (user_info == nullptr) {
			return false; // 数据库也没有此人，直接返回失败
		}

		userinfo = user_info;

		// 从数据库查到数据后，反向写回 Redis 缓存中，提高下次查询速度
		Json::Value redis_root;
		redis_root["uid"] = uid;
		redis_root["pwd"] = userinfo->pwd;
		redis_root["name"] = userinfo->name;
		redis_root["email"] = userinfo->email;
		redis_root["nick"] = userinfo->nick;
		redis_root["desc"] = userinfo->desc;
		redis_root["sex"] = userinfo->sex;
		redis_root["icon"] = userinfo->icon;
		// 存入Redis
		RedisMgr::GetInstance()->Set(base_key, redis_root.toStyledString());
	}
	
	// 补充缺失的返回语句
	return true;
}