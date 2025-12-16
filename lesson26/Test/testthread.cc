#include <iostream>
#include <unistd.h>
#include <pthread.h>
#include <vector>
#include <cstring>
#include <thread>

class ThreadData
{
public:
    int num;
    std::string name;
};

std::string PrintToHex(pthread_t &tid)
{
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "0x%lx", tid);
    return buffer;
}

__thread int g_val=100;
void* threadRun(void*args)
{
    int cnt=5;
    while(cnt--)
    {
        std::cout<<"g_val="<<g_val<<" &g_val="<<&g_val<<std::endl;
        g_val++;
        sleep(1);
    }
    return args;
}

int main()
{
    pthread_t tid;
    pthread_create(&tid,nullptr,threadRun,nullptr);
    int cnt=5;
    while(cnt--)
    {
        std::cout<<std::endl<<"I am main thread"
        <<"g_val="<<g_val<<" &g_val="<<&g_val<<std::endl;
        sleep(1);
    }
    pthread_join(tid,nullptr);
    return 0;
}












// void threadRun(std::string name, int num)
// {
//     std::cout << "I am running." << std::endl;
//     std::cout << "my name is " << name << std::endl;
//     std::cout << "my num is " << num << std::endl;
//     return;
// }

// int main()
// {
//     std::thread mythread(threadRun, "thread-1", 1);
//     mythread.join();
//     return 0;
// }

// void *threadRun(void *args)
// {
//     pthread_detach(pthread_self());
//     int cnt=1;
//     while(cnt--)
//     {
//         std::cout<<"I am running."<<std::endl;
//         std::cout<<"my name is "<<static_cast<ThreadData*>(args)->name<<std::endl;
//         std::cout<<"my num is "<<static_cast<ThreadData*>(args)->num<<std::endl;
//         std::cout<<std::endl;
//         pthread_exit(args);
//         sleep(1);
//     }
//     return args;
// }

// int main()
// {

//     std::vector<pthread_t>tids;
//     ThreadData* ptd;
//     for(int i=0;i<10;i++)
//     {
//         pthread_t tid;
//         ptd=new ThreadData;
//         ptd->num=i;
//         ptd->name="thread-"+std::to_string(i);
//         pthread_create(&tid,nullptr,threadRun,ptd);
//         tids.emplace_back(tid);
//     }
//     sleep(1);
//     // for(auto&e:tids)
//     // {

//     //     pthread_join(e,reinterpret_cast<void**>((&ptd)));
//     //     std::cout<<ptd->name<<" quit ... "<<std::endl;
//     //     delete ptd;
//     // }

//     // pthread_t tid1=0;
//     // pthread_t tid2=0;
//     // ThreadData* td=new ThreadData;
//     // td->name="thread-1";
//     // td->num=1;

//     // pthread_create(&tid1,nullptr,threadRun,td);

//     // td=new ThreadData;
//     // td->name="thread-2";
//     // td->num=2;
//     // pthread_create(&tid2,nullptr,threadRun,td);

//     // pthread_t tid=0;
//     // pthread_create(&tid,nullptr,threadRun,nullptr);
//     // std::cout<<typeid(pthread_t).name()<<std::endl;
//     // std::cout<<sizeof(tid)<<std::endl;
//     // std::cout<<tid<<std::endl;
//     // printf("0x%lx\n",tid);

//     //int cnt=1;
//     // while(cnt--)
//     // {
//     //     std::cout<<"I am main thread."<<std::endl;
//     //     sleep(1);
//     // }
//     // pthread_join(tid1,nullptr);
//     // pthread_join(tid2,nullptr);
//     return 0;
// }

// void *threadStart(void *args)
// {
//     while(true)
//     {
//         std::cout<<"new thread running ... "<<getpid()<<std::endl;
//         sleep(1);
//     }
// }

// int main()
// {
//     pthread_t tid;
//     pthread_create(&tid,nullptr,threadStart,(void*)"thread-new");
//     //主线程
//     while(true)
//     {
//         std::cout<<"main thread running ... "<<getpid()<<std::endl;
//         sleep(1);
//     }
//     return 0;
// }