#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string>
#include <print>

// 客户端也需要这个函数来解析返回结果
bool getxmlbuffer(const std::string &xmlbuffer,const std::string &fieldname,std::string  &value)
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

// 封装了发送和接收逻辑
void call_rpc(int sockfd, const std::string& func_name, int a, int b)
{
    // 1. 构建请求XML
    std::string args_xml = "<arg1>" + std::to_string(a) + "</arg1><arg2>" + std::to_string(b) + "</arg2>";
    std::string request_xml = "<func>" + func_name + "</func><args>" + args_xml + "</args>";

    // 2. 加上4字节头部并发送
    std::string send_buf;
    int len = request_xml.size();
    send_buf.append(reinterpret_cast<const char*>(&len), sizeof(len));
    send_buf.append(request_xml);
    if (send(sockfd, send_buf.data(), send_buf.size(), 0) <= 0)
    {
        perror("send");
        return;
    }
    std::println("Sent: {}", request_xml);

    // 3. 接收响应
    char recv_buf[1024] = {0};
    if (recv(sockfd, &len, 4, 0) <= 0) // 先读取4字节的报文头部
    {
        perror("recv header");
        return;
    }

    if (len >= sizeof(recv_buf))
    {
        std::println("Response too long.");
        return;
    }

    if (recv(sockfd, recv_buf, len, 0) <= 0) // 读取内容
    {
        perror("recv body");
        return;
    }

    // 4. 解析并打印结果
    std::string response_xml(recv_buf, len);
    std::string result_val;
    if (getxmlbuffer(response_xml, "result", result_val))
    {
        std::println("Recv: {} -> Result = {}", response_xml, result_val);
    }
    else
    {
        std::println("Recv: {}", response_xml);
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::println("usage:./rpcclient ip port");
        std::println("example:./rpcclient 192.168.150.128 5085");
        return -1;
    }

    int sockfd;
    struct sockaddr_in servaddr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        std::println("socket() failed.");
        return -1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(atoi(argv[2]));
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0)
    {
        std::println("connect({}:{}) failed.", argv[1], argv[2]);
        close(sockfd);
        return -1;
    }
    std::println("connect ok.");

    // 测试调用
    call_rpc(sockfd, "add", 10, 20);
    sleep(1);
    call_rpc(sockfd, "sub", 100, 33);
    sleep(1);
    call_rpc(sockfd, "multiply", 5, 5); // 测试一个不存在的服务

    close(sockfd);
    return 0;
}