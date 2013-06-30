cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

file(GLOB Interface_Transformer_Headers   "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface_Transformer.hpp")
file(GLOB Interface_Transformer_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Transformer_Lib STATIC 
	${Interface_Transformer_Headers} 
	${Interface_Transformer_CPP_Files})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Tool/Lex_Cast" "${CMAKE_CURRENT_BINARY_DIR}/Tool/Lex_Cast/bin")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")


