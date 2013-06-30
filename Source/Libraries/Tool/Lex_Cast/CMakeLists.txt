cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

file(GLOB Lex_Cast_Headers   "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Tool/Lex_Cast.hpp")
file(GLOB Lex_Cast_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Lex_Cast_Lib STATIC 
	${Lex_Cast_Headers} 
	${Lex_Cast_CPP_Files})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")