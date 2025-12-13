#include"namedPipe.hpp"

int main()
{
    NamedPipe fifo(comm_path,Creater);
    if(fifo.OpenForRead())
    {
        std::cout << "server open named pipe done" << std::endl;
        while(true)
        {
            std::string message;
            int n=fifo.ReadNamedPipe(&message);
            if(n>0)
            {
                std::cout<<"Clinet Say>"<<message<<std::endl;
            }
            else if(n==0)
            {
                std::cout<<"Client quit,Server too"<<std::endl;
                break;
            }
            else
                break;
        }
    }
    return 0;
}