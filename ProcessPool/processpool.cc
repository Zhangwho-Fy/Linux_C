#include<iostream>
#include<string>
#include<vector>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include"Task.hpp"

//master
class Channel
{
public:
    Channel(int wfd,pid_t id,const std::string&name)
        :_wfd(wfd),_subprocessid(id),_name(name)
        {}
    int GetWfd(){return _wfd;}
    pid_t GetPidProcessId(){return _subprocessid;}
    std::string GetName(){return _name;}
    //关闭写端
    void ColseChannel()
    {
        close(_wfd);
    }
    //等待子进程
    void Wait()
    {
        pid_t rid=waitpid(_subprocessid,nullptr,0);
        if(rid>0)
        {
            std::cout<<"wait"<<rid<<"success!"<<std::endl;
        }
    }
    ~Channel(){}
private:
    int _wfd;
    pid_t _subprocessid;
    std::string _name;
};

void CreatChannelAndSub(int num,std::vector<Channel>*channels,task_t task)
{
    for(int i=0;i<num;i++)
    {
        int pipefd[2]={0};
        int n=pipe(pipefd);
        //创建管道失败
        if(n<0)
            exit(1);
        //创建子进程
        pid_t id=fork();
        if(id==0)
        {
            //非空就要关闭前面的写端
            if(!channels->empty())
            {
                for(auto&channel:*channels)channel.ColseChannel();
            }
            close(pipefd[1]);
            //重定向到标准输出
            dup2(pipefd[0],0);
            //回调函数
            task();
            close(pipefd[0]);
            exit(0);
        }
        //父进程
        std::string channel_name="Channel-"+std::to_string(i);
        close(pipefd[0]);
        channels->emplace_back(pipefd[1],id,channel_name);
    }
}

int NextChannel(int channelnum)
{
    static int next=0;
    int channel=next;
    next++;
    next%=channelnum;
    return next;
}

void SendTaskCommand(Channel &channel,int taskcommand)
{
    write(channel.GetWfd(),&taskcommand,sizeof(int));
}

void ctrlProcessOnce(std::vector<Channel>&channels)
{
    sleep(1);
    //挑选任务
    int taskcommand=SelectTask();
    //挑选信道和进程
    int channel_index=NextChannel(channels.size());
    //发送任务
    SendTaskCommand(channels[channel_index],taskcommand);
    std::cout<<std::endl;
    std::cout<<"taskcommand:"<<taskcommand<<"channel:"<<channels[channel_index].GetName()\
    <<"sub process:"<<channels[channel_index].GetPidProcessId()<<std::endl;
}

void ctrlProcess(std::vector<Channel>&channels,int times=-1)
{
    if(times>0)
    {
        while(times--)
            ctrlProcessOnce(channels);
    }
    else
    {
         while(true)
            ctrlProcessOnce(channels);
    }
}

void CleanUpChannel(std::vector<Channel>&channels)
{
    for(auto&channel:channels)
    {
        channel.ColseChannel();
        channel.Wait();
    }
}

int main(int argc,char *argv[])
{
    if(argc!=2)
    {
        std::cerr<<"Usage:"<<argv[0]<<" processnum"<<std::endl;
    }
    int num=std::stoi(argv[1]);
    std::vector<Channel>channels;
    //1.创建子进程和信道
    CreatChannelAndSub(num,&channels,work);
    //2.控制子进程
    ctrlProcess(channels,5);
    //3.回收资源
    CleanUpChannel(channels);

    return 0;
}
