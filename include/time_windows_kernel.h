/* coding: utf-8 */
#ifndef _TIME_WINDOWS_KERNEL_H
#define _TIME_WINDOWS_KERNEL_H

#include<stdbool.h>
#include<wdm.h>
#include<ntifs.h>

typedef struct{
    LARGE_INTEGER system_time, counter;
} Time_Param;

bool Get_Time(Time_Param *tp);

double Time_Difference_Second(Time_Param t1, Time_Param t2);

#endif /* _TIME_WINDOWS_KERNEL_H */
