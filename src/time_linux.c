/* coding: utf-8 */
#include"time_unified.h"
#include<time.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

bool Get_Time(Time_Param *tp)
{
    struct timespec ts;
    int clock_func_res = clock_gettime(CLOCK_REALTIME, &ts);
    tp->second = ts.tv_sec;
    tp->nanosecond = ts.tv_nsec;
    tp->counter = clock();
    return clock_func_res == 0;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double sec, nsec;
    sec = t1.second - t2.second;
    nsec = t1.nanosecond - t2.nanosecond;
    return sec + nsec * 1.e-9;
}

char *Time_String(Time_Param tp)
{
    struct tm tm_info;
    char str_pre[100], *str_general=(char*)malloc(100);
    size_t len_pre, len_general;
    uint64_t ms, us, ns;
    ms = (tp.nanosecond/1000000)%1000;
    us = (tp.nanosecond/1000)%1000;
    ns = tp.nanosecond%1000;
    ctime_r(&tp.second, str_pre);
    len_pre = strlen(str_pre);
    str_pre[len_pre-1] = '\0';
    sprintf(str_general, "%s - %3ld ms | %3ld us | %3lu ns", str_pre, ms, us, ns);
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}
