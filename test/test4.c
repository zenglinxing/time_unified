/* coding: utf-8 */
#include"time_unified.h"
#include<stdio.h>

int main(int argc, char *argv[])
{
    Time_Param t_before, t_after;
    double time_sleep=1.5, time_diff;
    Get_Time(&t_before);
    Time_Sleep(time_sleep);
    Get_Time(&t_after);
    time_diff = Time_Difference(t_after, t_before);
    printf("planned sleep:\t%f sec\n", time_sleep);
    printf("real sleep:\t%f sec\n", time_diff);
    return 0;
}
