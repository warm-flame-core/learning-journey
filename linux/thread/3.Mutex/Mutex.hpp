#pragma once
#include <iostream>
#include <pthread.h>

namespace MutexModule
{
    class Mutex
    {
    public:
        Mutex()
        {
            pthread_mutex_init(&_lock, nullptr);
        }
        void Lock()
        {
            pthread_mutex_lock(&_lock);
        }
        void Unlock()
        {
            pthread_mutex_unlock(&_lock);
        }
        ~Mutex()
        {
            pthread_mutex_destroy(&_lock);
        }

    private:
        pthread_mutex_t _lock;
    };

    // 使用MutexGuard实现自动解锁
    class MutexGuard
    {
    public:
        MutexGuard(Mutex& lock)
            : _mutex(lock)
        {
            _mutex.Lock();
        }
        ~MutexGuard()
        {
            _mutex.Unlock();
        }

    private:
        Mutex& _mutex;
    };
} // namespace MutexModule
