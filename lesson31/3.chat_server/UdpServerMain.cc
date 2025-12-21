#include "UdpServer.hpp"
#include "Route.hpp"
#include <memory>

int main()
{
    // uint16_t port=8899;
    // std::string ip="127.0.0.1";
    EnableScreen();

    Route messageRoute;

    service_t message_route = std::bind(&Route::Forward,\
        &messageRoute, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);

    std::unique_ptr <UdpServer>usvr=std::make_unique<UdpServer>(message_route);//C++14标准
    
    usvr->InitServer();
    usvr->Start();
    return 0;
}