#include "UdpServer.hpp"
#include <memory>
#include <iostream>

int main()
{
    // uint16_t port=8899;
    // std::string ip="127.0.0.1";
    EnableScreen();
    std::unique_ptr <UdpServer>usvr=std::make_unique<UdpServer>();//C++14标准
    usvr->InitServer();
    usvr->Start();
    return 0;
}