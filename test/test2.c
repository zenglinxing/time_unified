/* coding: utf-8 */
#include<stdio.h>
#include<stdlib.h>
#include"time_unified.h"

int main(int argc, char *argv[])
{
    Time_Param tp;
    char *str_time;
    Get_Time(&tp);
    str_time = Time_String(tp);
    printf("%s\n", str_time);
    free(str_time);
    return 0;
}
