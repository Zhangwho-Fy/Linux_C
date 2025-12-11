#include<iostream>
#include<cerrno>
#include<string>
#include<cstring>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>

const int size=1024;

std::string getOtherMessage()
{
    static int cnt=0;
    std::string messageid=std::to_string(cnt++);
    pid_t self_id=getpid();
    std::string stringid=std::to_string(self_id);

    return "msg:"+messageid+"self id:"+stringid;
}

//子进程写
void SubProcessWrite(int wfd)
{
    int cnt=1;
    std::string message="I am here,dad!";
    while(true)
    {
        
        // std::string info=message+getOtherMessage();
        // write(wfd,info.c_str(),info.size());
        write(wfd,"A",1);
        std::cout<<"cnt="<<(cnt++)<<std::endl;  
    }
}
//父进程读
void FatherProcessRead(int rfd)
{
    char inbuffer[size];
    while(true)
    {
        //不读取
        sleep(100);
        ssize_t n=read(rfd,inbuffer,sizeof(inbuffer)-1);
        if(n>0)
        {
            inbuffer[n]='\0';
            std::cout<<"father get msg:"<<inbuffer<<std::endl;
        }
    }
}

int main()
{
    //1.创建管道
    int pipefd[2]={0};
    int n=pipe(pipefd);
    if(n!=0)
    {
        std::cerr<<"errno:"<<errno<<":"<<"errstring:"<<strerror(errno)<<std::endl;
    }

    std::cout<<"pipefd[0]:"<<pipefd[0]<<",pipefd[1]:"<<pipefd[1]<<std::endl;
    //2.创建子进程
    pid_t id=fork();
    if(id==0)
    {
        //子进程写
        close (pipefd[0]);
        SubProcessWrite(pipefd[1]);

        close (pipefd[1]);
        exit(0);
    }
    close (pipefd[1]);
    FatherProcessRead(pipefd[0]);
    close (pipefd[0]);
    
    pid_t rid=waitpid(id,nullptr,0);
    if(rid>0)std::cout<<"wait success!"<<std::endl;
    return 0;
}