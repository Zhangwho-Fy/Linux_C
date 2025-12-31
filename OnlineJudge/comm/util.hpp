#pragma once
#include<iostream>
#include<string>
namespace ns_util
{
    const std::string temp_path="./temp/";
    class PathUtil
    {
        public:
            //实现添加后缀
            static std::string AddSuffix(const std::string &file_name,const std::string &suffix)
            {
                std::string path_name=temp_path;
                path_name+=file_name;
                path_name+=suffix;
                return path_name;
            }
            //拼接源文件的后缀
            static std::string Src(const std::string &file_name)
            {
                return AddSuffix(file_name,".cpp");
            }
            //拼接可执行程序后缀
             static std::string Exe(const std::string &file_name)
            {
                return AddSuffix(file_name,".exe");
            }
            //拼接标准错误后缀
             static std::string Stderr(const std::string &file_name)
            {
                return AddSuffix(file_name,".stderr");
            }
        private:

    };

    class FileUtil
    {
        public:
            static bool IsFileExist(const std::string &path_name)
            {

            }
        private:
    };
} 
