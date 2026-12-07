#include <iostream>
#include <pthread.h>
#include <semaphore.h>
namespace SemModule
{
    const unsigned int defultvalue = 1;
    class Sem
    {
    public:
        Sem(unsigned int sem_value = defultvalue)
        {
            sem_init(&_sem, 0, sem_value);
        }
        ~Sem()
        {
            sem_destroy(&_sem);
        }
        // 等待信号量，将信号量减减，相当于申请使用临界资源
        void P()
        {
            sem_wait(&_sem);
        }
        // 发布信号量，讲信号量加加，相当于释放使用的临界资源
        void V()
        {
            sem_post(&_sem);
        }

    private:
        sem_t _sem;
    };
} // namespace SemModule
