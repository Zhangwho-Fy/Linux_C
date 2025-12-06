#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>
#include<sys/wait.h>

//int main()
//{
//  for(int i=0;i<256;i++)
//  {
//    printf("退出码为：%d->%s\n",i,strerror(i));
//  }
//  return 100;
//}

//int div(int x,int y)
//{
//  return x/y;
//}
//
//int main()
//{
//  int x=div(1,0);
//  (void)x;
//  printf("I LOVE YOU!\n");
//  return 0;
//}

//int main()
//{
//  while(1)
//  {
//    printf("I miss you so much,pid=%d\n",getpid());
//    sleep(1);
//  }
//  return 0;
//}
//
//
//int main()
//{
//  pid_t id=fork();
//  if(id==0)
//  {
//    printf("I am child\n");
//    int x=1/0;
//    (void)x;
//  }
//  else
//  {
//    int status=0;
//    waitpid(id,&status,0);
//    printf("pid=%d,退出码：%d,信号：%d\n",id,status>>8&0xFF,status&0x7F); 
//    id=fork();
//    if(id==0)
//    {
//      printf("I LOVE YOU!");
//      _exit(19);
//    }
//    else
//    {
//      status=0;
//      waitpid(id,&status,0);
//      printf("pid=%d,退出码：%d,信号：%d\n",id,status>>8&0xFF,status&0x7F); 
//    }
//  }
//  return 0;
//}

//int main()
//{
//  printf("start!\n");
//  execl("/usr/bin/ls","ls","-l","-a",NULL);
//  printf("end!\n");
//  return 0;
//}

int main()
{
  printf("start\n");
  pid_t id=fork();
  if(id==0)
  {
    char* arg[]={"testcpp.exe",NULL};
    execv("/home/zhangwho/lesson14/testcpp.exe",arg);
  }
  else
  {
    wait(NULL);
    printf("end!\n");
  }
  return 0;
}
