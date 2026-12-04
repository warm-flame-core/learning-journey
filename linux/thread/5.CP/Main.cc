#include "BlockQueue.hpp"
#include <iostream>
#include <pthread.h>

// 消费者线程入口函数
void* consumer(void* args)
{
    BlockQueue* bq = static_cast<BlockQueue*>(args);
    while (1)
    {
        bq->Pop();
        std::cout << "消费了一个数据" << std::endl;
    }
    return nullptr;
}

// 生产者线程入口函数
void* productor(void* args)
{
    BlockQueue* bq = static_cast<BlockQueue*>(args);
    while (1)
    {
        bq->Equeue();
        std::cout << "生产了一个数据" << std::endl;
    }
    return nullptr;
}

// 主线程提供交易场所
int main()
{
    BlockQueue* bq = new BlockQueue();

    pthread_t c, p;
    pthread_create(&c, nullptr, consumer, bq);
    pthread_create(&p, nullptr, productor, bq);

    pthread_join(c, nullptr);
    pthread_join(p, nullptr);
    return 0;
}
