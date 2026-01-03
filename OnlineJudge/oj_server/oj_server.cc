#include "../comm/httplib.h"
#include "oj_control.hpp"

#include <signal.h>

using namespace httplib;
using namespace ns_control;

static Control *ctrl_ptr = nullptr;

void Recovery(int signo)
{
    ctrl_ptr->RecoveryMachine();
}


int main()
{
    signal(SIGQUIT, Recovery);

    Server svr;
    Control ctrl;

    ctrl_ptr = &ctrl;

    //1.获取题目列表
    svr.Get("/question_list",[&ctrl](const Request &req, Response &resp){
        std::string html;
        ctrl.AllQuestions(&html);
        resp.set_content(html,"text/html;charset=utf-8");
    });
    //2.根据用户获取的题目编号返回题目内容
    //如：/question/13
    //R"()"，即raw string，原始字符串，保持字符串原貌，无需转义
    svr.Get(R"(/question/(\d+))",[&ctrl](const Request &req, Response &resp){
        std::string html;
        std::string number=req.matches[1];
        ctrl.OneQuetion(number,&html);
        resp.set_content(html,"text/html;charset=utf-8");
    });
    //3.用户提交代码提供判题功能
    svr.Post(R"(/judge/(\d+))",[&ctrl](const Request &req,Response &resp){
        std::string number=req.matches[1];
        std::string out_json;
        ctrl.Judge(number,req.body,&out_json);
        resp.set_content(out_json,"application/json;charset=utf-8");
    });

    svr.set_base_dir("./wwwroot");
    svr.listen("0.0.0.0",8080);
    return 0;
}