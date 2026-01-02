#include "compile_run.hpp"
#include "../comm/httplib.h"

using namespace ns_compile_and_run;
using namespace httplib;

void Usage(char *proc)
{
    std::cout << "Usage:\n\t" << proc << " port" << std::endl;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        Usage(argv[0]);
        return 1;
    }
    Server svr;
    svr.Post("/compile_and_run", [](const Request &req, Response &resp)
             {
        std::string injson=req.body;
        std::string outjson;
        if(!injson.empty())
        {
            CompileAndRun::Start(injson,&outjson);
        resp.set_content(outjson,"application/json;charset=utf-8");
        } });
    svr.listen("0.0.0.0", atoi(argv[1]));
    return 0;
}