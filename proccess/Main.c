#include"Proccess.h"

//设置带宽1MBps
double bandwidth=1024*1024*1.0;

//传入文件大小和进度条指针
void download(double filesize,callback_t cb) 
{
  double current=0.0;

  printf("download begin, current:%lf\n",current);
  while(current<=filesize)
  {
    //打印当前下载进度
    cb(filesize,current);
    //下载
    usleep(100000);
    current+=bandwidth;
  }
  printf("\ndownload done,filesize:%lf\n",filesize);
}

int main()
{
  download(100*1024*1024,ProcBar); 
  download(10*1024*1024,ProcBar); 
  download(240*1024*1024,ProcBar); 
  return 0;
}
