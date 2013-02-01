cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/CVODE_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/CVODE_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/CVODE_Test")

project(ODE_CVODE)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/ModelAnalyzers/ODE_CVODE/Source" "${ROOT_DIR}/Build/Libraries/Tools/ModelAnalyzers/ODE_CVODE/bin/CVODE_Library")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(CVODE_Test "./CVODE_Test.cpp")

target_link_libraries(CVODE_Test CVODE_Library)
target_link_libraries(CVODE_Test TSM_Library)
target_link_libraries(CVODE_Test "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/lib/libmuparser.a")