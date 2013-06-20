cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Worker/*.hpp")
set(Model_Analyzer_Header "${ROOT_DIR}/Source/Evolvix_Headers/Model_Analyzer/Model_Analyzer_Abstract.hpp")
set(Interface_Header "${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Interface.hpp")

#Gather all the .cpp files for the Worker Library
file(GLOB Worker_CPP_FILES "./*.cpp")

#Construct the library
add_library(Worker_Library STATIC 
	${Worker_Headers} 
	${Worker_CPP_FILES} 
	${Model_Analyzer_Header} 
	${Interface_Header})