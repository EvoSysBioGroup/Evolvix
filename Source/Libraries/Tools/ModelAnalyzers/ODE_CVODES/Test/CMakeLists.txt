cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODES_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODES_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/ODE_CVODES_Test")

project(ODE_CVODES)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/sundials/cvodes-2.7.0/Evolvix_build/include/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/ModelAnalyzers/ODE_CVODES/Source" "${ROOT_DIR}/Build/Libraries/Tools/ModelAnalyzers/ODE_CVODES/bin/ODE_CVODES_Library")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(ODE_CVODES_Test "./ODE_CVODES_Test.cpp")

target_link_libraries(ODE_CVODES_Test ODE_CVODES_Library)
target_link_libraries(ODE_CVODES_Test TSM_Library)
target_link_libraries(ODE_CVODES_Test "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/Evolvix_Build/lib/libmuparser.a")
target_link_libraries(ODE_CVODES_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/cvodes-2.7.0/Evolvix_build/lib/libsundials_cvodes.a")
target_link_libraries(ODE_CVODES_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/cvodes-2.7.0/Evolvix_build/lib/libsundials_nvecserial.a")