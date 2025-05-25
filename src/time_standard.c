/* coding: utf-8 */
#include"time_standard.h"

bool Get_Time(Time_Param *tp)
{
    time(&tp->time);
    tp->clock = clock();
    return true;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double diff = (double)(t1.clock - t2.clock) / CLOCKS_PER_SEC;
    return diff;
}
