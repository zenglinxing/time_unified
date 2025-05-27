/* coding: utf-8 */
#ifndef _TIME_WINDOWS_H
#define _TIME_WINDOWS_H

#include<stdbool.h>
#include<windows.h>

typedef struct{
    FILETIME filetime;
} Time_Param;

bool Get_Time(Time_Param *tp);

double Time_Difference_Second(Time_Param t1, Time_Param t2);

char *Time_String(Time_Param tp);

#endif /* _TIME_WINDOWS_H */
