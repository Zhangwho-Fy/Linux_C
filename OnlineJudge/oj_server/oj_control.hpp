#pragma once

#include <mutex>
#include <algorithm>
#include <jsoncpp/json/json.h>

#include "oj_model2.hpp"
#include "oj_view.hpp"

namespace ns_control
{
    using namespace ns_model;
    using namespace ns_view;
    using namespace httplib;

    class Machine
    {
    public:
        std::string ip;  // 编译服务主机ip
        int port;        // 编译服务主机端口号
        uint64_t load;   // 编译服务主机负载情况
        std::mutex *mtx; // 锁
    public:
        Machine() : ip(""), port(0), load(0), mtx(nullptr)
        {
        }
        ~Machine()
        {
        }
        void IncLoad()
        {
            if (mtx)
                mtx->lock();
            ++load;
            if (mtx)
                mtx->unlock();
        }
        void DecLoad()
        {
            if (mtx)
                mtx->lock();
            --load;
            if (mtx)
                mtx->unlock();
        }
        void ResetLoad()
        {
            if (mtx)
                mtx->lock();
            load = 0;
            if (mtx)
                mtx->unlock();
        }
    };

    const std::string service_machine = "./conf/service_machine.conf";

    class LoadBlance
    {
    private:
        std::vector<Machine> machines; // 主机下标作为id
        std::vector<int> online;       // 在线主机
        std::vector<int> offline;      // 离线主机
        std::mutex mtx;

    public:
        LoadBlance()
        {
            assert(LoadConf(service_machine));
            LOG(INFO) << "加载 " << service_machine << " 成功\n";
        }
        bool LoadConf(const std::string &machine_conf)
        {
            std::ifstream in(machine_conf);
            if (!in.is_open())
            {
                LOG(FATAL) << "加载编译服务主机失败\n";
                return false;
            }
            std::string line;
            while (std::getline(in, line))
            {
                std::vector<std::string> tokens;
                StringUtil::SpiltString(line, &tokens, ":");
                if (tokens.size() != 2)
                {
                    LOG(WARNING) << "加载一台主机:" << line << " 失败\n";
                    continue;
                }
                Machine m;
                m.ip = tokens[0];
                m.port = atoi(tokens[1].c_str());
                m.load = 0;
                m.mtx = new std::mutex();

                online.push_back(machines.size());
                machines.push_back(m);
            }
            in.close();
            return true;
        }
        bool SmartChoice(int *pos, Machine **m)
        {
            mtx.lock();
            if (online.empty())
            {
                mtx.unlock();
                LOG(FATAL) << "所有编译服务主机离线\n";
                return false;
            }
            uint64_t minload = machines[online[0]].load;
            *pos = online[0];
            *m = &machines[online[0]];
            for (const auto &i : online)
            {
                if (machines[i].load < minload)
                {
                    minload = machines[i].load;
                    *pos = i;
                    *m = &machines[i];
                }
            }
            mtx.unlock();
            return true;
        }
        void OfflineMachine(int id)
        {
            mtx.lock();
            for (auto it = online.begin(); it != online.end(); it++)
            {
                if (*it == id)
                {
                    machines[id].ResetLoad();
                    online.erase(it);
                    offline.push_back(id);
                    break;
                }
            }
            mtx.unlock();
        }
        void OnlineMachine()
        {
            // 我们统一上线，后面统一解决
            mtx.lock();
            online.insert(online.end(), offline.begin(), offline.end());
            offline.erase(offline.begin(), offline.end());
            mtx.unlock();

            LOG(INFO) << "所有的主机有上线啦!" << "\n";
        }
        void ShowMachines()
        {
            mtx.lock();
            std::cout << "当前在线主机列表: ";
            for (auto &id : online)
            {
                std::cout << id << " ";
            }
            std::cout << std::endl;
            std::cout << "当前离线主机列表: ";
            for (auto &id : offline)
            {
                std::cout << id << " ";
            }
            std::cout << std::endl;
            mtx.unlock();
        }
        ~LoadBlance()
        {
        }
    };

    class Control
    {
    private:
        Model _model;
        View _view;
        LoadBlance _load_blance;

    public:
        void RecoveryMachine()
        {
            _load_blance.OnlineMachine();
        }
        bool AllQuestions(std::string *html)
        {
            std::vector<Question> qs;
            if (_model.GetAllQuestion(&qs))
            {
                sort(qs.begin(), qs.end(), [](const struct Question &q1, const struct Question &q2)
                     { return atoi(q1.number.c_str()) < atoi(q2.number.c_str()); });
                _view.AllExpandHtml(qs, html);
                LOG(INFO) << "获取所有题目成功\n";
                return true;
            }
            else
            {
                LOG(ERROR) << "获取所有题目失败\n";
                return false;
            }
        }
        bool OneQuetion(const std::string &number, std::string *html)
        {
            Question q;
            if (_model.GetOneQuestion(number, &q))
            {
                LOG(INFO) << "获取指定题目:" << number << "成功\n";
                _view.OneExpandHtml(q, html);
                return true;
            }
            else
            {
                LOG(INFO) << "获取指定题目:" << number << "失败\n";
                return false;
            }
        }
        void Judge(const std::string &number, const std::string &in_json, std::string *out_json)
        {
            // 反序列化
            Json::Reader reader;
            Json::Value in_value;
            reader.parse(in_json, in_value);

            // 获取题目
            Question q;
            if (!_model.GetOneQuestion(number, &q))
            {
                LOG(ERROR) << "判断题目：" << number << "失败\n";
            }

            // 拼接代码
            Json::Value compile_value;
            Json::FastWriter writer;
            std::string compile_string;
            compile_value["input"] = in_value["input"].asString();
            // 别忘了加上测试用例
            compile_value["code"] = in_value["code"].asString() + "\n"+q.tail;
            compile_value["cpu_limit"] = q.cpu_limit;
            compile_value["mem_limit"] = q.mem_limit;
            compile_string = writer.write(compile_value);

            // 选择主机发送请求
            while (true)
            {
                int id = 0;
                Machine *m = nullptr;
                if (!_load_blance.SmartChoice(&id, &m))
                {
                    break;
                }
                // 发送http请求
                Client cli(m->ip, m->port);
                // 增加主机负载
                m->IncLoad();
                LOG(INFO) << "选择主机成功,id:" << id << " 主机ip:" << m->ip << " 主机端口：" << m->port << std::endl;
                if (auto res = cli.Post("/compile_and_run", compile_string, "application/json;charset=utf-8"))
                {
                    if (res->status == 200)
                    {
                        m->DecLoad();
                        *out_json = res->body;
                        LOG(INFO) << "请求编译和运行服务成功\n";
                        break;
                    }
                    m->DecLoad();
                }
                else
                {
                    LOG(ERROR) << "当前主机id:" << id << " 主机ip:" << m->ip << " 主机端口：" << m->port << "可能已离线" << std::endl;
                    _load_blance.OfflineMachine(id);
                    _load_blance.ShowMachines(); // 仅仅是为了用来调试
                }
            }
        }
    };
}