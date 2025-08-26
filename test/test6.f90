program main
    use time_unified

    type(Time_Param) :: tp, tp1, tp2
    type(Time_Detail) :: td, td_utc
    logical(c_bool) :: flag_get_time
    character(len=:), allocatable :: str, str1, str2
    real(c_double) :: time_sleep_=0.5, time_diff, time_boot

    flag_get_time = Get_Time(tp)
    if (.not. flag_get_time) then
        write(*, *) 'unable to get time'
        stop
    end if

    td = Get_Time_Detail(tp)
    td_utc = Get_Time_Detail_UTC(tp)
    str = Time_String(tp)
    write(*, *) 'time now: ', str

    call Time_Sleep(time_sleep_)
    flag_get_time = Get_Time(tp1)
    call Time_Sleep(time_sleep_)
    flag_get_time = Get_Time(tp2)

    str1 = Time_String(tp1)
    str2 = Time_String(tp2)

    write(*, *) 'time 1 string: ', str1
    write(*, *) 'time 2 string: ', str2

    time_diff = Time_Difference(tp2, tp1)
    write(*, *) "time difference:", time_diff, 'sec'

    time_boot = Time_From_Boot(tp2)
    write(*, *) 'time from boot:', time_boot, 'sec'

    deallocate(str, str1, str2)
    stop
end program