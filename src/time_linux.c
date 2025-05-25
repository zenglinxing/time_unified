/* coding: utf-8 */
#include"time_linux.h"

bool Get_Time(Time_Param *tp)
{
    int clock_func_res = clock_gettime(CLOCK_REALTIME, &tp->ts);
    return clock_func_res == -1;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double sec, nsec;
    sec = t1.ts.tv_sec - t2.ts.tv_sec;
    nsec = t1.ts.tv_nsec - t2.ts.tv_nsec;
    return sec + nsec * 1.e-9;
}
