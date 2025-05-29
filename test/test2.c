/* coding: utf-8 */
#include<stdio.h>
#include<stdlib.h>
#include"time_unified.h"

int main(int argc, char *argv[])
{
    Time_Param tp;
    char *str_time;
	bool flag_time_get = Get_Time(&tp);
    printf("time get: %d\n", flag_time_get);
    printf("nsec:\t%llu\n", tp.nanosecond);
    str_time = Time_String(tp);
    printf("%s\n", str_time);
    free(str_time);
    return 0;
}
