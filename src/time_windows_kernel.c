/* coding: utf-8 */
#include"time_unified.h"
#include<wdm.h>
#include<ntifs.h>

bool Get_Time(Time_Param *tp)
{
    LARGE_INTEGER system_time, counter;
    KeQuerySystemTime(&system_time);
    tp->second = system_time.QuadPart;
    counter = KeQueryPerformanceCounter(NULL);
    tp->counter = counter.QuadPart;
    return true;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double sec, nsec;
    sec = t1.second - t2.second;
    nsec = t1.nanosecond - t2.nanosecond;
    return sec + nsec * 1.e-9;
}

/*double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    LARGE_INTEGER time_frequecy;
    KeQueryPerformanceFrequency(&time_frequecy);
    double time_diff = (double)(t1.counter - t2.counter) / time_frequecy.QuadPart;
    return time_diff;
}*/
