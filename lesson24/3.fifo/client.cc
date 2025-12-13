#include"namedPipe.hpp"

int main()
{
    NamedPipe fifo(comm_path,User);
    if(fifo.OpenForWrite())
    {
        std::cout<<"client open namedpipe done"<<std::endl;
        while(true)
        {
            std::cout<<"Please Enter>";
            std::string message;
            std::getline(std::cin,message);
            fifo.WriteNamePipe(message);
        }
    }
    return 0;
}