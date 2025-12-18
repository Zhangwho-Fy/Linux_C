#pragma once
#include <vector>
#include <semaphore.h>
#include<pthread.h>

template <typename T>
class RingQueue
{
private:
    void P(sem_t* sem)
    {
        sem_wait(sem);
    }

    void V(sem_t* sem)
    {
        sem_post(sem);
    }
public:
    RingQueue(int max_cap)
        : _ringqueue(max_cap), _max_cap(max_cap), _c_step(0), _p_step(0)
    {
        sem_init(&_space_sem, 0, _max_cap);
        sem_init(&_data_sem, 0, 0);
        pthread_mutex_init(&_p_mutex,nullptr);
        pthread_mutex_init(&_c_mutex,nullptr);
    }

    void Push(const T& in)
    {
        P(&_space_sem);
        pthread_mutex_lock(&_p_mutex);
        _ringqueue[_p_step++]=in;
        _p_step%=_max_cap;    
        pthread_mutex_unlock(&_p_mutex);
        V(&_data_sem);
    }

    void Pop(T* out)
    {
        P(&_data_sem);
        pthread_mutex_lock(&_c_mutex);
        *out=_ringqueue[_c_step++];
        _c_step%=_max_cap;
        pthread_mutex_unlock(&_c_mutex);
        V(&_space_sem);
    }

    ~RingQueue()
    {
        sem_destroy(&_space_sem);
        sem_destroy(&_data_sem);
        pthread_mutex_destroy(&_p_mutex);
        pthread_mutex_destroy(&_c_mutex);
    }
private:
    int _max_cap;

    int _p_step;
    int _c_step;

    sem_t _space_sem;
    sem_t _data_sem;

    pthread_mutex_t _p_mutex;
    pthread_mutex_t _c_mutex;
    
    std::vector<T> _ringqueue;
};