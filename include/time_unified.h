/* coding: utf-8 */
#ifndef _TIME_UNIFIED_H
#define _TIME_UNIFIED_H

#include<stdbool.h>
#include<stdint.h>

typedef struct{
    uint32_t nanosecond;
    int64_t second;
    uint64_t counter; /* since system boot */
} Time_Param;

bool Get_Time(Time_Param *tp);

double Time_Difference(Time_Param later, Time_Param earlier);

char *Time_String(Time_Param tp);

double Time_From_Boot(Time_Param tp);

#endif /* _TIME_UNIFIED_H */
