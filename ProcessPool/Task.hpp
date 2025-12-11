#pragma once

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <sys/types.h>
#include <unistd.h>

#define TaskNum 3
typedef void (*task_t)();

void Print()
{
    std::cout<<"I am print task"<<std::endl;
}

void DownLoad()
{
    std::cout<<"I am download task"<<std::endl;
}

void Flush()
{
    std::cout<<"I am flush task"<<std::endl;
}

task_t tasks[TaskNum];

void LoadTask()
{
    srand(time(NULL)^getpid());
    tasks[0]=Print;
    tasks[1]=DownLoad;
    tasks[2]=Flush;
}

int SelectTask()
{
    return rand()%TaskNum;
}

void ExcuteTask(int number)
{
    if(number<0||number>2)
        return;
    tasks[number];
}

void work()
{
    while(true)
    {
        int command=0;
        int n=read(0,&command,sizeof(command));
        if(n==sizeof(int))
        {
            std::cout<<"pid is:"<<getpid()<<"handler task"<<std::endl;
            ExcuteTask(command);
        }
        //写端关闭
        if(n==0)
        {
            std::cout<<"sub process:"<<getpid()<<" quit"<<std::endl;
            break;
        }
    }
}