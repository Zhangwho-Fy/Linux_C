#pragma once

#include "compiler.hpp"
#include "runner.hpp"

#include <jsoncpp/json/json.h>
#include <unistd.h>

namespace ns_compile_and_run
{
    using namespace ns_util;
    using namespace ns_log;
    using namespace ns_compiler;
    using namespace ns_runner;

    class CompileAndRun
    {
    private:
        static void RemoveTempFile(const std::string &filename)
        {
            std::string _src = PathUtil::Src(filename);
            if (FileUtil::IsFileExist(_src))
                unlink(_src.c_str());

            std::string _compile_error = PathUtil::Compile_error(filename);
            if (FileUtil::IsFileExist(_compile_error))
                unlink(_compile_error.c_str());

            std::string _execute = PathUtil::Exe(filename);
            if (FileUtil::IsFileExist(_execute))
                unlink(_execute.c_str());

            std::string _stdin = PathUtil::Stdin(filename);
            if (FileUtil::IsFileExist(_stdin))
                unlink(_stdin.c_str());

            std::string _stdout = PathUtil::Stdout(filename);
            if (FileUtil::IsFileExist(_stdout))
                unlink(_stdout.c_str());

            std::string _stderr = PathUtil::Stderr(filename);
            if (FileUtil::IsFileExist(_stderr))
                unlink(_stderr.c_str());
        }

        static std::string CodeToDesc(int code, const std::string &filename)
        {
            std::string desc;
            switch (code)
            {
            case 0:
                return "代码正常运行完毕";
            case -1:
                return "用户提交代码为空";
            case -2:
                return "未知错误";
            case -3:
                FileUtil::ReadFile(PathUtil::Compile_error(filename), &desc, true);
                return desc;
            case SIGABRT:
                return "申请空间超出限制";
            case SIGXCPU:
                return "CPU运行超时";
            case SIGFPE:
                return "浮点数溢出";
            default:
                return "未知:" + std::to_string(code);
            }
        }

    public:
        /*
        输入部分
        code:用户提交的代码
        input:用户提供的输入，不做处理
        cpu_limit:时间要求
        mem_limit:空间要求
        输出部分
        必填
        status:状态码
        reason:请求结果
        选填
        stdout:程序运行完结果
        stderr:程序运行完错误的结果
        */
        static void Start(const std::string &_json_in, std::string *_json_out)
        {
            Json::Value root;
            Json::Reader reader;
            reader.parse(_json_in, root);

            std::string code = root["code"].asString();
            std::string input = root["input"].asString();
            int cpu_limit = root["cpu_limit"].asInt();
            int mem_limit = root["mem_limit"].asInt();

            // 唯一文件名
            std::string filename;

            // 定义输出参数
            int status;
            Json::Value value_out;
            int runresult;

            if (code.empty())
            {
                status = -1; // 代码为空
                goto END;
            }

            // 生成唯一文件名，写入源文件
            // 毫秒级时间戳和原子性+实现生成唯一文件名
            filename = FileUtil::UniqFileName();
            if (!FileUtil::WriteFile(PathUtil::Src(filename), code))
            {
                status = -2; // 未知错误
                goto END;
            }

            // 编译运行
            if (!Compiler::Compile(filename))
            {
                status = -3; // 编译错误
                goto END;
            }

            runresult = Runner::Run(filename, cpu_limit, mem_limit);
            if (runresult < 0)
            {
                status = -2;
            }
            else
            {
                status = runresult;
            }
        // 统一序列化
        END:
            // 必填内容
            value_out["status"] = status;
            value_out["reason"] = CodeToDesc(status, filename);
            // 选填字段
            if (status == 0)
            {
                std::string _stdout;
                FileUtil::ReadFile(PathUtil::Stdout(filename), &_stdout, true);
                value_out["stdout"] = _stdout;

                std::string _stderr;
                FileUtil::ReadFile(PathUtil::Stderr(filename), &_stderr, true);
                value_out["stderr"] = _stderr;
            }
            // 序列化
            Json::StyledWriter writer;
            *_json_out = writer.write(value_out);
            RemoveTempFile(filename);
        }
    };
}