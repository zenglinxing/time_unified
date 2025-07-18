/* coding: utf-8 */
#ifndef _TIME_UNIFIED_H
#define _TIME_UNIFIED_H

#include<stdbool.h>
#include<stdint.h>
#include<stddef.h>

static size_t time_unified_buffer_size = 100;
/* year/month/monthday weekday hour:min:sec - ms | us | ns */
static char *time_unified_time_string_format = "%d/%02d/%02d %s %2d %02d:%02d:%02d - %3d ms | %3d us | %3d ns";

typedef struct{
    int32_t nanosecond;
    int64_t second;
    uint64_t counter; /* since system boot */
} Time_Param;

typedef struct{
    int8_t month, day, weekday, hour, minute, second;
    int16_t millisecond, microsecond, nanosecond, year_day;
    int is_dst;
    int64_t year;
    uint64_t counter;
} Time_Detail;

bool Get_Time(Time_Param *tp);

Time_Detail Get_Time_Detail(Time_Param tp);

Time_Detail Get_Time_Detail_UTC(Time_Param tp);

double Time_Difference(Time_Param tp_later, Time_Param tp_earlier);

char *Time_String(Time_Param tp);

char *Time_String_UTC(Time_Param tp);

double Time_From_Boot(Time_Param tp);

void Time_Sleep(double sleep_second);

Time_Param Make_Time(Time_Detail td);

#endif /* _TIME_UNIFIED_H */
