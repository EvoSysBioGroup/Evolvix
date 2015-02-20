cmake_minimum_required(VERSION 2.8)

file(GLOB source *.cpp)
file(GLOB headers *.hpp)
include_directories(${EVOLVIX_SOURCE_GTEST_DIR}/include
	${EVOLVIX_SOURCE_GTEST_DIR})
add_library(construct_lib ${headers} ${source})
add_executable(construct_tests main.cpp)
target_link_libraries(construct_tests construct_lib gtest gtest_main)
add_test(construct_tests construct_tests)
