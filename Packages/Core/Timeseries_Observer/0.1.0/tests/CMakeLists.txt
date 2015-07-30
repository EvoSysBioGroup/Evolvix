
file(GLOB test_files    *.cpp)

add_executable(TSO_Tests ${test_files})

target_link_libraries(TSO_Tests TIMESERIES_OBSERVER_0_1_0 gtest)

target_include_directories(TSO_Tests PRIVATE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
add_test(TSO_Tests
    TSO_Tests
)
