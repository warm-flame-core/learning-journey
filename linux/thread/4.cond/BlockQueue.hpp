// 阻塞队列的实现
#pragma once

#include "Cond.hpp"
#include "Mutex.hpp"
#include <iostream>
#include <queue>
#include <string>

const int defaultcap = 10; // for test

using namespace MutexModule;
using namespace CondModule;

template <typename T>
class BlockQueue
{
private:
    bool IsFull()
    {
        return _q.size() >= _cap;
    }
    bool IsEmpty()
    {
        return _q.empty();
    }

public:
    BlockQueue(int cap = defaultcap)
        : _cap(cap), _csleep_num(0), _psleep_num(0)
    {
    }
    void Equeue(const T& in)
    {
        {
            LockGuard lockguard(_mutex);
            // 生产者调用
            while (IsFull())
            {
                _psleep_num++;
                std::cout << "生产者，进入休眠了: _psleep_num" << _psleep_num << std::endl;
                _full_cond.Wait(_mutex);
                _psleep_num--;
            }
            _q.push(in);

            if (_csleep_num > 0)
            {
                _empty_cond.Signal();
                std::cout << "唤醒消费者..." << std::endl;
            }
        }
    }
    T Pop()
    {
        T data;
        {
            // 消费者调用
            LockGuard lockguard(_mutex);

            while (IsEmpty())
            {
                _csleep_num++;
                _empty_cond.Wait(_mutex);
                _csleep_num--;
            }
            data = _q.front();
            _q.pop();

            if (_psleep_num > 0)
            {
                _full_cond.Signal();
                std::cout << "唤醒生产者" << std::endl;
            }
        }
        return data;
    }
    ~BlockQueue()
    {
    }

private:
    std::queue<T> _q; // 临界资源
    int _cap;         // 容量大小

    Mutex _mutex;
    Cond _full_cond;
    Cond _empty_cond;

    int _csleep_num; // 消费者休眠的个数
    int _psleep_num; // 生产者休眠的个数
};
