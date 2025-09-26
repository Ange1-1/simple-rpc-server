#pragma once
#include "TcpServer.h"
#include "EventLoop.h"
#include "Connection.h"
#include "ThreadPool.h"
#include <map>
#include <functional>
#include <string>

// RPC服务类
class RpcServer
{
private:
    TcpServer tcpserver_;

    // 服务注册表，用于存储注册的RPC方法
    std::map<std::string, std::function<std::string(const std::string&)>> services_;

    // XML解析函数
    bool getxmlbuffer(const std::string &xmlbuffer, const std::string &fieldname, std::string &value);

public:
    RpcServer(std::string_view ip, const uint16_t port, int subthreadnum = 3);
    ~RpcServer();

    void Start(); // 启动服务
    void Stop();  // 停止服务

    // 注册RPC服务方法
    template<typename Func>
    void Register(const std::string& func_name, Func func);

    // 新连接回调
    void HandleNewConnection(spConnection conn);
    // 消息回调，RPC的核心处理逻辑
    void HandleMessage(spConnection conn, std::string& message);
};

// 模板化注册函数，以支持不同的函数签名
template<typename Func>
void RpcServer::Register(const std::string& func_name, Func func)
{
    services_[func_name] = [this, func](const std::string& args_xml) -> std::string {
        // int add(int, int)
        if constexpr (std::is_same_v<decltype(func), int(*)(int, int)>)
        {
            std::string arg1_str, arg2_str;
            if (!getxmlbuffer(args_xml, "arg1", arg1_str) || !getxmlbuffer(args_xml, "arg2", arg2_str))
            {
                return "<result>invalid arguments</result>";
            }
            int result = func(std::stoi(arg1_str), std::stoi(arg2_str));
            return "<result>" + std::to_string(result) + "</result>";
        }
        // 可以根据需要扩展以支持其他函数签名
        // else if ...
        else
        {
            return "<result>unsupported function signature</result>";
        }
    };
    std::println("Registered service: {}", func_name);
}