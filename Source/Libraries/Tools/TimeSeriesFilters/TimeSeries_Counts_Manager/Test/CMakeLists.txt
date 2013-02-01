cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..") 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")

project(TimeSeries_Counts_Manager)

#Include all the headers
include_directories("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${Root_Dir}/Source/")

add_subdirectory("../Source/" "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Library")

add_executable(TSM_Test "./TSM_test.cpp")

target_link_libraries(TSM_Test TSM_Library)