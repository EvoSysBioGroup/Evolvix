cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Internal_Rep_Tests)

add_executable(Internal_Rep_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Internal_Rep_Tests.cpp")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Interface_Input/Source" "${CMAKE_CURRENT_BINARY_DIR}/Interface_Input/bin")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Interface_Output/Source" "${CMAKE_CURRENT_BINARY_DIR}/Interface_Output/bin")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Interface_Transformer/Source" "${CMAKE_CURRENT_BINARY_DIR}/Interface_Transformer/bin")
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Protobuf" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf") 

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

target_link_libraries(Internal_Rep_Tests
    Interface_Input_Lib
    Interface_Output_Lib
    Interface_Transformer_Lib
    Evolvix_Protobuf_Lib
    ${BOOST_UNIT_TEST_LIB})