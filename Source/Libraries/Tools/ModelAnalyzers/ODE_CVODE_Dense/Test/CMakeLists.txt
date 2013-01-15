cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODE_Dense_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODE_Dense_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODE_Dense_Test")

project(ODE_CVODE_Dense)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/cvode/cvode-2.7.0/install/include/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/ModelAnalyzers/ODE_CVODE_Dense/Source" "${ROOT_DIR}/Build/Libraries/Tools/ModelAnalyzers/ODE_CVODE_Dense/bin/ODE_CVODE_Dense_Library")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(ODE_CVODE_Dense_Test "./ODE_CVODE_Dense_Test.cpp")

target_link_libraries(ODE_CVODE_Dense_Test ODE_CVODE_Dense_Library)
target_link_libraries(ODE_CVODE_Dense_Test TSM_Library)
target_link_libraries(ODE_CVODE_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_2/lib/libmuparser.a")
target_link_libraries(ODE_CVODE_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/cvode/cvode-2.7.0/install/lib/libsundials_cvode.a")
target_link_libraries(ODE_CVODE_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/cvode/cvode-2.7.0/install/lib/libsundials_nvecserial.a")