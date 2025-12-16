#pragma once
#include <iostream>
#include <pthread.h>
#include <string>
#include <functional>


namespace ThreadMoudle
{
    using func_t = std::function<void(std::string)>;
    class Thread
    {
    public:
        Thread(std::string name, func_t func)
            : _name(name), _func(func)
        {
        }

        void Excute()
        {
            _isrunning = true;
            _func(_name);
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
        func_t _func;
    };
}