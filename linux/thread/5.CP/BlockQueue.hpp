// 阻塞队列的实现
#pragma once
#include <iostream>
#include <pthread.h>
#include <queue>
#include <string>
const int defultcnt = 5; // for test

template <class T>
class BlockQueue
{
private:
    bool IsFull();
    bool IsEmpty();

public:
    BlockQueue(int cap = defultcnt);
    ~BlockQueue();
    // 生产者调用
    void Equeue(const T& in);
    // 消费者调用
    T Pop();

private:
    std::queue<T> _q; // 临界资源
    int _cap;         // 阻塞队列大小
    pthread_mutex_t _mutex;
    // 消费者和生产者用不同的条件变量，这样便于区分两者的阻塞等待
    pthread_cond_t _full_cond;
    pthread_cond_t _empty_cond;
    int _csleep_num; // 休眠的消费者数量
    int _psleep_num; // 休眠的生产者数量
};

template <class T>
bool BlockQueue<T>::IsFull()
{
    return _q.size() >= _cap;
}
template <class T>
bool BlockQueue<T>::IsEmpty()
{
    return _q.empty();
}
template <class T>
BlockQueue<T>::BlockQueue(int cap)
    : _cap(cap), _csleep_num(0), _psleep_num(0)
{
    pthread_mutex_init(&_mutex, nullptr);
    pthread_cond_init(&_full_cond, nullptr);
    pthread_cond_init(&_empty_cond, nullptr);
}
template <class T>
BlockQueue<T>::~BlockQueue()
{
    pthread_mutex_destroy(&_mutex);
    pthread_cond_destroy(&_full_cond);
    pthread_cond_destroy(&_empty_cond);
}
template <class T>
void BlockQueue<T>::Equeue(const T& in)
{
    // 队列是临界资源，如队列的时候可能其他线程也要入队列，所以需要互斥锁
    pthread_mutex_lock(&_mutex);

    // pthread_cond_wait是函数有可能会调用失败,失败就立即返回,如果此时队列是满的临界资源就会超载
    // 当消费者的入口函数把生产者唤醒的时候在高频多线程的时候,条件不满足也会唤醒,此时pthread_cond_wait伪唤醒
    // 基于此原因不能用if做单次判断,应该用while循环对每次唤醒做重复判断以增强代码的鲁棒性
    while (IsFull())
    {
        // 队列满了生产者就需要等待队列空出来，需要用条件变量等待
        // 调用成功是挂起进程同时解锁
        // 线程唤醒时从此函数开始，就需要重新申请锁
        // 唤醒时如果申请锁失败就要加入竞争锁
        _psleep_num++;

        pthread_cond_wait(&_full_cond, &_mutex);
        _psleep_num--;
    }
    _q.push(in);

    // 临时方案
    // 生产者生产之后可以保证队列至少有一个产品可以拿出来，如果又消费者休眠，尝试唤醒,下面的消费者函数类似
    if (_csleep_num > 0)
    {
        pthread_cond_signal(&_empty_cond);
        std::cout << "唤醒消费者" << std::endl;
    }

    // 也可以直接唤醒不需要判断，函数支持如果阻塞队列为空的情况
    // 而且可以把唤醒放在解锁的前后条件
    // 如果放在前面，唤醒的线程不能立即拿到锁，因为解锁在后一句，但是不影响，唤醒的线程和其他正常一起竞争锁
    // pthread_cond_signal(&_empty_cond);
    pthread_mutex_unlock(&_mutex);

    // 如果放在后面，唤醒的线程可以立即拿到锁，因为前一句已经解锁了
    // pthread_cond_signal(&_empty_cond);
}
template <class T>
T BlockQueue<T>::Pop()
{
    pthread_mutex_lock(&_mutex);
    // 用while循环重复判断理由同生产者函数
    while (IsEmpty())
    {
        _csleep_num++;
        pthread_cond_wait(&_empty_cond, &_mutex);
        _csleep_num--;
    }
    T data = _q.front();
    _q.pop();

    // 临时方案
    if (_psleep_num > 0)
    {
        pthread_cond_signal(&_full_cond);
        std::cout << "唤醒生产者" << std::endl;
    }

    // 直接唤醒不判断条件
    // pthread_cond_signal(&_full_cond);
    pthread_mutex_unlock(&_mutex);
    return data;
}
