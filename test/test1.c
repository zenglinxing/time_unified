/* coding:utf-8 */
#include<stdio.h>
#include<stdbool.h>
#include<stdint.h>
#include"time_unified.h"

int main(int argc, char *argv[])
{
    Time_Param tp1, tp2;
    bool flag_tp1, flag_tp2;
    flag_tp1 = Get_Time(&tp1);
    /* idling */
    uint64_t i;
    double ex=1.;
    for (i=0; i<1e9; i++){
        ex += 2.;
        ex -= 2.;
    }
    flag_tp2 = Get_Time(&tp2);

    double time_diff = Time_Difference_Second(tp2, tp1);
    printf("time difference:\t%f sec\n", time_diff);
    return 0;
}
