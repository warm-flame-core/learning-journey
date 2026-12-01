#ifndef __THREAD_HPP__
#define __THREAD_HPP__
#include <cstdio>
#include <cstring>
#include <functional>
#include <iostream>
#include <pthread.h>
#include <vector>

namespace ThreadModlue
{
    static int cnt = 1;
    template <class T>
    class Thread
    {
    private:
        // 等价于typedef，把std::function<void()>重命名为fun_t
        using func_t = std::function<void(T)>;
        void EnableDetach()
        {
            _isdetach = true;
            std::cout << _name << " EnableDetach" << std::endl;
        }

        void EnableRunning()
        {
            _isruning = true;
        }

        // pthread_create函数只能回调带有一个void*参数
        // 需要加上static,但是加上之后又访问不到用户设置的回调函数因为没有了this指针
        // 所以pthread_create的最后一个参数传this，强转之后回调内部处理this指针
        static void* Routine(void* args)
        {
            Thread<T>* self = static_cast<Thread<T>*>(args);
            if (self->_isdetach)
            {
                self->Detach();
            }
            self->EnableRunning();
            self->_func(self->_data); // 类内访问回调方法
            return nullptr;
        }

    public:
        Thread(func_t func, T data)
            : _tid(0),
              _isdetach(false),
              _isruning(false),
              _res(nullptr),
              _func(func),
              _data(data)
        {
            _name = "thread-" + std::to_string(cnt++);
        }

        void Detach()
        {
            if (_isdetach)
                return;
            if (_isruning) // 只有线程起来了才有tid，如果是刚启动就设置分离，那么就先使能标记位（还没启动时没有tid）
                pthread_detach(_tid);
            EnableDetach();
        }

        bool Start()
        {
            if (_isruning) // 已经在runing的进程不能再start
                return false;
            int n = pthread_create(&_tid, nullptr, Routine, this);
            if (n != 0)
            {
                std::cerr << "Create Thread Error" << strerror(n) << std::endl;
                return false;
            }
            else
            {
                std::cout << "Start " << _name << " Success" << std::endl;
            }

            return true;
        }

        bool Stop()
        {
            if (_isruning) // 必须时正在runing的进程才能停止
            {
                int n = pthread_cancel(_tid);
                if (n != 0)
                {
                    std::cerr << "Cancel Thread Error" << strerror(n) << std::endl;
                    return false;
                }
                else
                {
                    _isruning = false;
                    std::cout << "Stop " << _name << " Success" << std::endl;
                    return true;
                }
            }
            return false;
        }

        void Join()
        {
            if (_isdetach) // 已经分离的进程不能再join
            {
                std::cout << "Join Error , The " << _name << " Is Detached " << std::endl;
                return;
            }
            int n = pthread_join(_tid, &_res);
            if (n != 0)
            {
                std::cerr << "Join Thread Error" << strerror(n) << std::endl;
            }
            else
            {
                std::cout << "Join Thread Success" << std::endl;
            }
        }

        ~Thread()
        {
        }

    private:
        pthread_t _tid;
        std::string _name;
        bool _isdetach;
        bool _isruning;
        void* _res;
        func_t _func;
        T _data;
    };
} // namespace ThreadModlue
#endif
