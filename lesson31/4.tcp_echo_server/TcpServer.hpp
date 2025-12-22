#pragma once

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <string>
#include <pthread.h>
#include <functional>
#include "ThreadPool.hpp"
#include "Log.hpp"
#include "InetAddr.hpp"

using namespace log_ns;

const static int gport = 8888;
const static int gsock = -1;
const static int gblcklog = 8;

using task_t = std::function<void()>;

enum
{
    SOCKET_ERROR = 1,
    BIND_ERROR,
    LISTEN_ERR
};

class TcpServer
{
public:
    TcpServer(uint16_t port = gport)
        : _port(port),
          _listensockfd(gsock),
          _isrunning(false)
    {
    }

    void InitServer()
    {
        _listensockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (_listensockfd < 0)
        {
            LOG(FATAL, "socket create error\n");
            exit(SOCKET_ERROR);
        }
        LOG(INFO, "socket create success\n");

        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);
        local.sin_addr.s_addr = INADDR_ANY;

        if (::bind(_listensockfd, (struct sockaddr *)&local, sizeof(local)) < 0)
        {
            LOG(FATAL, "bind failed\n");
            exit(BIND_ERROR);
        }
        LOG(INFO, "bind success\n");

        if (::listen(_listensockfd, gblcklog) < 0)
        {
            LOG(FATAL, "listen erroe\n");
            exit(LISTEN_ERR);
        }
        LOG(INFO, "listen success\n");
    }

    // V1普通
    //  void Loop()
    //  {
    //      _isrunning = true;
    //      while (_isrunning)
    //      {
    //          struct sockaddr_in client;
    //          socklen_t len = sizeof(client);

    //         int sockfd = ::accept(_listensockfd, (struct sockaddr *)&client, &len);
    //         if (sockfd < 0)
    //         {
    //             LOG(WARNING, "accept erroe\n");
    //             continue;
    //         }
    //         InetAddr addr(client);
    //         LOG(INFO, "get a new link, client info : %s\n", addr.AddrStr().c_str());
    //         Service(sockfd, addr);
    //     }
    //     _isrunning = false;
    // }

    // V2多进程
    // void Loop()
    // {
    //     _isrunning = true;
    //     signal(SIGCHLD,SIG_IGN);
    //      while (_isrunning)
    //     {
    //         struct sockaddr_in client;
    //         socklen_t len = sizeof(client);

    //         int sockfd = ::accept(_listensockfd, (struct sockaddr *)&client, &len);
    //         if (sockfd < 0)
    //         {
    //             LOG(WARNING, "accept erroe\n");
    //             continue;
    //         }
    //         InetAddr addr(client);
    //         LOG(INFO, "get a new link, client info : %s\n", addr.AddrStr().c_str());

    //         pid_t id = fork();
    //         if (id == 0)
    //         {
    //             ::close(_listensockfd);
    //             Service(sockfd, addr);
    //             exit(0);
    //         }
    //         ::close(sockfd);
    //         // 等待？no!
    //     }
    //     _isrunning = false;
    // }

    // V3多线程
    // void Loop()
    // {
    //     _isrunning = true;
    //     while (_isrunning)
    //     {
    //         struct sockaddr_in client;
    //         socklen_t len = sizeof(client);

    //         int sockfd = ::accept(_listensockfd, (struct sockaddr *)&client, &len);
    //         if (sockfd < 0)
    //         {
    //             LOG(WARNING, "accept erroe\n");
    //             continue;
    //         }
    //         InetAddr addr(client);
    //         LOG(INFO, "get a new link, client info : %s\n", addr.AddrStr().c_str());

    //         pthread_t tid;
    //         ThreadData *td = new ThreadData(sockfd, this, addr);
    //         pthread_create(&tid, nullptr, Execute, td);
    //         // join?no!
    //     }
    //     _isrunning = false;
    // }

    // class ThreadData
    // {
    // public:
    //     int _sockfd;
    //     TcpServer *_self;
    //     InetAddr _addr;

    // public:
    //     ThreadData(int sockfd, TcpServer *self, const InetAddr &addr)
    //         : _sockfd(sockfd), _self(self), _addr(addr)
    //     {
    //     }
    // };

    // static void *Execute(void *args)
    // {
    //     pthread_detach(pthread_self());
    //     ThreadData *td = static_cast<ThreadData *>(args);
    //     td->_self->Service(td->_sockfd, td->_addr);
    //     delete td;
    //     return nullptr;
    // }

    void Loop()
    {
        _isrunning = true;
        while (_isrunning)
        {
            struct sockaddr_in client;
            socklen_t len = sizeof(client);

            int sockfd = ::accept(_listensockfd, (struct sockaddr *)&client, &len);
            if (sockfd < 0)
            {
                LOG(WARNING, "accept erroe\n");
                continue;
            }
            InetAddr addr(client);
            LOG(INFO, "get a new link, client info : %s\n", addr.AddrStr().c_str());

            task_t t = std::bind(&TcpServer::Service, this, sockfd, addr);
            ThreadPool<task_t>::GetInstance()->Equeue(t);
        }
        _isrunning = false;
    }

    void Service(int sockfd, InetAddr addr)
    {
        while (true)
        {
            char inbuffer[1024];
            ssize_t n = ::read(sockfd, inbuffer, sizeof(inbuffer) - 1);
            if (n > 0)
            {
                std::string echo_string = "[server echo]# ";
                echo_string += inbuffer;
                write(sockfd, echo_string.c_str(), sizeof(echo_string));
            }
            else if (n == 0)
            {
                LOG(INFO, "client %s quit\n", addr.AddrStr().c_str());
                break;
            }
            else
            {
                LOG(ERROR, "read error: %s\n", addr.AddrStr().c_str());
                break;
            }
        }
        ::close(sockfd);
    }

    ~TcpServer()
    {
    }

private:
    uint16_t _port;
    int _listensockfd; // 监听套接字
    bool _isrunning;
};