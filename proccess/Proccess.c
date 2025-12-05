#include"Proccess.h"

//void ForTest()
//{
//  printf("just test!\n");
//  printf("just test!\n");
//  printf("just test!\n");
//  printf("just test!\n");
//  printf("just test!\n");
//  printf("just test!\n");
//  printf("just test!\n");
//}

//#define Length 101
//#define Style '='
//
////显示下载没有卡住
//const char *lable="|/-\\";
//
//void ProcBar(double total,double current)
//{
//  char bar[Length];
//  //初始化
//  memset(bar,'\0',sizeof(bar));
//  //进度条长度
//  int len=strlen(lable);
//
//  int cnt=0;
//  double rate=(current*100.0)/total;
//  //打印长度
//  int loop_count=(int)rate;
//  while(cnt<=loop_count)
//  {
//    bar[cnt++]=Style;
//  }
//  printf("[%-101s][%5.1f%%][%c]\r",bar,rate,lable[cnt%len]);
//  fflush(stdout);
//}
#define BAR_LENGTH 100
#define FILL_STR  "█"   // 已完成：实心块（字符串）
#define EMPTY_STR "░"   // 未完成：空心块（字符串）
#define ARROW_STR "▷"   // 箭头：进度指示（字符串）
#define color_green "\033[32m"
#define color_yellow "\033[33m"
#define color_reset "\033[0m"

//显示下载没有卡住
const char *lable="|/-\\";

void ProcBar(double total,double current)
{
  char bar[1024]={0};
  //初始化
  memset(bar,'\0',sizeof(bar));
  //进度条长度
  int len=strlen(lable);

  
  double rate=(current*100.0)/total;
  if(rate>100)rate=100;
  int filled=(int)(rate* BAR_LENGTH/100.0);
  //打印长度
  int i=0;
  for(;i<BAR_LENGTH;i++)
  {
    if(i<filled-1&&filled>0)
      strcat(bar,FILL_STR);
    else if(i==filled-1&&filled>0)
      strcat(bar,ARROW_STR);
    else
      strcat(bar,EMPTY_STR);
  }
  printf(color_green "[%s]" color_reset " " color_yellow "[%5.1f%%]" color_reset " ""[%c]\r",bar,rate,lable[(int)rate%len]);
  fflush(stdout);
}
