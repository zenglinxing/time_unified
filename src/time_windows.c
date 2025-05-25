/* coding: utf-8 */
#include"time_windows.h"

bool Get_Time(Time_Param *tp)
{
    tp->time = time(NULL);
    bool QPC_bool = QueryPerformanceCounter(&tp->counter);
    return QPC_bool;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    LARGE_INTEGER time_frequecy;
    QueryPerformanceFrequency(&time_frequecy);
    double time_diff = (double)(t1.counter.QuadPart - t2.counter.QuadPart) / time_frequecy.QuadPart;
    return time_diff;
}
