#include "Thread.hpp"
#include <unistd.h>
int main()
{
    using namespace ThreadModlue;
    Thread t([]()
             {
        while(1)
        {
            std::cout << "hello world" << std::endl;
            sleep(1);
        } });
    t.Detach();
    t.Start();
    sleep(5);
    t.Stop();
    sleep(5);
    t.Join();
    return 0;
}
