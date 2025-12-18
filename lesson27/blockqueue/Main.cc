#include "BlockQueue.hpp"
#include<unistd.h>
#include<sys/types.h>
#include"Task.hpp"


void  *Consumer(void *args)
{
    BlockQueue<task_t>*bq=static_cast<BlockQueue<task_t>*>(args);
    while(true)
    {
        //1.获取数据
        task_t t;
        bq->Pop(&t);
        //2.处理数据
        //std::cout<<"Consumer -> "<<data<<std::endl;
        t();
    }
}

void  *Productor(void *args)
{
    srand(time(nullptr)^getpid());
    BlockQueue<task_t>*bq=static_cast<BlockQueue<task_t>*>(args);
    while(true)
    {
        sleep(1);
        //1.构建数据
        //int data=rand()%10+1;
        //2.生产数据
        bq->Equeue(Download);
        std::cout<<"Productor -> Download"<<std::endl;
    }
}


int main()
{
    BlockQueue<task_t> *bq = new BlockQueue<task_t>;
    pthread_t c, p;

    pthread_create(&c, nullptr, Consumer, bq);
    pthread_create(&p, nullptr, Productor, bq);

    pthread_join(c, nullptr);
    pthread_join(p, nullptr);

    return 0;
}