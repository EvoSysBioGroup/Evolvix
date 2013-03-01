cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")

project(SSA_SDM)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/ModelAnalyzers/SSA_SDM/Source" "${ROOT_DIR}/Build/Libraries/Tools/ModelAnalyzers/SSA_SDM/bin/SDM_Library")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(SDM_Test "./SDM_Test.cpp")

target_link_libraries(SDM_Test Sorting_Direct_Method_Library)
target_link_libraries(SDM_Test TSM_Library)

find_library(muParser_Library NAMES libmuparser.a libmuparserd.a PATHS "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/Evolvix_Build/libs/")

target_link_libraries(SDM_Test muParser_Library)