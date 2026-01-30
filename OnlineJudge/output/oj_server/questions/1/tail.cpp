#ifndef COMPILER_ONLINE
#include "header.cpp"
#endif

void Test1()
{
    //匿名对象调用方法
    bool ret=Solution().isPalindrome(121);
    if(ret)
    {
        std::cout<<"通过用例1"<<std::endl;
    }
    else
    {
        std::cout<<"未通过用例1："<<121<<std::endl;
    }
}

void Test2()
{
    bool ret=Solution().isPalindrome(-19);
    if(!ret)
    {
        std::cout<<"通过用例2"<<std::endl;
    }
    else
    {
        std::cout<<"未通过用例2："<<-19<<std::endl;
    }
}

int main()
{
    Test1();
    Test2();
    return 0;
}