#pragma once

///文件版
#include <string>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <cassert>

#include "../comm/log.hpp"
#include "../comm/util.hpp"

namespace ns_model
{
    using namespace ns_log;
    using namespace ns_util;

    struct Question
    {
        std::string number; // 题目序号
        std::string name;   // 题目名字
        std::string star;   // 题目描述
        int cpu_limit;      // 时间限制 单位S
        int mem_limit;      // 空间限制 单位KB
        std::string desc;   // 题目描述
        std::string header;
        std::string tail;
    };

    const std::string questions_list = "./questions/questions.list";
    const std::string question_path = "./questions/";

    class Model
    {
    private:
        bool LoadAllQuestion(const std::string &question_list)
        {
            std::ifstream in(question_list);
            if (!in.is_open())
            {
                LOG(FATAL) << "打开题库失败，检查是否存在题库\n";
                return false;
            }
            std::string line;
            while (std::getline(in, line))
            {
                std::vector<std::string> tokens;
                StringUtil::SpiltString(line, &tokens, " ");
                if (tokens.size() != 5)
                {
                    LOG(WARNING) << "读取题目失败，检查列表格式\n";
                    continue;
                }
                Question q;
                q.number = tokens[0];
                q.name = tokens[1];
                q.star = tokens[2];
                q.cpu_limit = atoi(tokens[3].c_str());
                q.mem_limit = atoi(tokens[4].c_str());

                std::string path = question_path + q.number + "/";

                FileUtil::ReadFile(path + "desc.txt", &(q.desc), true);
                FileUtil::ReadFile(path + "header.cpp", &(q.header), true);
                FileUtil::ReadFile(path + "tail.cpp", &(q.tail), true);

                _questions.insert({q.number, q});
            }
            LOG(INFO) << "载入题库完毕\n";
            in.close();

            return true;
        }

    public:
        Model()
        {
            assert(LoadAllQuestion(questions_list));
        };
        bool GetAllQuestion(std::vector<Question> *out)
        {
            if (_questions.empty())
            {
                LOG(ERROR) << "用户获取题库失败" << "\n";
                return false;
            }
            for (const auto &q : _questions)
            {
                out->push_back(q.second);
            }
            return true;
        }
        bool GetOneQuestion(const std::string &number, Question *out)
        {
            const auto &it = _questions.find(number);
            if (it == _questions.end())
            {
                LOG(ERROR) << "用户获取题目失败, 题目编号: " << number << "\n";
                return false;
            }
            *out = it->second;
            return true;
        }
        ~Model() {};

    private:
        std::unordered_map<std::string, Question> _questions;
    };
}