cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..") 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")

project(TimeSeries_Counts_Manager)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("../Source/" "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Library")
#add_subdirectory("${ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source" "${ROOT_DIR}/Build/Libraries/Internal_Rep/Interface/bin/Interface_Library")

add_executable(TSM_Test "./TSM_test.cpp")

target_link_libraries(TSM_Test TSM_Library)
#target_link_libraries(TSM_Test Interface_Library)