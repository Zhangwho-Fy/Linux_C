#pragma once

#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/fcntl.h>
#include <sys/wait.h>
#include <time.h>
#include <sys/resource.h>

#include "../comm/log.hpp"
#include "../comm/util.hpp"

namespace ns_runner
{
    using namespace ns_log;
    using namespace ns_util;

    class Runner
    {
    public:
        Runner() {}
        //_rlimit_as单位KB，_rlimit_cpu单位s
        static void SetProcLimit(int _rlimit_cpu,int _rlimit_as)
        {
            struct rlimit rlimit_cpu;
            rlimit_cpu.rlim_cur=_rlimit_cpu;
            rlimit_cpu.rlim_max=RLIM_INFINITY;

            struct rlimit rlimit_as;
            rlimit_as.rlim_cur=_rlimit_as*1024;
            rlimit_as.rlim_max=RLIM_INFINITY;         
            
            setrlimit(RLIMIT_CPU,&rlimit_cpu);
            setrlimit(RLIMIT_AS,&rlimit_as);
        }

        static int Run(const std::string &filename,int _rlimit_cpu,int _rlimit_as)
        {
            std::string _execute = PathUtil::Exe(filename);

            umask(0);
            int _stdin = open(PathUtil::Stdin(filename).c_str(), O_CREAT | O_RDONLY, 0644);
            int _stdout = open(PathUtil::Stdout(filename).c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
            int _stderr = open(PathUtil::Stderr(filename).c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);

            if (_stdin < 0 || _stdout < 0 || _stderr < 0)
            {
                LOG(ERROR) << "运行时打开文件失败\n";
                return -1;
            }

            pid_t pid = fork();
            if (pid < 0)
            {
                close(_stdin);
                close(_stdout);
                close(_stderr);
                LOG(ERROR) << "运行时，创建子进程失败\n";
                return -2;
            }
            else if (pid == 0)
            {
                dup2(_stdin, 0);
                dup2(_stdout, 1);
                dup2(_stderr, 2);
                //资源限制
                SetProcLimit(_rlimit_cpu,_rlimit_as);
                
                execl(_execute.c_str(),_execute.c_str(),nullptr);
                LOG(ERROR) << "运行可执行程序失败\n";
                return -3;
            }
            else
            {
                close(_stdin);
                close(_stdout);
                close(_stderr);
                int status;
                waitpid(pid,&status,0);
                LOG(INFO)<<"运行完毕\n";
                return status&0x7F;
            }
        }
        ~Runner() {}
    };
}