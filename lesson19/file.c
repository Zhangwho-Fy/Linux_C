#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<unistd.h>
#include<string.h>

int main()
{
  const char*filename="log.txt";
  int fd=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  dup2(fd,1);
  printf("hello printf\n");
  fprintf(stdout,"hello fprintf\n");
  const char* msg="hello write\n";
  write(1,msg,strlen(msg));
  fork();















//  FILE*fp=fopen("log1.txt","w");
//  fprintf(fp,"I miss you!\n");
//  close(3);
//








 // int fd=open("log1.txt",O_WRONLY|O_CREAT|O_TRUNC,0666);
 // FILE* fp=fopen("log2.txt","w");
 // char msg[]="I miss you!\n";
 // fwrite(msg,strlen(msg),sizeof(char),fdopen(fd,"w"));
 // fwrite(msg,strlen(msg),sizeof(char),fp);
 // close(fd);
 // fclose(fp);


//  fprintf(stdout,"I am stdout\n");
//  fprintf(stdout,"I am stdout\n");
//  fprintf(stdout,"I am stdout\n");
//  fprintf(stdout,"I am stdout\n");
//  fprintf(stdout,"I am stdout\n");
//
//  fprintf(stderr,"I am stderr\n");
//  fprintf(stderr,"I am stderr\n");
//  fprintf(stderr,"I am stderr\n");
//  fprintf(stderr,"I am stderr\n");
//  fprintf(stderr,"I am stderr\n");
//



















  //char filename[]="log.txt";
  //int fd=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //dup2(fd,1);
  //printf("I am stdout!\n");
  //printf("I am stdout!\n");
  //printf("I am stdout!\n");
  //printf("I am stdout!\n");
  //fflush(stdout);
  //close(fd);



  
  
  
  
  //char filename[]="log.txt";
  //int fd1=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //int fd2=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //int fd3=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //int fd4=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //int fd5=open(filename,O_WRONLY|O_CREAT|O_TRUNC,0666);
  //printf("fd1=%d\n",fd1);
  //printf("fd2=%d\n",fd2);
  //printf("fd3=%d\n",fd3);
  //printf("fd4=%d\n",fd4);
  //printf("fd5=%d\n",fd5);
  //close(fd1);
  //close(fd2);
  //close(fd3);
  //close(fd4);
  //close(fd5);







//  int cnt=10;
//  char buf[]="I miss you\n";
//  while(cnt--)
//  {
//    write(fd,buf,strlen(buf));
//  }
//  close(fd);








  //char filename[]="log.txt";
  //FILE*fp=fopen(filename,"r");
  //char dest[512]={0};
  //fread(dest,512,1,fp);
  //printf("%s",dest);
  //fclose(fp);
  //char filename[]="log.txt";
  //FILE*fp= fopen(filename,"w");
  //int cnt=10;
  //while(cnt--)
  //{
  //  fprintf(fp,"I miss you %d days.\n",cnt);
  //}
  //fclose(fp);
  return 0;
}
