#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>

int main()
{
  pid_t id=fork();
  pid_t pid=getpid();
  pid_t ppid=getppid();
  if(id==-1)
    return 1;
  else
  {
    if(id==0)
    {
      while(1)
      {
        printf("I am child! PID=%d,PPID=%d,ID=%d\n",pid,ppid,id);
        sleep(1);
      }
    }
    else 
    {
      while(1)
      {
        printf("I am parent! PID=%d,PPID=%d,ID=%d\n",pid,ppid,id);
        sleep(1);
      }
    }
  }
  return 0;
}
