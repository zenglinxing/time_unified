/* coding: utf-8 */
#ifndef _TIME_STANDARD_H
#define _TIME_STANDARD_H

#include<stdbool.h>
#include<time.h>

typedef struct{
    time_t time;
    clock_t clock;
} Time_Param;

bool Get_Time(Time_Param *tp);

double Time_Difference_Second(Time_Param t1, Time_Param t2);

char *Time_String(Time_Param tp);

#endif /* _TIME_STANDARD_H */
