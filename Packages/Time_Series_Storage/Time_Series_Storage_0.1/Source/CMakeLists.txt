file(GLOB source_files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB test_files "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

add_library(ts_storage_lib ${source_files})
target_link_libraries(ts_storage_lib ${hiredis_lib})

add_executable(ts_storage_tests ${test_files})
add_test(ts_storage_tests ts_storage_tests)
target_link_libraries(ts_storage_tests ts_storage_lib gmock gmock_main gtest)