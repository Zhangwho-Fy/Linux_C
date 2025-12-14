#include<signal.h>
#include<iostream>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>



void notice(int signo)
{
    std::cout << "get a signal: " << signo << " pid: " << getpid() << std::endl;
    while (true)
    {
        pid_t rid = waitpid(-1, nullptr, WNOHANG); // 阻塞啦！！--> 非阻塞方式
        if (rid > 0)
        {
            std::cout << "wait child success, rid: " << rid << std::endl;
        }
        else if (rid < 0)
        {
            std::cout << "wait child success done " << std::endl;
            break;
        }
        else
        {
            std::cout << "wait child success done " << std::endl;
            break;
        }
    }
}

int main()
{
    signal(SIGCHLD, notice);
    return 0;
}

// volatile int getsignal=0;

// void handler(int sig)
// {
//     getsignal=sig;
//     std::cout<<"catch signal:"<<sig<<std::endl;
// }

// int main()
// {

//     signal(2,handler);
//     while(!getsignal);
//     std::cout<<"done!"<<std::endl;
// }













// void Print(sigset_t set)
// {
//     for(int i=31;i>=1;i--)
//     {
//         std::cout<<sigismember(&set,i);
//     }
//     std::cout<<std::endl;
// }

// void handler(int signal)
// {
//     std::cout<<"catch signal: "<<signal<<std::endl;
//     sigset_t set;
//     sigpending(&set);
//     std::cout<<"pending:"<<std::endl;
//     Print(set);

//     sigemptyset(&set);
//     sigprocmask(SIG_BLOCK,&set,&set);
//     std::cout<<"block:"<<std::endl;
//     Print(set);

//     std::cout<<"send signal:"<<signal<<std::endl;
//     kill(getpid(),signal);

//     sigpending(&set);
//     std::cout<<"pending:"<<std::endl;
//     Print(set);

//     sigemptyset(&set);
//     sigprocmask(SIG_BLOCK,&set,&set);
//     std::cout<<"block:"<<std::endl;
//     Print(set);

//     sleep(2);
//     std::cout<<"done"<<std::endl<<std::endl;

// }



// int main()
// {
//     signal(2,handler);

//     sigset_t set;
//     sigpending(&set);
//     //打印当前pending图
//     //Print(set);

//     //阻塞2号信号
//     // sigaddset(&set,2);
//     // sigprocmask(SIG_BLOCK,&set,nullptr);

//     kill(getpid(),2);

//     sigpending(&set);
//     //Print(set);
//     return 0;
// }

// void Div(int x,int y)
// {
//     std::cout<<x/y<<std::endl;
// }

// int main()
// {
//     signal(8,handler);
//     std::cout<<"start"<<std::endl;
//     Div(1,0);
//     std::cout<<"endl"<<std::endl;
//     return 0;
// }





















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