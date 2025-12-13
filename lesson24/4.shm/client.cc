#include"Shm.hpp"
#include"namedPipe.hpp"
int main()
{
    Shm myshm(User,pathname,proj_id);
    myshm.Clear();
    char*shmaddr=(char*)myshm.Addr();
    char ch='A';

    NamedPipe myfifo(comm_path,User);
    myfifo.OpenForWrite();
    while(ch<='Z')
    {
        shmaddr[ch-'A']=ch;
        ch++;
        std::string temp = "wakeup";
        myfifo.WriteNamePipe(temp);
        sleep(2);
    }
    return 0;
}