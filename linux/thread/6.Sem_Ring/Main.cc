#include "RIngQueue.hpp"
#include <iostream>
#include <pthread.h>
#include <unistd.h>

// 消费者线程入口函数
void* consumer(void* args)
{
    RIngQueue<int>* rq = static_cast<RIngQueue<int>*>(args);

    while (1)
    {
        // sleep(2);
        int t = 0;
        rq->Pop(&t);
        std::cout << "消费了一个数据 " << t << std::endl;
    }
    return nullptr;
}

// 生产者线程入口函数
void* productor(void* args)
{
    RIngQueue<int>* rq = static_cast<RIngQueue<int>*>(args);
    int i = 1;
    while (1)
    {
        std::cout << "生产一个任务 " << i << std::endl;
        rq->Equeue(i);
        i++;
    }
    return nullptr;
}

// 主线程提供交易场所
int main()
{
    RIngQueue<int>* rq = new RIngQueue<int>();

    pthread_t c[2], p[3];
    pthread_create(c, nullptr, consumer, rq);
    pthread_create(c + 1, nullptr, consumer, rq);
    pthread_create(p, nullptr, productor, rq);
    pthread_create(p + 1, nullptr, productor, rq);
    pthread_create(p + 2, nullptr, productor, rq);

    pthread_join(c[0], nullptr);
    pthread_join(c[1], nullptr);
    pthread_join(p[0], nullptr);
    pthread_join(p[1], nullptr);
    pthread_join(p[2], nullptr);
    return 0;
}
