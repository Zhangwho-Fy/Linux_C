#pragma once

#include <string>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <wait.h>

#include "../comm/util.hpp"
#include "../comm/log.hpp"

namespace ns_compiler
{
    using namespace ns_util;
    using namespace ns_log;

    class Compiler
    {
    public:
        Compiler() {}
        static bool Compile(const std::string &filename)
        {
            pid_t pid = fork();
            if (pid == -1)
            {
                LOG(ERROR) << "创建子进程失败\n";
                return false;
            }
            else if (pid == 0)
            {
                umask(0);
                int _stderr = open(PathUtil::Compile_error(filename).c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (_stderr < 0)
                {
                    LOG(WARNING) << "创建stderr文件失败\n";
                    exit(1);
                }
                dup2(_stderr, 2);
                execlp("g++", "g++", "-o", PathUtil::Exe(filename).c_str(),
                       PathUtil::Src(filename).c_str(), "-D", "COMPILER_ONLINE", "-std=c++11", nullptr);
                LOG(ERROR) << "启用编译器g++失败\n";
                exit(2);
            }
            else
            {
                waitpid(pid, nullptr, 0);
                if (FileUtil::IsFileExist(PathUtil::Exe(filename)))
                {
                    LOG(INFO) << PathUtil::Src(filename) << " 编译成功\n";
                    return true;
                }
                LOG(ERROR) << "编译失败，没有形成可执行文件\n";
                return false;
            }
        }
        ~Compiler() {}
    };
}