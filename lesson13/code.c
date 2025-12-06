#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>

//int main()
//{
//  while(1)
//  {
//    int i=10;
//    (void)i;
//    //printf("hello proccess!\n");
//  }
//  return 0;
//}

//int main()
//{
//  pid_t id=fork();
//  if(id==0)
//  {
//    while(1)
//    {
//      printf("I am child,pid=%d,ppid=%d\n",getpid(),getppid());
//      sleep(1);
//    }
//  }
//  else
//  {
//    int cnt=5;
//    while(cnt--)
//    {
//      printf("I am parent,pid=%d,ppid=%d\n",getpid(),getppid());
//      sleep(1);
//    }
//  }
//  return 0;
//}
//
//int main(int argc,char *argv[])
//{
//  for(int i=0;i<argc;i++)
//  {
//    printf("argc[%d]:%s\n",i,argv[i]);
//  }
//
//  return 0;
//}

//int main()
//{
//  extern char** environ;
//  for(int i=0;i<10;i++)
//  {
//    printf("env[%d]->%s\n",i,environ[i]);
//  }
//  return 0;
//}


//int main(int argc,char* argv[],char* environ[])
//{
//  for(int i=0;i<10;i++)
//  {
//    printf("env[%d]->%s\n",i,environ[i]);
//  }
//  return 0;
//}


int main()
{
  int g_val=100;
  pid_t id=fork();
  if(id==0)
  {
    int cnt=5;
    while(1)
    {
      printf("i am child,g_val=%d,&g_val=%p\n",g_val,&g_val);
      g_val-=cnt;
      sleep(1);
    }
  }
  else
  {
    while(1)
    {
      printf("i am parent,g_val=%d,&g_val=%p\n",g_val,&g_val);
      sleep(1);
    }
  }
  return 0;
}
