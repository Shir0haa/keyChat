#pragma once
#include <vector>
#include <boost/asio.hpp>
// 包含 work_guard 库，用于防止 io_context 过早退出
#include <boost/asio/executor_work_guard.hpp>
#include "Singleton.h"

// AsioIOServicePool 线程池类，继承自单例模板
class AsioIOServicePool :public Singleton<AsioIOServicePool>
{
    // 将 Singleton 声明为友元类，以便其能调用私有构造函数
    friend Singleton<AsioIOServicePool>;
public:
    // 为 boost::asio::io_context 定义别名
    using IOService = boost::asio::io_context;
    // 为 executor_work_guard 定义别名
	using Work = boost::asio::executor_work_guard<IOService::executor_type>;
    // 定义指向 Work 的独占智能指针类型
    using WorkPtr = std::unique_ptr<Work>;

    // 析构函数
    ~AsioIOServicePool();
    // 禁用拷贝构造函数，确保单例唯一性
    AsioIOServicePool(const AsioIOServicePool&) = delete;
    // 禁用赋值操作符，确保单例唯一性
    AsioIOServicePool& operator=(const AsioIOServicePool&) = delete;

    // 使用 round-robin 的方式返回一个 io_service
    boost::asio::io_context& GetIOService();
    // 停止所有 io_context 及相关线程
    void Stop();
private:
    // 私有化构造函数，默认创建 2 个线程（也可以使用硬件并发数）
    AsioIOServicePool(std::size_t size = 2/*std::thread::hardware_concurrency()*/);

    // 保存所有的 io_context 对象
    std::vector<IOService> _ioServices;
    // 保存所有的 work_guard，防止 io_context 在没有任务时退出
    std::vector<WorkPtr> _works;
    // 保存执行 io_context::run() 的工作线程
    std::vector<std::thread> _threads;
    // 记录下一次将要返回的 io_context 的索引，用于轮询调度
    std::size_t                        _nextIOService;
};