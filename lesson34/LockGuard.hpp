#pragma once

#include <pthread.h>

class LockGuard
{
public:
    LockGuard(pthread_mutex_t *mutex)
    {
        pthread_mutex_lock(mutex);
    }
    ~LockGuard()
    {
        pthread_mutex_unlock(mutex);
    }

private:
    pthread_mutex_t *mutex;
};