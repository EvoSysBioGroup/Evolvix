cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Worker_Tests)

add_executable(Worker_Tests "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Worker_Test.cpp")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Worker/Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
target_link_libraries(Worker_Tests Worker_Library)

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")
target_link_libraries(Worker_Tests ${BOOST_UNIT_TEST_LIBRARY})