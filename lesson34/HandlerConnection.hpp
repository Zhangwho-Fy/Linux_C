#pragma once

#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include "Log.hpp"
#include "Connection.hpp"
#include "Reactor.hpp"

using namespace log_ns;
const static int buffersize = 512;

class HandlerConnection
{
public:
    HandlerConnection(handler_t process) : _process(process)
    {
    }
    void HandlerRecver(Connection *conn)
    {
        errno = 0;
        while (true)
        {
            char buffer[buffersize];
            ssize_t n = ::recv(conn->Sockfd(), buffer, sizeof(buffer) - 1, 0);
            if (n > 0)
            {
                buffer[n] = 0; // 数据块
                conn->AppendInbuffer(buffer);
            }
            else
            {
                if (errno == EWOULDBLOCK)
                {
                    break;
                }
                else if (errno == EINTR)
                {
                    continue;
                }
                else
                {
                    conn->_handler_excepter(conn); // 统一执行异常处理
                    return;
                }
            }
        }
        std::cout << "%d Inbuffer 内容: " << conn->Inbuffer() << std::endl;
        _process(conn);
    }
    void HandlerSender(Connection *conn)
    {
        errno = 0;
        // 1. 直接写
        while (true)
        {
            ssize_t n = ::send(conn->Sockfd(), conn->Outbuffer().c_str(), conn->Outbuffer().size(), 0);
            if (n > 0)
            {
                conn->DiscardOutbuffer(n);
                if (conn->Outbuffer().empty())
                    break;
            }
            else if (n == 0)
            {
                break;
            }
            else
            {
                if (errno == EWOULDBLOCK)
                {
                    // 发送条件不满足
                    break;
                }
                else if (errno == EINTR)
                {
                    continue;
                }
                else
                {
                    conn->_handler_excepter(conn);
                    return;
                }
            }
        }

        // 2. 只能是发送条件不满足 && 缓冲区还有数据
        if (!conn->Outbuffer().empty())
        {
            // 开启对写事件关心.
            conn->_R->EnableConnectionReadWrite(conn->Sockfd(), true, true);
        }
        else
        {
            conn->_R->EnableConnectionReadWrite(conn->Sockfd(), true, false);
        }
    }
    void HanlderExcepter(Connection *conn)
    {
        // 整个代码的所有的逻辑异常处理，全部都在这里
        // 删除连接
        conn->_R->DelConnection(conn->Sockfd());
    }

private:
    handler_t _process;
};