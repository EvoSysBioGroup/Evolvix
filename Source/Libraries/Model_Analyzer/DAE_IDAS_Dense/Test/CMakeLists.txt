cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")

project(DAE_IDAS_Dense)

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")
include_directories("${ROOT_DIR}/Source/")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "${ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Library")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Query/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Query/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(DAE_IDAS_Dense_Test "./DAE_IDAS_Dense_Test.cpp")

target_link_libraries(DAE_IDAS_Dense_Test DAE_IDAS_Dense_Library)
target_link_libraries(DAE_IDAS_Dense_Test TSM_Library)
target_link_libraries(DAE_IDAS_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/Evolvix_build/lib/libmuparser.a")
target_link_libraries(DAE_IDAS_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_idas.a")
target_link_libraries(DAE_IDAS_Dense_Test "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_nvecserial.a")