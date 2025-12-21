#pragma once

#include <iostream>
#include <functional>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Log.hpp"
#include "nocopy.hpp"
#include "InetAddr.hpp"
#include "Dict.hpp"

using namespace log_ns;

using func_t = std::function<std::string(const std::string)>;

static const uint16_t glocalport = 8888;
const int gsockfd = -1;

enum
{
    SOCKET_ERROR = 1,
    BIND_ERROR
};

class UdpServer : nocopy
{
public:
    UdpServer(func_t func, uint16_t localport = glocalport)
        : _func(func),
          _sockfd(gsockfd),
          _localport(localport),
          _isrunning(false)
    {
    }

    void InitServer()
    {
        _sockfd = ::socket(AF_INET, SOCK_DGRAM, 0);
        if (_sockfd < 0)
        {
            LOG(FATAL, "socket error\n");
            exit(SOCKET_ERROR);
        }

        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_localport);
        local.sin_addr.s_addr = INADDR_ANY;

        int n = ::bind(_sockfd, (struct sockaddr *)&local, sizeof(local));
        if (n < 0)
        {
            LOG(FATAL, "bind erroe\n");
            exit(BIND_ERROR);
        }
        LOG(DEBUG, "socket bind %d success\n", _sockfd);
    }

    void Start()
    {
        _isrunning = true;
        char inbuffer[1024];
        while (true)
        {
            struct sockaddr_in peer;
            socklen_t len = sizeof(peer);
            ssize_t n = recvfrom(_sockfd, inbuffer, sizeof(inbuffer) - 1, 0, (struct sockaddr *)&peer, &len);
            if (n > 0)
            {
                InetAddr addr(peer);
                inbuffer[n] = 0;

                std::cout << "[" << addr.Ip() << ":" << addr.Port() << "]# " << inbuffer << std::endl;

                // std::string echo_string = "[udp_server echo] #";
                // echo_string += inbuffer;
                std::string result = _func(inbuffer);

                sendto(_sockfd, result.c_str(), result.size(), 0, (struct sockaddr *)&peer, len);
            }
        }
    }

    ~UdpServer()
    {
        if (_sockfd > gsockfd)
            ::close(_sockfd);
    }

private:
    int _sockfd;
    // std::string _localip;
    uint16_t _localport;
    bool _isrunning;
    func_t _func;
};