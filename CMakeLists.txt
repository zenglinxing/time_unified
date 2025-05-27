cmake_minimum_required(VERSION 3.10)

project(time_unified
        VERSION 0.0.0)

enable_language(C)

#option(ENABLE_TIME_STANDARD "Use C standard time library, with less precision")
set(TIME_LIB_STANDARD "C Standard" CACHE STRING "Time library source, may be C standard or system-depedent.")
set_property(CACHE TIME_LIB_STANDARD PROPERTY STRINGS
             "C Standard"
             "Windows"
             "Windows Kernel"
             "Linux")

if (TIME_LIB_STANDARD STREQUAL "C Standard")
    set(TIME_UNIFIED_SRC_LIST src/time_standard.c)
    set(TIME_UNIFIED_COPIED_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/time_standard.h)
    #install(FILES include/time_standard.h DESTINATION include/ RENAME time_unified.h)
elseif(TIME_LIB_STANDARD STREQUAL "Windows")
    set(TIME_UNIFIED_SRC_LIST src/time_windows.c)
    set(TIME_UNIFIED_COPIED_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/time_windows.h)
    #install(FILES include/time_windows.h DESTINATION include/ RENAME time_unified.h)
elseif(TIME_LIB_STANDARD STREQUAL "Windows Kernel")
    set(TIME_UNIFIED_SRC_LIST src/time_windows_kernel.c)
    set(TIME_UNIFIED_COPIED_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/time_windows_kernel.h)
    #install(FILES include/time_windows_kernel.h DESTINATION include/ RENAME time_unified.h)
elseif(TIME_LIB_STANDARD STREQUAL "Linux")
    set(TIME_UNIFIED_SRC_LIST src/time_linux.c)
    set(TIME_UNIFIED_COPIED_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/time_linux.h)
    #install(FILES include/time_linux.h DESTINATION include/ RENAME time_unified.h)
else()
    message(FATAL_ERROR "No matched TIME_LIB_STANDARD: " TIME_LIB_STANDARD)
endif()
configure_file(${TIME_UNIFIED_COPIED_HEADER} ${CMAKE_CURRENT_SOURCE_DIR}/include/time_unified.h)

add_library(time_unified STATIC ${TIME_UNIFIED_SRC_LIST})
target_include_directories(time_unified PUBLIC
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>)
#target_compile_definitions(time_unified PUBLIC -O3)

add_subdirectory(test)
enable_testing()
include(test/test.cmake)

install(TARGETS time_unified
        EXPORT ${PROJECT_NAME}Targets
        LIBRARY DESTINATION lib)
install(FILES ${TIME_UNIFIED_COPIED_HEADER}
        DESTINATION include/
        RENAME time_unified.h)
install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        DESTINATION lib/cmake/time_unified)

# Generate Config.cmake
set(INCLUDE_DIRS include)
set(LIBRARIES time_unified)
set(LIB_DIR lib)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    VERSION 0.0.0
    COMPATIBILITY SameMajorVersion)
configure_package_config_file(
    ${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION lib/cmake/time_unified
    PATH_VARS INCLUDE_DIRS LIBRARIES LIB_DIR
    INSTALL_PREFIX ${CMAKE_INSTALL_PREFIX}
)

install(
    FILES ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake ${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake
    DESTINATION lib/cmake/time_unified
)