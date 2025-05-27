/* coding: utf-8 */
#include"time_standard.h"
#include<string.h>
#include<stdlib.h>

bool Get_Time(Time_Param *tp)
{
    time(&tp->time);
    tp->clock = clock();
    return true;
}

double Time_Difference_Second(Time_Param t1, Time_Param t2)
{
    double diff = (double)(t1.clock - t2.clock) / CLOCKS_PER_SEC;
    return diff;
}

char *Time_String(Time_Param tp)
{
    char *s = ctime(&tp.time), *str_res;
    size_t len_str = strlen(s);
    str_res = (char*)malloc(len_str);
    memcpy(str_res, s, len_str-1);
    str_res[len_str-1] = '\0';
    return str_res;
}
