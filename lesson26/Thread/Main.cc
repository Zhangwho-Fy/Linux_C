#include "Thread.hpp"
#include<unistd.h>
#include<vector>
#include"LockGuard.hpp"

using namespace ThreadMoudle;

const int threadnum=4;
int tickets=10000;
//pthread_mutex_t gmutex=PTHREAD_MUTEX_INITIALIZER;

void route(ThreadData *td)
{
    while (true)
    {
        LockGuard lockguard(td->_lock); // RAII风格的锁
        if (tickets > 0)
        {
            // 抢票过程
            usleep(1000); // 1ms -> 抢票花费的时间
            printf("who: %s, get a ticket: %d\n", td->_name.c_str(), tickets);
            tickets--;
        }
        else
        {
            break;
        }
    }
}

// void route(ThreadData *td)
// {
    
//     while(true)
//     {
//         pthread_mutex_lock(td->_lock);
//         if(tickets>0)
//         {
//             //模拟抢票时间
//             usleep(1000);
//             printf("who:%s,get a ticket:%d\n",td->_name.c_str(),tickets);
//             tickets--;
//         }
//         else
//         {
//             pthread_mutex_unlock(td->_lock);
//             break;
//         }
//         pthread_mutex_unlock(td->_lock);

//     }
    
// }


int main()
{
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, nullptr);

    std::vector<Thread> threads;
    for(int i = 0; i < threadnum; i++)
    {
        std::string name = "thread-" + std::to_string(i+1);
        ThreadData *td = new ThreadData(name, &mutex);
        threads.emplace_back(name, route, td);
    }

    for(auto &thread : threads)
    {
        thread.Start();
    }


    for(auto &thread : threads)
    {
        thread.Join();
    }

    pthread_mutex_destroy(&mutex);

    // Thread t1("thread-1", route);
    // Thread t2("thread-2", route);
    // Thread t3("thread-3", route);
    // Thread t4("thread-4", route);

    // t1.Start();
    // t2.Start();
    // t3.Start();
    // t4.Start();

    // t1.Join();
    // t2.Join();
    // t3.Join();
    // t4.Join();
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