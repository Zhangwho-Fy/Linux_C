#include "../comm/httplib.h"

using namespace httplib;

int main()
{
    Server svr;
    //1.获取题目列表
    svr.Get("/",[](const Request &req, Response &resp){
        resp.set_content("这是所有题目的列表","text/plain;charset=utf-8");
    });
    //2.根据用户获取的题目编号返回题目内容
    //如：/question/13
    //R"()"，即raw string，原始字符串，保持字符串原貌，无需转义
    svr.Get(R"(/question/(\d+))",[](const Request &req, Response &resp){
        std::string number=req.matches[1];
        resp.set_content("这是指定的一道题："+number,"text/plain;charset=utf-8");
    });
    //3.用户提交代码提供判题功能
    svr.Get(R"(/judge/(\d+))",[](const Request &req,Response &resp){
        std::string number=req.matches[1];
        resp.set_content("这是指定题目的判题："+number,"text/plain;charset=utf-8");
    });

    svr.set_base_dir("./wwwroot");
    svr.listen("0.0.0.0",8080);
    return 0;
}