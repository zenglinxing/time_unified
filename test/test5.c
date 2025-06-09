/* coding: utf-8 */
#include<stdio.h>
#include<stdbool.h>
#include"time_unified.h"

int main(int argc, char *argv[])
{
    Time_Param tp, tp_td;
    bool flag_tp_get;
    Time_Detail td;
    flag_tp_get = Get_Time(&tp);
    printf("Time Get:\t%d\n", flag_tp_get);
    td = Get_Time_Detail(tp);
    tp_td = Make_Time(td);
    printf("tp get:\t%lld\t%d\t%llu\n", tp.second, tp.nanosecond, tp.counter);
    printf("tp Mk:\t%lld\t%d\t%llu\n", tp_td.second, tp_td.nanosecond, tp_td.counter);
    return 0;
}
