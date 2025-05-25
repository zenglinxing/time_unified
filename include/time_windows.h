/* coding: utf-8 */
#ifndef _TIME_WINDOWS_H
#define _TIME_WINDOWS_H

#include<stdbool.h>
#include<time.h>
#include<windows.h>

typedef struct{
    time_t time;
    LARGE_INTEGER counter;
} Time_Param;

bool Get_Time(Time_Param *tp);

double Time_Difference_Second(Time_Param t1, Time_Param t2);

#endif /* _TIME_WINDOWS_H */
