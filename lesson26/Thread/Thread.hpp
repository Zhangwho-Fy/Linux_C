#pragma once
#include <iostream>
#include <pthread.h>
#include <string>
#include <functional>

namespace ThreadMoudle
{
    class ThreadData
    {
    public:
        ThreadData(const std::string &name, pthread_mutex_t *lock) : _name(name), _lock(lock)
        {
        }

    public:
        std::string _name;
        pthread_mutex_t *_lock;
    };

    using func_t = std::function<void(ThreadData *td)>;

    class Thread
    {
    public:
        Thread(const std::string &name, func_t func, ThreadData *td) : _name(name), _func(func), _td(td)
        {
        }

        void Excute()
        {
            _isrunning = true;
            _func(_td);
            _isrunning = false;
        }

        std::string Name()
        {
            return _name;
        }

        static void *ThreadRoutine(void *args)
        {
            Thread *self = static_cast<Thread *>(args);
            self->Excute();
            return nullptr;
        }

        bool Start()
        {
            int n = ::pthread_create(&_tid, nullptr, ThreadRoutine, static_cast<void *>(this));
            if (n != 0)
                return false;
            return true;
        }

        void Stop()
        {
            if (_isrunning)
            {
                pthread_cancel(_tid);
                _isrunning = false;
            }
        }

        void Join()
        {
            pthread_join(_tid, nullptr);
        }

        ~Thread()
        {
        }

    private:
        pthread_t _tid;
        std::string _name;
        bool _isrunning;
        func_t _func; // 线程要执行的回调函数
        ThreadData *_td;
    };
}