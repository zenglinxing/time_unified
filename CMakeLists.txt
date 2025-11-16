cmake_minimum_required(VERSION 3.10)

project(time_unified
        LANGUAGES C
        VERSION 0.6.2)

#option(ENABLE_TIME_STANDARD "Use C standard time library, with less precision")
set(TIME_UNIFIED_STANDARD "C Standard" CACHE STRING "Choose your OS for optimized performance.")
set_property(CACHE TIME_UNIFIED_STANDARD PROPERTY STRINGS
             "C Standard"
             "Windows"
             "Windows Kernel"
             "Linux"
             "MacOS")

set(CMAKE_Fortran_MODULE_DIRECTORY "${CMAKE_BINARY_DIR}/fortran-modules")
file(MAKE_DIRECTORY ${CMAKE_Fortran_MODULE_DIRECTORY})
include_directories(${CMAKE_Fortran_MODULE_DIRECTORY})

if (TIME_UNIFIED_STANDARD STREQUAL "C Standard")
    set(TIME_UNIFIED_SRC_LIST lib/time_standard.c)
elseif(TIME_UNIFIED_STANDARD STREQUAL "Windows")
    set(TIME_UNIFIED_SRC_LIST lib/time_windows.c)
elseif(TIME_UNIFIED_STANDARD STREQUAL "Windows Kernel")
    set(TIME_UNIFIED_SRC_LIST lib/time_windows_kernel.c)
elseif(TIME_UNIFIED_STANDARD STREQUAL "Linux")
    set(TIME_UNIFIED_SRC_LIST lib/time_linux.c)
elseif(TIME_UNIFIED_STANDARD STREQUAL "MacOS")
    set(TIME_UNIFIED_SRC_LIST lib/time_mac.c)
else()
    message(FATAL_ERROR "No matched TIME_UNIFIED_STANDARD: " TIME_UNIFIED_STANDARD)
endif()

option(ENABLE_FORTRAN "enable fortran interface" OFF)
if (ENABLE_FORTRAN)
    enable_language(Fortran)
    set(TIME_UNIFIED_FORTRAN_SRC lib/time_unified.f90)
endif ()

add_library(time_unified STATIC ${TIME_UNIFIED_SRC_LIST} ${TIME_UNIFIED_FORTRAN_SRC})
target_include_directories(time_unified PUBLIC
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>)
#target_compile_definitions(time_unified PUBLIC -O3)

add_subdirectory(test)
enable_testing()
include(test/test.cmake)

install(TARGETS time_unified
        EXPORT ${PROJECT_NAME}Targets
        LIBRARY DESTINATION lib)
install(FILES include/time_unified.h
        DESTINATION include/)
install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        DESTINATION lib/cmake/time_unified)
if (ENABLE_FORTRAN)
    install(FILES ${CMAKE_BINARY_DIR}/fortran-modules/time_unified.mod
            DESTINATION include/)
endif ()

# Generate Config.cmake
set(INCLUDE_DIRS include)
set(LIBRARIES time_unified)
set(LIB_DIR lib)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    VERSION ${CMAKE_PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
configure_package_config_file(
    ${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake.in
    ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION lib/cmake/time_unified
    PATH_VARS INCLUDE_DIRS LIBRARIES LIB_DIR
    INSTALL_PREFIX ${CMAKE_INSTALL_PREFIX}
)

install(
    FILES ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    DESTINATION lib/cmake/time_unified
)