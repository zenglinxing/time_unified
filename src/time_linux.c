/* coding: utf-8 */
#include"time_linux.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

bool Get_Time(Time_Param *tp)
{
    int clock_func_res = clock_gettime(CLOCK_REALTIME, &tp->ts);
    return clock_func_res == 0;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double sec, nsec;
    sec = t1.ts.tv_sec - t2.ts.tv_sec;
    nsec = t1.ts.tv_nsec - t2.ts.tv_nsec;
    return sec + nsec * 1.e-9;
}

char *Time_String(Time_Param tp)
{
    struct tm tm_info;
    char str_pre[100], *str_general=(char*)malloc(100);
    size_t len_pre, len_general;
    uint64_t ms, us, ns;
    ms = (tp.ts.tv_nsec/10000)%1000;
    us = (tp.ts.tv_nsec/10)%1000;
    ns = (tp.ts.tv_nsec%10)*100;
    ctime_r(&tp.ts.tv_sec, str_pre);
    len_pre = strlen(str_pre);
    str_pre[len_pre-1] = '\0';
    sprintf(str_general, "%s - %3ld ms | %3ld us | %3lu ns", str_pre, ms, us, ns);
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}
