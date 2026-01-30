#pragma once

// 数据库版
#include <string>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <cassert>
#include <mysql/mysql.h>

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
        std::string desc;   // 题目描述
        std::string header;
        std::string tail;
        int cpu_limit; // 时间限制 单位S
        int mem_limit; // 空间限制 单位KB
    };

    const std::string oj_questions = "oj_questions";
    const std::string host = "127.0.0.1";
    const std::string user = "oj_client";
    const std::string password = "123456";
    const std::string db = "oj";
    const int port = 3306;

    class Model
    {
    public:
        bool QueryMysql(const std::string &sql, std::vector<Question> *out)
        {
            // 初始化句柄
            MYSQL *mysql = mysql_init(nullptr);
            // 连接数据库
            if (mysql_real_connect(mysql, host.c_str(), user.c_str(), password.c_str(), db.c_str(), port, nullptr, 0) == nullptr)
            {
                LOG(FATAL) << "连接数据库失败\n";
                return false;
            }
            // 设置编码格式，确保无误
            mysql_set_character_set(mysql, "utf8mb4");

            LOG(INFO) << "连接数据库成功!\n";

            // 执行sql语句
            if (mysql_query(mysql, sql.c_str()) != 0)
            {
                LOG(WARNING) << sql << " execute error!\n";
                return false;
            }

            // 提取结果
            MYSQL_RES *res = mysql_store_result(mysql);

            int rows = mysql_num_rows(res);

            Question q;

            for (int i = 0; i < rows; i++)
            {
                MYSQL_ROW line = mysql_fetch_row(res);
                q.number = line[0];
                q.name = line[1];
                q.star = line[2];
                q.desc = line[3];
                q.header = line[4];
                q.tail = line[5];
                q.cpu_limit = atoi(line[6]);
                q.mem_limit = atoi(line[7]);

                out->push_back(q);
            }

            // 释放结果
            mysql_free_result(res);
            // 关闭连接
            mysql_close(mysql);

            return true;
        }
        bool GetAllQuestion(std::vector<Question> *out)
        {
            std::string sql = "select * from ";
            sql += oj_questions;
            return QueryMysql(sql, out);
        }
        bool GetOneQuestion(const std::string &number, Question *out)
        {
            bool res = false;
            std::string sql = "select * from ";
            sql += oj_questions;
            sql += " where number=";
            sql += number;
            std::vector<Question> result;
            if (QueryMysql(sql, &result))
            {
                if (result.size() == 1)
                {
                    *out = result[0];
                    res = true;
                }
            }
            return res;
        }
    };
}