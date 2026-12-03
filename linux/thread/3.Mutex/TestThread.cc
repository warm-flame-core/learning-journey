#include "Mutex.hpp"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <unistd.h>
using namespace MutexModule;

int ticket = 100;
// 初始化全局的锁
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

class ThreadDate
{
public:
    ThreadDate(const std::string& n, Mutex& lock)
        : _name(n),
          _lock(&lock)
    {
    }
    ~ThreadDate()
    {
    }
    std::string _name;
    Mutex* _lock;
};

void* route(void* arg)
{
    ThreadDate* td = static_cast<ThreadDate*>(arg);
    while (1)
    {
        // pthread_mutex_lock(&lock);
        // pthread_mutex_lock(td->_lock);
        // td->_lock->Lock();

        {
            // 临时变量，外部引用，临时变量出作用域自动销毁，销毁调用解锁
            // RAII 风格
            MutexGuard Mutex(*td->_lock);
            if (ticket > 0)
            {
                // 使用usleep使其更容易陷入内核，在Linux里面陷入内核更有概率切换线程
                usleep(1000);
                printf("%s sells ticket:%d\n", td->_name.c_str(), ticket);
                ticket--;
                // pthread_mutex_unlock(&lock);
                // pthread_mutex_unlock(td->_lock);
                // td->_lock->Unlock();
            }
            else
            {
                // pthread_mutex_unlock(&lock);
                // pthread_mutex_unlock(td->_lock);
                // td->_lock->Unlock();
                break;
            }
        }
    }
    return nullptr;
}
int main(void)
{
    // pthread_mutex_t lock;
    // pthread_mutex_init(&lock, nullptr);

    Mutex lock;
    pthread_t t1, t2, t3, t4;
    ThreadDate* td1 = new ThreadDate("thread-1", lock);
    pthread_create(&t1, NULL, route, td1);
    ThreadDate* td2 = new ThreadDate("thread-2", lock);
    pthread_create(&t2, NULL, route, td2);
    ThreadDate* td3 = new ThreadDate("thread-3", lock);
    pthread_create(&t3, NULL, route, td3);
    ThreadDate* td4 = new ThreadDate("thread-4", lock);
    pthread_create(&t4, NULL, route, td4);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);
    // pthread_mutex_destroy(&lock);
    return 0;
}
