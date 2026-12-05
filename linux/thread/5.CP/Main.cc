#include "BlockQueue.hpp"
#include "Task.hpp"
#include <iostream>
#include <pthread.h>
#include <unistd.h>

// 消费者线程入口函数
void* consumer(void* args)
{
    BlockQueue<task_t>* bq = static_cast<BlockQueue<task_t>*>(args);
    while (1)
    {
        task_t data = bq->Pop();
        std::cout << "消费了一个数据" << std::endl;

        data();
    }
    return nullptr;
}

// 生产者线程入口函数
void* productor(void* args)
{
    BlockQueue<task_t>* bq = static_cast<BlockQueue<task_t>*>(args);
    while (1)
    {
        sleep(1);
        bq->Equeue(Download);
        // std::cout << "生产了一个数据" << data << std::endl;
    }
    return nullptr;
}

// 主线程提供交易场所
int main()
{
    BlockQueue<task_t>* bq = new BlockQueue<task_t>();

    pthread_t c, p;
    pthread_create(&c, nullptr, consumer, bq);
    pthread_create(&p, nullptr, productor, bq);

    pthread_join(c, nullptr);
    pthread_join(p, nullptr);
    return 0;
}
