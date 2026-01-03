#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <atomic>
#include <boost/algorithm/string.hpp>

namespace ns_util
{
    class TimeUtil
    {
    public:
        static std::string GetTimeStamp()
        {
            struct timeval _time;
            gettimeofday(&_time, nullptr);
            return std::to_string(_time.tv_sec);
        }
        static std::string GetiTimeMs()
        {
            struct timeval _time;
            gettimeofday(&_time, nullptr);
            return std::to_string(_time.tv_sec * 1000 + _time.tv_usec / 1000);
        }
    };

    const std::string temp_path = "./temp/";
    class PathUtil
    {
    private:
        static std::string AddSuffix(const std::string &filename, const std::string &suffix)
        {
            std::string pathname = temp_path;
            pathname += filename;
            pathname += suffix;
            return pathname;
        }

    public:
        // 编译时形成的临时文件
        static std::string Src(const std::string &filename)
        {
            return AddSuffix(filename, ".cpp");
        }
        static std::string Exe(const std::string &filename)
        {
            return AddSuffix(filename, ".exe");
        }
        static std::string Compile_error(const std::string &filename)
        {
            return AddSuffix(filename, ".compile_error");
        }

        // 运行时形成的临时文件
        static std::string Stdin(const std::string &filename)
        {
            return AddSuffix(filename, ".stdin");
        }
        static std::string Stdout(const std::string &filename)
        {
            return AddSuffix(filename, ".stdout");
        }
        static std::string Stderr(const std::string &filename)
        {
            return AddSuffix(filename, ".stderr");
        }
    };
    class FileUtil
    {
    public:
        static bool IsFileExist(const std::string &pathname)
        {
            struct stat st;
            int res = stat(pathname.c_str(), &st);
            if (res == -1)
                return false;
            return true;
        }
        static std::string UniqFileName()
        {
            static std::atomic_uint id(0);
            id++;

            std::string ms = TimeUtil::GetiTimeMs();
            std::string uniq_id = std::to_string(id);
            return ms + "_" + uniq_id;
        }
        static bool WriteFile(const std::string &target, const std::string &content)
        {
            std::ofstream out(target);
            if (!out.is_open())
            {
                return false;
            }
            out.write(content.c_str(), content.size());
            out.close();
            return true;
        }
        static bool ReadFile(const std::string &target, std::string *content, bool keep = false)
        {
            content->clear();
            std::ifstream in(target);
            if (!in.is_open())
            {
                return false;
            }
            std::string line;
            // get不保存行分割符
            // 有时候我们需要保留行分隔符
            while (std::getline(in, line))
            {
                (*content) += line;
                (*content) += (keep ? "\n" : "");
            }
            in.close();
            return true;
        }
    };
    class StringUtil
    {
    public:
        static void SpiltString(const std::string &str, std::vector<std::string>* tokens, const std::string &sep)
        {
            boost::split((*tokens),str,boost::is_any_of(sep),boost::algorithm::token_compress_on);
        }
    };

}