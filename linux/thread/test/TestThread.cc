#include <cstdio>
#include <cstring>
#include <iostream>
#include <pthread.h>
#include <string>
#include <unistd.h>
#include <vector>

void* routine(void* args)
{
    std::string name = static_cast<const char*>(args);
    sleep(1);

    int cnt = 5;
    while (cnt--)
    {
        sleep(1);
        std::cout << "副线程" << name << std::endl;
    }
    return nullptr;
}
int main()
{
    std::vector<pthread_t> tids;
    for (int i = 0; i < 10; i++)
    {
        pthread_t tid;
        char* id = new char[64];
        snprintf(id, 64, "thread-%d", i);
        int n = pthread_create(&tid, nullptr, routine, id);
        if (n == 0)
            tids.push_back(tid);
        else
            continue;
    }
    for (int i = 0; i < 10; i++)
    {
        int n = pthread_join(tids[i], nullptr);
        if (n == 0)
        {
            std::cout << "等待成功" << std::endl;
        }
    }
    return 0;
}

// void* routine(void* args)
// {
//     int cnt = 5;
//     // 可以自己要求分家，也可以父进程要求分离，分离之后就不可以join了
//     pthread_detach(pthread_self());
//     while (cnt--)
//     {
//         sleep(1);
//     }

//     return nullptr;
// }

// int main()
// {
//     pthread_t tid;
//     pthread_create(&tid, nullptr, routine, (void*)"thread-1");
//     pthread_detach(tid);
//     std::cout << "新线程被取消" << std::endl;

//     int cnt = 5;
//     while (cnt--)
//     {
//         std::cout << "main线程名字: " << std::endl;
//         sleep(1);
//     }

//     int n = pthread_join(tid, nullptr);
//     if (n != 0)
//     {
//         std::cout << "pthread_join error: " << strerror(n) << std::endl;
//     }
//     else
//     {
//         std::cout << "pthread_join success: " << strerror(n) << std::endl;
//     }
//     return 0;
// }

// class Task
// {
// public:
//     Task(int a, int b)
//         : _a(a), _b(b)
//     {
//     }
//     int Exxcute()
//     {
//         return _a + _b;
//     }

// private:
//     int _a;
//     int _b;
// };

// class Result
// {

// public:
//     Result(int result) : _result(result) {};
//     ~Result()
//     {
//     }
//     int GetResult()
//     {
//         return _result;
//     }

// private:
//     int _result;
// };

// void* routine(void* args)
// {
//     Task* t = static_cast<Task*>(args);
//     Result* r = new Result(t->Exxcute());
//     // return r;
//     pthread_exit(r);
// }

// int main()
// {
//     Task* t = new Task(10, 20);
//     pthread_t tid;
//     int n = pthread_create(&tid, nullptr, routine, t);

//     Result* ret = nullptr;
//     pthread_join(tid, (void**)&ret);
//     int m = ret->GetResult();
//     std::cout << "10+20 = " << m << std::endl;
//     delete ret;
//     delete t;
//     return 0;
// }

// int flag = 100;
// void showtid(pthread_t& tid)
// {
//     printf("tid: 0x%lx\n", tid);
// }

// std::string FormatId(const pthread_t& tid)
// {
//     char id[64];
//     snprintf(id, sizeof(id), "0x%lx", tid);
//     return id;
// }
// // code done, result ok
// // code done, result not ok
// // code no finish
// void* routine(void* args)
// {
//     std::string name = static_cast<const char*>(args);
//     pthread_t tid = pthread_self();
//     int cnt = 5;
//     while (cnt)
//     {
//         std::cout << "我是一个新线程: 我的名字是: " << name << " 我的Id是: " << FormatId(tid) << std::endl;
//         sleep(1);
//         cnt--;
//         flag++;
//     }
//     return (void*)123; // 暂时：线程退出的时候的退出码
// }

// int main()
// {
//     pthread_t tid;
//     int n = pthread_create(&tid, nullptr, routine, (void*)"thread-1");

//     showtid(tid);

//     int cnt = 5;
//     while (cnt)
//     {
//         std::cout << "我是main线程: 我的名字是: main thread" << " 我的Id是: "
//                   << FormatId(pthread_self()) << ", flag: " << flag << std::endl;
//         sleep(1);
//         cnt--;
//     }

//     void* ret = nullptr; // ret也是一个变量！！也有空间哦！

//     // 等待的目标线程，如果异常了，整个进程都退出了，包括main线程，所以，join异常，没有意义，看也看不到！
//     // jion都是基于：线程健康跑完的情况，不需要处理异常信号，异常信号，是进程要处理的话题！！！
//     pthread_join(tid, &ret); // 为什么在join的时候，没有见到异常相关的字段呢？？

//     std::cout << "ret is : " << (long long int)ret << std::endl;

//     return 0;
// }

// void* threadrun(void* args)
// {
//     std::string name = (const char*)args;
//     while (true)
//     {
//         sleep(1);
//         std::cout << "我是新线程: name: " << name << ", pid: " << getpid() << std::endl;
//         int a = 10;
//         a /= 0;
//     }
//     return nullptr;
// }

// int main()
// {
//     pthread_t tid;
//     pthread_create(&tid, nullptr, threadrun, (void*)"thread-1");

//     while (true)
//     {
//         std::cout << "我是主线程..." << ", pid: " << getpid() << std::endl;
//         sleep(1);
//     }
//     return 0;
// }
