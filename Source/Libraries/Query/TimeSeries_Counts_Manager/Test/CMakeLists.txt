
cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Test")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(TimeSeries_Counts_Manager)

#Include project header dirs
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")


find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")


add_subdirectory("../Source/" "${CMAKE_CURRENT_BINARY_DIR}/bin/TSM_Library")
#add_subdirectory("${ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source" "${ROOT_DIR}/Build/Libraries/Internal_Rep/Interface/bin/Interface_Library")

add_executable(TSM_Test "./TSM_test.cpp")

target_link_libraries(TSM_Test TSM_Library)
#target_link_libraries(TSM_Test Interface_Library)