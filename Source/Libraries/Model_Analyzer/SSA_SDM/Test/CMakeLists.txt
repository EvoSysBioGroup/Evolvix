cmake_minimum_required(VERSION 2.8.11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SDM_Test")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(SSA_SDM_Test)

find_package(muParser REQUIRED)
find_package(Boost COMPONENTS Unit_Test REQUIRED)

#Include all the headers
include_directories("${BOOST_INCLUDE_DIR}")
include_directories("${MUPARSER_INCLUDE_DIR}")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_executable(SDM_Test "${CMAKE_CURRENT_SOURCE_DIR}/SDM_Test.cpp")

target_link_libraries(SDM_Test SDM_Library)
target_link_libraries(SDM_Test MUPARSER_LIBRARY)
target_link_libraries(SDM_Test BOOST_UNIT_TEST_LIBRARY)