#include"Shm.hpp"
#include"namedPipe.hpp"
int main()
{
    Shm myshm(Creater,pathname,proj_id);
    char*shmaddr=(char*)myshm.Addr();

    NamedPipe myfifo(comm_path,Creater);
    myfifo.OpenForRead();

    while(true)
    {
        std::string temp;
        int n=myfifo.ReadNamedPipe(&temp);
        if(!n)break;
        std::cout<<"shm memory content:"<<shmaddr<<std::endl;
        sleep(1);
    }
    return 0;
}