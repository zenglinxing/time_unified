/* coding: utf-8 */
#include"time_unified.h"
#include<mach/mach_time.h>

bool Get_Time(Time_Param *tp)
{
    mach_timebase_info_data_t tb;
    uint64_t sec_scale = 1e9;
    struct timespec ts;
    int clock_func_res = clock_gettime(CLOCK_REALTIME, &ts);
    tp->second = ts.tv_sec;
    tp->nanosecond = ts.tv_nsec;
    time = mach_absolute_time();
    tp->counter = time;
    return clock_func_res == 0;
}

double Time_Difference(Time_Param t1, Time_Param t2)
{
    double sec, nsec;
    sec = t1.second - t2.second;
    nsec = t1.nanosecond - t2.nanosecond;
    return sec + nsec * 1.e-9;
}

char *Time_String(Time_Param tp)
{
    uint64_t ms, us, ns;
    struct tm local_tm;
    size_t len_general;
    char str_pre[100], *str_general=(char*)malloc(100);
    localtime_r((const time_t*)&tp.second, &local_tm);
    ms = (tp.nanosecond/1000000)%1000;
    us = (tp.nanosecond/1000)%1000;
    ns = tp.nanosecond%1000;
    sprintf(str_general, "%s %s %2d %2d:%2d:%2d %d - %3d ms | %3d us | %3d ns",
            Week[local_tm.tm_wday-1], Month[local_tm.tm_mon-1], local_tm.tm_mday, local_tm.tm_hour, local_tm.tm_min, local_tm.tm_sec,
            local_tm.tm_year+1900, ms, us, ns);
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}

double Time_From_Boot(Time_Param tp)
{
    double nanosecond;
    kern_return_t krt;
    krt = mach_timebase_info(&tb);
    /*
    if (krt == KERN_SUCCESS){
        code ...
    }
    */
    nanosecond = (double)tp.counter * tb.numer / tb.denom;
    return nanosecond * 1e-9;
}
