#include<signal.h>
#include<iostream>
#include<unistd.h>
#include<sys/types.h>

void handler(int signal)
{
    std::cout<<"catch signal"<<signal<<std::endl;
    sleep(1);
}

void Div(int x,int y)
{
    std::cout<<x/y<<std::endl;
}

int main()
{
    signal(8,handler);
    std::cout<<"start"<<std::endl;
    Div(1,0);
    std::cout<<"endl"<<std::endl;
    return 0;
}





















// int count=1;

// void handler(int signal)
// {
//     std::cout<<"catch signal:"<<signal<<std::endl;
//     std::cout<<count<<std::endl;
//     exit(0);
// }


// int main()
// {
//     signal(14,handler);
//     alarm(3);
  
//     while(count++);
// }

// int main()
// {
//     signal(SIGALRM,handler);
//     alarm(1);
//     std::cout<<"1s be set"<<std::endl;
//     kill(getpid(),SIGALRM);
//     sleep(10);
//     std::cout<<"exit!"<<std::endl;
//     return 0;
// }

// int main()
// {
//     signal(2,handler);
//     signal(3,handler);
//     while(true)
//     {
//         sleep(1);
//         std::cout<<"I am running"<<" pid="<<getpid()<<std::endl;
//     }
//     return 0;
// }