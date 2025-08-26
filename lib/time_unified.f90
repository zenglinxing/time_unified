module time_unified
    use, intrinsic :: iso_c_binding

    type, bind(c) :: Time_Param
        integer(c_int32_t) :: nanosecond
        integer(c_int64_t) :: second, counter
    end type

    type, bind(c) :: Time_Detail
        integer(c_int8_t) :: month, day, weekday, hour, minute, second
        integer(c_int16_t) :: millisecond, microsecond, nanosecond, year_day
        integer(c_int) :: is_dst
        integer(c_int64_t) :: year, counter
    end type

    interface
        subroutine c_free(ptr) bind(c, name="free")
            use, intrinsic :: iso_c_binding
            type(c_ptr), value :: ptr
        end subroutine

        function Get_Time(tp) bind(c, name="Get_Time")
            use, intrinsic :: iso_c_binding
            import :: Time_Param
            logical(c_bool) :: Get_Time
            type(Time_Param), intent(inout) :: tp
        end function

        function Get_Time_Detail(tp) bind(c, name="Get_Time_Detail")
            use, intrinsic :: iso_c_binding
            import :: Time_Param, Time_Detail
            type(Time_Param), value :: tp
            type(Time_Detail) :: Get_Time_Detail
        end function

        function Get_Time_Detail_UTC(tp) bind(c, name="Get_Time_Detail_UTC")
            use, intrinsic :: iso_c_binding
            import :: Time_Param, Time_Detail
            type(Time_Param), value :: tp
            type(Time_Detail) :: Get_Time_Detail_UTC
        end function

        function Time_Difference(tp_later, tp_earlier) bind(c, name="Time_Difference")
            use, intrinsic :: iso_c_binding
            import :: Time_Param
            type(Time_Param), value :: tp_later, tp_earlier
            real(kind=c_double) :: Time_Difference
        end function

        function Time_String_C(tp) result(str) bind(C, name="Time_String")
            use, intrinsic :: iso_c_binding
            import :: Time_Param
            type(Time_Param), value :: tp
            type(c_ptr) :: str
        end function Time_String_C

        function Time_String_UTC_C(tp) result(str) bind(C, name="Time_String_UTC")
            use, intrinsic :: iso_c_binding
            import :: Time_Param
            type(Time_Param), value :: tp
            type(c_ptr) :: str
        end function Time_String_UTC_C

        function Time_From_Boot(tp) bind(c, name="Time_From_Boot")
            use, intrinsic :: iso_c_binding
            import :: Time_Param
            type(Time_Param), value :: tp
            real(c_double) :: Time_From_Boot
        end function

        subroutine Time_Sleep(sleep_second) bind(c, name="Time_Sleep")
            use, intrinsic :: iso_c_binding
            real(c_double), value :: sleep_second
        end subroutine

        function Make_Time(td) bind(c, name="Make_Time")
            use, intrinsic :: iso_c_binding
            import :: Time_Detail, Time_Param
            type(Time_Detail), value :: td
            type(Time_Param) :: Make_Time
        end function
    end interface

contains
    function Time_String(tp) result(str)
        type(Time_Param), value :: tp
        character(len=:), allocatable :: str
        type(c_ptr) :: c_str
        character(kind=c_char), pointer :: c_str_ptr(:)
        integer :: i, str_len

        c_str = Time_String_C(tp)
        if (.not. c_associated(c_str)) then
            str = ""
            return
        end if

        call c_f_pointer(c_str, c_str_ptr, [1])

        str_len = 0
        do while (c_str_ptr(str_len + 1) /= c_null_char)
            str_len = str_len + 1
            call c_f_pointer(c_str, c_str_ptr, [str_len + 1])
        end do

        allocate(character(len=str_len) :: str)
        do i = 1, str_len
            str(i:i) = c_str_ptr(i)
        end do

        call c_free(c_str)
    end function Time_String

    function Time_String_UTC(tp) result(str)
        type(Time_Param), value :: tp
        character(len=:), allocatable :: str
        type(c_ptr) :: c_str
        character(kind=c_char), pointer :: c_str_ptr(:)
        integer :: i, str_len

        c_str = Time_String_UTC_C(tp)
        if (.not. c_associated(c_str)) then
            str = ""
            return
        end if

        call c_f_pointer(c_str, c_str_ptr, [1])

        str_len = 0
        do while (c_str_ptr(str_len + 1) /= c_null_char)
            str_len = str_len + 1
            call c_f_pointer(c_str, c_str_ptr, [str_len + 1])
        end do

        allocate(character(len=str_len) :: str)
        do i = 1, str_len
            str(i:i) = c_str_ptr(i)
        end do

        call c_free(c_str)
    end function Time_String_UTC
end module