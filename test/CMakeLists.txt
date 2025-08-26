add_executable(test-time-unified-1 test1.c)
target_include_directories(test-time-unified-1 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-1 PUBLIC time_unified)

add_executable(test-time-unified-2 test2.c)
target_include_directories(test-time-unified-2 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-2 PUBLIC time_unified)

add_executable(test-time-unified-3 test3.c)
target_include_directories(test-time-unified-3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-3 PUBLIC time_unified)

add_executable(test-time-unified-4 test4.c)
target_include_directories(test-time-unified-4 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-4 PUBLIC time_unified)

add_executable(test-time-unified-5 test5.c)
target_include_directories(test-time-unified-5 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-5 PUBLIC time_unified)

if (ENABLE_FORTRAN)
    add_executable(test-time-unified-6 test6.f90)
    #set(CMAKE_Fortran_MODULE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/..)
    #set_target_properties(test-time-unified-6 PROPERTIES CMAKE_Fortran_MODULE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    target_include_directories(test-time-unified-6 PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/..)
    target_link_libraries(test-time-unified-6 PRIVATE time_unified)
endif ()