/* coding: utf-8 */
#include"time_windows_kernel.h"

bool Get_Time(Time_Param *tp)
{
    KeQuerySystemTime(&tp->system_time);
    tp->counter = KeQueryPerformanceCounter(NULL);
    return true;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    LARGE_INTEGER time_frequecy;
    KeQueryPerformanceFrequency(&time_frequecy);
    double time_diff = (double)(t1.counter.QuadPart - t2.counter.QuadPart) / time_frequecy.QuadPart;
    return time_diff;
}
