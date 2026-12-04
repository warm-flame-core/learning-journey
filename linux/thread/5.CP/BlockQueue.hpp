// 阻塞队列的实现
#pragma once
#include <pthread.h>
#include <queue>
#include <string>
const int defult = 5; // for test

template <class T>
class BlockQueue
{
private:
    bool IsFull();
    bool IsEmpty();

public:
    BlockQueue(int cap);
    ~BlockQueue();
    // 生产者调用
    void Equeue(const T& in);
    // 消费者调用
    void Pop();

private:
    std::queue<T> _q; // 临界资源
    int _cap;         // 阻塞队列大小
    pthread_mutex_t _mutex;
    // 消费者和生产者用不同的条件变量，这样便于区分两者的阻塞等待
    pthread_cond_t _full_cond;
    pthread_cond_t _empty_cond;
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
BlockQueue<T>::BlockQueue(int cap = default)
    : _cap(cap)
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
    if (IsFull())
    {
        // 队列满了生产者就需要等待队列空出来，需要用条件变量等待
        // 调用成功是挂起进程同时解锁
        // 线程唤醒时从此函数开始，就需要重新申请锁
        // 唤醒时如果申请锁失败就要加入竞争锁
        pthread_cond_wait(&_full_cond, &_mutex);
    }
    _q.push(in);
    pthread_mutex_unlock(&_mutex);
}
template <class T>
void BlockQueue<T>::Pop()
{
    pthread_mutex_lock(&_mutex);
    if (IsEmpty())
    {
        pthread_cond_wait(&_empty_cond, &_mutex);
    }
    T data = _q.front();
    _q.pop();
    pthread_mutex_unlock(&_mutex);
    return data;
}
