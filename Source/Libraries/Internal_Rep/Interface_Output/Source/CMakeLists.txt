cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

file(GLOB Interface_Output_Headers "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface_Output.hpp")
file(GLOB Interface_Output_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Output_Lib STATIC 
	${Interface_Output_Headers} 
	${Interface_Output_CPP_Files})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}//Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")