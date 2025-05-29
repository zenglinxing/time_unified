/* coding: utf-8 */
#include"time_unified.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>

static char *Month[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
static char *Week[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

bool Get_Time(Time_Param *tp)
{
    uint64_t sec_scale = 1e7, filetime_int;
    FILETIME filetime;
    LARGE_INTEGER counter;
    bool flag_counter_res;
    GetSystemTimeAsFileTime(&filetime);
    filetime_int = ((uint64_t)filetime.dwHighDateTime << 32) | filetime.dwLowDateTime;
    tp->second = filetime_int / sec_scale;
    tp->nanosecond = (filetime_int % sec_scale) * 100;
    flag_counter_res = QueryPerformanceCounter(&counter);
    tp->counter = counter.QuadPart;
    return flag_counter_res;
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
    uint64_t sec_scale = 1e7, filetime_int = tp.second*sec_scale + tp.nanosecond/100;
    SYSTEMTIME utct, loct; /* utc time, local time */
    FILETIME filetime={.dwHighDateTime=filetime_int>>32, .dwLowDateTime=filetime_int & 0xffffffff};
    uint32_t micro_sec, nano_sec;
    char *str_general=(char*)malloc(100);
    FileTimeToSystemTime(&filetime, &utct);
    SystemTimeToTzSpecificLocalTime(NULL, &utct, &loct);
    micro_sec = (filetime_int/10)%1000;
    nano_sec = (filetime_int%10)*100;
    sprintf(str_general, "%s %s %2d %2d:%2d:%2d %d - %3d ms | %3d us | %3d ns",
            Week[loct.wDayOfWeek-1], Month[loct.wMonth-1], loct.wDay, loct.wHour, loct.wMinute, loct.wSecond, loct.wYear, loct.wMilliseconds,
            micro_sec, nano_sec);
    size_t len = strlen(str_general);
    str_general = realloc(str_general, len+1);
    return str_general;
}

double Time_From_Boot(Time_Param tp)
{
    double t;
    LARGE_INTEGER time_frequecy;
    QueryPerformanceFrequency(&time_frequecy);
    t = (double)tp.counter / time_frequecy.QuadPart;
    return t;
}
