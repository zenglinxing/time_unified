/* coding: utf-8 */
#include"time_unified.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<time.h>
#include<windows.h>

static char *Month[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
static char *Week[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
static int64_t bias_1600_1970 = (369*365 + 369/4-3)*24LL*3600;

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

Time_Detail Get_Time_Detail(Time_Param tp)
{
    Time_Detail td;
    struct tm local_tm;
    errno_t err_local;
    __time64_t tp_sec = tp.second - bias_1600_1970;
    err_local = _localtime64_s(&local_tm, &tp_sec);
    td.year = local_tm.tm_year + 1900;
    td.month = local_tm.tm_mon;
    td.day = local_tm.tm_mday;
    td.weekday = local_tm.tm_wday;
    td.hour = local_tm.tm_hour;
    td.minute = local_tm.tm_min;
    td.second = local_tm.tm_sec;
    td.year_day = local_tm.tm_yday;
    td.is_dst = local_tm.tm_isdst;
    td.millisecond = (tp.nanosecond/1000000);
    td.microsecond = (tp.nanosecond/1000)%1000;
    td.nanosecond = tp.nanosecond%1000;
    td.counter = tp.counter;
    return td;
}

Time_Detail Get_Time_Detail_UTC(Time_Param tp)
{
    Time_Detail td;
    struct tm utc_tm;
    errno_t err_utc;
    __time64_t tp_sec = tp.second - bias_1600_1970;
    err_utc = _gmtime64_s(&utc_tm, &tp_sec);
    td.year = utc_tm.tm_year + 1900;
    td.month = utc_tm.tm_mon;
    td.day = utc_tm.tm_mday;
    td.weekday = utc_tm.tm_wday;
    td.hour = utc_tm.tm_hour;
    td.minute = utc_tm.tm_min;
    td.second = utc_tm.tm_sec;
    td.year_day = utc_tm.tm_yday;
    td.is_dst = utc_tm.tm_isdst;
    td.millisecond = (tp.nanosecond/1000000);
    td.microsecond = (tp.nanosecond/1000)%1000;
    td.nanosecond = tp.nanosecond%1000;
    td.counter = tp.counter;
    return td;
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
    Time_Detail td = Get_Time_Detail(tp);
    char *str_general=(char*)malloc(time_unified_buffer_size);
    size_t len_general;
    int flag_string_res;
    flag_string_res = sprintf_s(str_general, time_unified_buffer_size, time_unified_time_string_format,
                                Week[td.weekday], Month[td.month], td.day, td.hour, td.minute, td.second, td.year,
                                td.millisecond, td.microsecond, td.nanosecond);
    /*if (flag_string_res == -1){
        code ...
    }*/
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}

char *Time_String_UTC(Time_Param tp)
{
    Time_Detail td = Get_Time_Detail_UTC(tp);
    char *str_general=(char*)malloc(time_unified_buffer_size);
    size_t len_general;
    int flag_string_res;
    flag_string_res = sprintf_s(str_general, time_unified_buffer_size, time_unified_time_string_format,
                                Week[td.weekday], Month[td.month], td.day, td.hour, td.minute, td.second, td.year,
                                td.millisecond, td.microsecond, td.nanosecond);
    /*if (flag_string_res == -1){
        code ...
    }*/
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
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

void Time_Sleep(double sleep_second)
{
    if (sleep_second <= 0) return;
    DWORD sleep_ms = sleep_second * 1000;
    Sleep(sleep_ms);
}

Time_Param Make_Time(Time_Detail td)
{
    struct tm local_tm;
    Time_Param tp;
    local_tm.tm_year = td.year - 1900;
    local_tm.tm_mon = td.month;
    local_tm.tm_mday = td.day;
    local_tm.tm_wday = td.weekday;
    local_tm.tm_hour = td.hour;
    local_tm.tm_min = td.minute;
    local_tm.tm_sec = td.second;
    local_tm.tm_yday = td.year_day;
    local_tm.tm_isdst = td.is_dst;
    tp.second = _mktime64(&local_tm);
    tp.nanosecond = td.millisecond*1000000 + td.microsecond*1000 + td.nanosecond;
    tp.counter = td.counter;
    return tp;
}
