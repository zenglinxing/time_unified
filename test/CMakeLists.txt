add_executable(test-time-unified-1 test1.c)
target_include_directories(test-time-unified-1 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(test-time-unified-1 PUBLIC time_unified)