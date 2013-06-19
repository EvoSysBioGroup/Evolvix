cmake_minimum_required(VERSION 2.8.11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/DAE_IDAS_Dense_Test")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(DAE_IDAS_Dense)

find_package(muParser REQUIRED)
#find_package(boost REQUIRED)

#Include all the headers
include_directories("${MUPARSER_INCLUDE_DIR}")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Library")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Counts_Manager/Source" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Counts_Manager/bin/TSM_Library")

add_executable(DAE_IDAS_Dense_Test "${CMAKE_CURRENT_SOURCE_DIR}/DAE_IDAS_Dense_Test.cpp")

target_link_libraries(DAE_IDAS_Dense_Test DAE_IDAS_Dense_Library)
target_link_libraries(DAE_IDAS_Dense_Test TSM_Library)
target_link_libraries(DAE_IDAS_Dense_Test ${MUPARSER_LIBRARY})
target_link_libraries(DAE_IDAS_Dense_Test $ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_idas.a")
target_link_libraries(DAE_IDAS_Dense_Test $ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_nvecserial.a")