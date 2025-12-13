#ifndef __SHM_HPP__
#define __SHM_HPP__

#include<iostream>
#include<cstring>
#include<cerrno>
#include<string>
#include<unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

const char*pathname="/home/zhangwho/lesson20-29/lesson24/4.shm";
const int proj_id=0x66;
const int Creater=1;
const int User=2;
const int BaseSize=4096;


class Shm
{
private:
    key_t Getkey()
    {
        key_t k=ftok(_pathname.c_str(),_proj_id);
        if(k<0)
        {
            perror("ftok");
        }
        return k;
    }

    bool GetShmForCreater()
    {
        if(_who==Creater)
        {
            _shmid=shmget(_key,BaseSize,IPC_CREAT|IPC_EXCL|0666);
            if(_shmid<0)
                perror("shmget");
            else
                return true;
        }
        return false;
    }

    bool GetShmForUser()
    {
        if(_who==User)
        {
            _shmid=shmget(_key,BaseSize,IPC_CREAT|0666);
            if(_shmid<0)
                perror("shmget");
            else
                return true;
        }
        return false;
    }

    void* Attachshm()
    {
        if(_addrshm!=nullptr)
            DetachShm();
        void*shmaddr=shmat(_shmid,nullptr,0);
        if(shmaddr==nullptr)
        {
            perror("shmat");
        }
        return shmaddr;
    }

    void DetachShm()
    {
        if(_addrshm==nullptr)
            return;
        shmdt(_addrshm);
    }

public:
    Shm(int who,std::string pn,int pid)
        :_who(who),_pathname(pn),_proj_id(pid)
    {
        _key=Getkey();
        if(_who==Creater)
            GetShmForCreater();
        else if(_who==User)
             GetShmForUser();
        _addrshm=Attachshm();
    }

    void Clear()
    {
        if(_addrshm!=nullptr)
        {
            memset(_addrshm,0,BaseSize);
        }
    }

    void*Addr()
    {
        return _addrshm;
    }
    
    ~Shm()
    {
        if(_who==Creater)
        {
            shmctl(_shmid,IPC_RMID,nullptr);
        }
    }


private:
    int _who;
    std::string _pathname;
    int _proj_id;
    key_t _key;
    int _shmid;
    void* _addrshm;

};


#endif

