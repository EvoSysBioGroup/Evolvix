
cmake_minimum_required(VERSION 2.8.10)
cmake_policy(SET CMP0015 NEW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Worker_Tests)

set(Mock_Internal_Rep_Header "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp")
set(Mock_Internal_Rep_CPP_File "$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source/Mock_Internal_Rep.cpp")

add_executable(Worker_Tests "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Worker_Test.cpp"  "${CMAKE_CURRENT_SOURCE_DIR}/DAE_IDAS_Dense_Worker_Test.cpp" ${Mock_Internal_Rep_CPP_File} ${Mock_Internal_Rep_Header})

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Worker/Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
target_link_libraries(Worker_Tests Worker_Library)

#Include project header dirs
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")


#Include all the dependency packages
find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(IDAS REQUIRED)
include_directories("${IDAS_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})

target_link_libraries(Worker_Tests ${BOOST_UNIT_TEST_LIBRARY})
