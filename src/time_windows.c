/* coding: utf-8 */
#include"time_windows.h"
#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include<string.h>

static char *Month[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
static char *Week[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

bool Get_Time(Time_Param *tp)
{
    bool FT_bool = GetSystemTimeAsFileTime(&tp->filetime);
    return FT_bool;
}

double Time_Difference_Second(Time_Param tp1, Time_Param tp2)
{
    uint64_t t1, t2;
    double time_diff;
    t1 = ((uint64_t)tp1.filetime.dwHighDateTime << 32) | tp1.filetime.dwLowDateTime;
    t2 = ((uint64_t)tp2.filetime.dwHighDateTime << 32) | tp2.filetime.dwLowDateTime;
    time_diff = (t1 >= t2) ? (t1 - t2) / 1.e7 : (t2 - t1) / -1.e7;
    return time_diff;
}

char *Time_String(Time_Param tp)
{
    SYSTEMTIME utct, loct; /* utc time, local time */
    uint32_t tp_low=tp.filetime.dwLowDateTime, micro_sec, nano_sec;
    char *str_general=(char*)malloc(100);
    FileTimeToSystemTime(&tp.filetime, &utct);
    SystemTimeToTzSpecificLocalTime(NULL, &utct, &loct);
    micro_sec = (tp_low/10)%1000;
    nano_sec = (tp_low%10)*100;
    sprintf(str_general, "%s %s %2d %2d:%2d:%2d %d - %3d ms | %3d us | %3d ns",
            Week[loct.wDayOfWeek-1], Month[loct.wMonth-1], loct.wDay, loct.wHour, loct.wMinute, loct.wSecond, loct.wYear, loct.wMilliseconds,
            micro_sec, nano_sec);
    size_t len = strlen(str_general);
    str_general = realloc(str_general, len+1);
    return str_general;
}
