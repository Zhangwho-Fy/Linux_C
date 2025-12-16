#include "Thread.hpp"
#include<unistd.h>

using namespace ThreadMoudle;


int tickets=10000;

void route(const std::string &name)
{
    while(true)
    {
        if(tickets>0)
        {
            //模拟抢票时间
            usleep(1000);
            printf("who:%s,get a ticket:%d\n",name.c_str(),tickets);
            tickets--;
        }
        else
        {
            break;
        }

    }
}


int main()
{
    Thread t1("thread-1",route);
    Thread t2("thread-1",route);
    Thread t3("thread-1",route);
    Thread t4("thread-1",route);

    t1.Start();
    t2.Start();
    t3.Start();
    t4.Start();

    t1.Join();
    t2.Join();
    t3.Join();
    t4.Join();
    return 0;
}


// int main()
// {
//     Thread mythread("thread-1", [](std::string name)
//                     {
//         int cnt=5;
//         while(cnt--)
//         {
//             std::cout<<"I am running ,my name is "<<name<<std::endl;
//         } });
//     mythread.Start();
//     mythread.Stop();
//     mythread.Join();
//     return 0;
// }