
project(TimeSeries_Counts_Manager)

add_executable(TSM_Test "./TSM_test.cpp")

target_link_libraries(TSM_Test TSM_Lib)

ADD_TEST(TSM_Test               TSM_Test)
