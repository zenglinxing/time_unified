/* coding: utf-8 */
#include"time_unified.h"
#include<mach/mach_time.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<time.h>

static char *Month[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
static char *Week[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

bool Get_Time(Time_Param *tp)
{
    /*const uint64_t kSecondsFrom1970To2001 = 978307200ULL;*/
    uint64_t sec_scale = 1e9, time;
    struct timespec ts;
    int clock_func_res = clock_gettime(CLOCK_REALTIME, &ts);
    tp->second = ts.tv_sec;
    tp->nanosecond = ts.tv_nsec;
    time = mach_absolute_time();
    tp->counter = time;
    return clock_func_res == 0;
}

Time_Detail Get_Time_Detail(Time_Param tp)
{
    Time_Detail td;
    struct tm local_tm;
    localtime_r((time_t*)&tp.second, &local_tm);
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
    gmtime_r((time_t*)&tp.second, &utc_tm);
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
    snprintf(str_general, time_unified_buffer_size, time_unified_time_string_format,
             Week[td.weekday], Month[td.month-1], td.day, td.hour, td.minute, td.second, td.year,
             td.millisecond, td.microsecond, td.nanosecond);
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}

char *Time_String_UTC(Time_Param tp)
{
    Time_Detail td = Get_Time_Detail_UTC(tp);
    char *str_general=(char*)malloc(time_unified_buffer_size);
    size_t len_general;
    snprintf(str_general, time_unified_buffer_size, time_unified_time_string_format,
             Week[td.weekday], Month[td.month-1], td.day, td.hour, td.minute, td.second, td.year,
             td.millisecond, td.microsecond, td.nanosecond);
    len_general = strlen(str_general);
    str_general = realloc(str_general, len_general+1);
    return str_general;
}

double Time_From_Boot(Time_Param tp)
{
    mach_timebase_info_data_t tb;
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

void Time_Sleep(double sleep_second)
{
    if (sleep_second <= 0) return;
    struct timespec ts;
    int ret;
    ts.tv_sec = sleep_second;
    ts.tv_nsec = (sleep_second - ts.tv_sec) * 1e9;
    ret = nanosleep(&ts, NULL);
}

Time_Param Make_Time(Time_Detail td)
{
    struct tm local_tm;
    Time_Param tp;
    memset(&local_tm, 0, sizeof(struct tm));
    local_tm.tm_year = td.year - 1900;
    local_tm.tm_mon = td.month;
    local_tm.tm_mday = td.day;
    local_tm.tm_wday = td.weekday;
    local_tm.tm_hour = td.hour;
    local_tm.tm_min = td.minute;
    local_tm.tm_sec = td.second;
    local_tm.tm_yday = td.year_day;
    local_tm.tm_isdst = td.is_dst;
    tp.second = mktime(&local_tm);
    tp.nanosecond = td.millisecond*1000000 + td.microsecond*1000 + td.nanosecond;
    tp.counter = td.counter;
    return tp;
}
