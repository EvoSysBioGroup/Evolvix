cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Interface library
file(GLOB Interface_Header "${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Interface.hpp")

#Gather all the .cpp files for the Interface Library
file(GLOB Interface_CPP_File "${CMAKE_CURRENT_SOURCE_DIR}/Interface.cpp")

#Construct the library
add_library(Interface_Library STATIC 
	${Interface_CPP_File} 
	${Interface_Header})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")