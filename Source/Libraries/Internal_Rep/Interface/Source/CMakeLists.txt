cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")

#Gather all the header files for the Interface library
file(GLOB Interface_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/*.hpp")

#Gather all the .cpp files for the Interface Library
file(GLOB Interface_CPP_FILES "./*.cpp")

#Construct the library
add_library(Interface_Library STATIC 
	${Interface_CPP_FILES} 
	${Interface_Headers})
	
target_link_libraries(Interface_Library TSM_Library)
target_link_libraries(Interface_Library DAE_IDAS_Dense_Library)