#include "Thread.hpp"
#include <unistd.h>
void Count(int cnt)
{
    while (cnt--)
    {
        std::cout << "是副进程" << cnt << std::endl;
        sleep(1);
    }
}
int main()
{
    using namespace ThreadModlue;
    int cnt = 10;
    Thread<int> t(Count, cnt);
    t.Detach();
    t.Start();
    sleep(5);
    t.Stop();
    sleep(5);
    t.Join();
    return 0;
}
