#pragma once
#include "Mutex.hpp"
#include "Sem.hpp"
#include <vector>
template <class T>
class RIngQueue
{
    static const int defultcnt = 5;

public:
    RIngQueue(int cap = defultcnt)
        : _rq(cap),
          _cap(cap),
          _blank_sem(cap),
          _p_step(0),
          _data_sem(0),
          _c_step(0)
    {
    }
    void Equeue(const T& in)
    {
        // 生产者函数

        // 申请信号量
        _blank_sem.P();
        {
            MutexModule::LockGuard Plock(_p_mutex);
            // 往队列里面放数据
            _rq[_p_step++] = in;
            // 防止回绕
            _p_step %= _cap;
        }
        // 释放消费者信号量
        _data_sem.V();
    }
    void Pop(T* out)
    {
        // 可以P之前之后都可以加锁或者解锁，但是P之后加锁效率更高
        // P之后加锁可以先让进程先瓜分资源再去竞争锁，相当于提前预定
        // 预定好了在用锁规定一次只能一个进程操作
        // 如果是P之前加锁那么瓜分资源只能一次一个进程瓜分一个，效率低
        _data_sem.P();
        {
            MutexModule::LockGuard Plock(_c_mutex);
            *out = _rq[_c_step++];
            _c_step %= _cap;
        }
        _blank_sem.V();
    }
    ~RIngQueue()
    {
    }

private:
    std::vector<T> _rq;
    int _cap;

    // 生产者
    SemModule::Sem _blank_sem; // 环形队列中空位置信号量
    int _p_step;
    // 消费者
    SemModule::Sem _data_sem; // 环形队列中数据位置信号量
    int _c_step;

    MutexModule::Mutex _p_mutex; // 生产者的锁
    MutexModule::Mutex _c_mutex; // 消费者的锁
};
