#include <signal.h>
#include "RpcServer.h"
#include "Logger.h"

RpcServer* rpc_server;

void Stop(int sig)
{
    log_info("Stopping RPC server...");
    rpc_server->Stop();
    delete rpc_server;
    log_info("RPC server stopped.");
    exit(0);
}

// 待注册的服务函数
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::println("usage: ./rpcserver ip port");
        std::println("example: ./rpcserver 192.168.150.128 5085");
        return -1;
    }

    signal(SIGTERM, Stop);
    signal(SIGINT, Stop);

    rpc_server = new RpcServer(argv[1], atoi(argv[2]));

    // 注册服务
    rpc_server->Register("add", add);
    rpc_server->Register("sub", sub);

    log_info("RPC server starting...");
    rpc_server->Start();

    return 0;
}