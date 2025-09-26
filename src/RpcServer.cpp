#include "RpcServer.h"
#include "Logger.h"

// 用户提供的XML解析函数
bool RpcServer::getxmlbuffer(const std::string &xmlbuffer,const std::string &fieldname,std::string  &value)
{
    std::string start="<"+fieldname+">";
    std::string end="</"+fieldname+">";

    auto startp=xmlbuffer.find(start);
    if (startp==std::string::npos) return false;

    auto endp=xmlbuffer.find(end);
    if (endp==std::string::npos) return false;

    int itmplen=endp-startp-start.length();
    value=xmlbuffer.substr(startp+start.length(),itmplen);
    return true;
}


RpcServer::RpcServer(std::string_view ip, const uint16_t port, int subthreadnum)
    : tcpserver_(ip, port, subthreadnum)
{
    // 设置TcpServer的回调
    tcpserver_.setnewconnectioncb([this](spConnection conn) { this->HandleNewConnection(conn); });
    tcpserver_.setonmessagecb([this](spConnection conn, std::string& message) { this->HandleMessage(conn, message); });
}

RpcServer::~RpcServer() {}

void RpcServer::Start()
{
    tcpserver_.start();
}

void RpcServer::Stop()
{
    tcpserver_.stop();
}

void RpcServer::HandleNewConnection(spConnection conn)
{
    log_info("New RPC connection from " + conn->ip() + ":" + std::to_string(conn->port()));
}
//消息处理，不采用工作线程，自己处理
void RpcServer::HandleMessage(spConnection conn, std::string& message)
{
    std::string func_name, args_xml;

    // 1. 解析函数名
    if (!getxmlbuffer(message, "func", func_name))
    {
        log_warn("Invalid RPC call format: missing <func>");
        conn->send("<error>Invalid RPC call format: missing <func></error>");
        return;
    }

    // 2. 解析参数
    if (!getxmlbuffer(message, "args", args_xml))
    {
        log_warn("Invalid RPC call format: missing <args>");
        conn->send("<error>Invalid RPC call format: missing <args></error>");
        return;
    }

    // 3. 查找并调用服务
    auto it = services_.find(func_name);
    if (it != services_.end())
    {
        std::string result_xml = it->second(args_xml); // 调用注册的lambda
        conn->send(result_xml);
    }
    else
    {
        log_warn("RPC service not found: " + func_name);
        conn->send("<error>Service not found: " + func_name + "</error>");
    }
}