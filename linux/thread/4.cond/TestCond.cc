#include <iostream>
#include <pthread.h>
#include <string>
#include <unistd.h>
#include <vector>
#define NUM 5

pthread_mutex_t glock = PTHREAD_MUTEX_INITIALIZER; // 定义全局的锁
pthread_cond_t gcond = PTHREAD_COND_INITIALIZER;   // 定义全局的条件变量

int cnt = 100;
void* threadrun(void* args)
{
    std::string name = static_cast<const char*>(args);
    while (1)
    {
        pthread_mutex_lock(&glock);
        // 进程要等是因为临界资源不满足，但是判断临界资源本身就在临界区内
        // 所以线程等待与同步需要在临界区内即加锁和解锁之间
        pthread_cond_wait(&gcond, &glock); // 对于临界资源不满足条件时会解锁
        std::cout << name << "计算:" << cnt++ << std::endl;
        pthread_mutex_unlock(&glock);
    }

    return nullptr;
}

int main()
{
    std::vector<pthread_t> threads;
    for (int i = 0; i < NUM; i++)
    {
        pthread_t tid;
        char* name = new char[64];
        snprintf(name, 64, "thread-%d", i);
        int n = pthread_create(&tid, nullptr, threadrun, name);
        if (n != 0)
            continue;
        threads.push_back(tid);
    }
    while (1)
    {
        std::cout << "唤醒所有进程.." << std::endl;
        pthread_cond_broadcast(&gcond);
        // std::cout << "唤醒一个进程.." << std::endl;
        // pthread_cond_signal(&gcond);
        sleep(1);
    }
    for (auto& e : threads)
    {
        int m = pthread_join(e, nullptr);
    }
    return 0;
}
