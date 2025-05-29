/* coding: utf-8 */
#include<stdio.h>
#include<stdlib.h>
#include"time_unified.h"

int main(int argc, char *argv[])
{
    Time_Param tp;
    char *str_time, *str_time_utc;
	bool flag_time_get = Get_Time(&tp);
    printf("time get: %d\n", flag_time_get);
    printf("sec:\t%llu\n", tp.second);
    printf("nsec:\t%d\n", tp.nanosecond);
    str_time = Time_String(tp);
    printf("Local time:\t%s\n", str_time);
    str_time_utc = Time_String_UTC(tp);
    printf("UTC time:\t%s\n", str_time_utc);
    free(str_time);
    free(str_time_utc);
    return 0;
}
