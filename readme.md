Time Unified
===

Introduction
---

`Time Unified` is a `C` library trying to unified the time info processing to be platform independent - at least on `Windows`, `Linux` and `MacOS`.

In this library, you can get the time even more precise than second. This will facilitate your work if you need accurate timing while you don't know how to get the precise time on your platform.

Build & Install
---

In terminal, `cd` to the source dir

```bash
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=<path to install>
cmake --build .
ctest
cmake --install .
```

Dudring `cmake ..`, you can add `"-DTIME_LIB_STANDARD=C Standard"` (default) option. `C Standard` could be replaced by `Windows`, `Windows Kernel`, `Linux` and 'MacOS', relied on your platform. The time precision via `C Standard` will be less than the other options.

If wanna Fortran Interface, add `-DENABLE_FORTRAN=ON` option.

Usage
---

You can view the test file in `test/test1.c`.

# header file & link

```C
#include<time_unified.h>
```

Link the library `time_unified`.

# type definition

```C
Time_Param
```

This is a `C struct` saving the time information. The concrete `Time_Param` structure is dependent on the option `TIME_LIB_STANDARD` you set.

# get the time

```C
bool Get_Time(Time_param *tp);
```

Return `true` if the time is correctly accquired from the system.

# time difference

```C
double Time_Difference(Time_Param tp1, Time_Param tp2);
```

Return the time difference between `tp1` (later) and `tp2` (earlier) in second.