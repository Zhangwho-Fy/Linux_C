#include "BlockQueue.hpp"
#include<functional>

class Task
{
public:
private:
};

using task_t =std::function<void()>;

void Download()
{
    std::cout<<"I am downloading ... "<<std::endl;
}