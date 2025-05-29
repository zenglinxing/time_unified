/* coding: utf-8 */
#include"time_unified.h"
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char *argv[])
{
    Time_Param tp;
    bool flag_get_time;
    double time_boot;
    flag_get_time = Get_Time(&tp);
    if (!flag_get_time){
        printf("could not get time!\n");
        exit(1);
    }
    time_boot = Time_From_Boot(tp);
    printf("tp counter:\t%llu\n", tp.counter);
    printf("time from boot:\t%f sec\n", time_boot);
    return 0;
}
