cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Interface_For_Input_Tests)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Source" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_executable(Interface_For_Input_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Interface_For_Input_Tests.cpp")

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

target_link_libraries(Interface_For_Input_Tests ${Interface_For_Input_Library})
target_link_libraries(Interface_For_Input_Tests ${BOOST_UNIT_TEST_LIBRARY})
    
