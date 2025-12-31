#pragma once

#include<iostream>
#include<string>
#include<unistd.h>
#include<sys/wait.h>
#include"../comm/util.hpp"

//代码编译

namespace ns_complier
{
    using namespace ns_util;
    class Compiler
    {
    public:
        Compiler()
        {

        }
        ~Compiler()
        {

        }
        //返回值：编译成功，true；否则，false
        static bool Complie(const std::string &file_name)
        {
            pid_t pid=fork();
            if(pid<0)
            {
                return false;
            }
            else if(pid==0)
            {
                //编译
                execlp("g++","-o",PathUtil::Exe(file_name).c_str()\
                ,PathUtil::Src(file_name).c_str(),"-std=c++11",nullptr);
                
                //进程替换失败
                exit(1);
            }
            else
            {
                waitpid(pid,nullptr,0);
                //观测编译是否成功
                //判定exe是否存在
                if(FileUtil::IsFileExist(PathUtil::Exe(file_name)))
                {
                    return true;
                }

            }
            return false;
        }

    private:
    };

}