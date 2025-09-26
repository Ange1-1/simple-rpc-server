all:rpcclient rpcserver

rpcclient:rpcclient.cpp
	g++ -g -std=c++23 -o rpcclient rpcclient.cpp

rpcserver:rpcserver.cpp InetAddress.cpp Socket.cpp Epoll.cpp Channel.cpp EventLoop.cpp TcpServer.cpp Acceptor.cpp Connection.cpp Buffer.cpp RpcServer.cpp ThreadPool.cpp Timestamp.cpp
	g++ -g -std=c++23 -o rpcserver rpcserver.cpp InetAddress.cpp Socket.cpp Epoll.cpp Channel.cpp EventLoop.cpp TcpServer.cpp Acceptor.cpp Connection.cpp Buffer.cpp RpcServer.cpp ThreadPool.cpp Timestamp.cpp -lpthread

clean:
	rm -f rpcclient rpcserver 
