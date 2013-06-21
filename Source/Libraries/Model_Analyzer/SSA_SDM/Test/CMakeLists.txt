cmake_minimum_required(VERSION 2.8.11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SSA_SDM_Tests")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SSA_SDM_Tests")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/SSA_SDM_Tests")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(SSA_SDM_Tests)

find_package(muParser REQUIRED)
find_package(Boost COMPONENTS Unit_Test REQUIRED)

#Include all the headers
include_directories("${BOOST_INCLUDE_DIR}")
include_directories("${MUPARSER_INCLUDE_DIR}")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

file(GLOB SSA_SDM_Test_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(SSA_SDM_Simulator_Test ${SSA_SDM_Test_CPP_Files})

target_link_libraries(SSA_SDM_Simulator_Test SSA_SDM_Library)
target_link_libraries(SSA_SDM_Simulator_Test ${MUPARSER_LIBRARY})
target_link_libraries(SSA_SDM_Simulator_Test ${BOOST_UNIT_TEST_LIBRARY})