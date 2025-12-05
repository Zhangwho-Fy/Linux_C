#pragma once

#include<stdio.h>
#include<unistd.h>
#include<string.h>

//extern void ForTest();

//函数指针
typedef void(*callback_t)(double,double);

//传入文件总量和当前下载量
void ProcBar(double,double);
