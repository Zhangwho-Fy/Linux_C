#include<stdio.h>

int AddToTarget(int start,int end)
{
  int i=start;
  int sum=0;
  for(;i<=end;i++)
  {
    sum+=i;
  }
  return sum;
}

int main()
{
  printf("hello\n");
  printf("%d\n",AddToTarget(1,10));
  printf("hello\n");
  return 0;
}
