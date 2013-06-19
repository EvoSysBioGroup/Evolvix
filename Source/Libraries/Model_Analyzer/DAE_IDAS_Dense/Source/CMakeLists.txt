cmake_minimum_required(VERSION 2.8.11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the DAE_IDAS_Dense library
set(Evolvix_Headers_Dir "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers")
set(Model_Analyzer_Header "${Evolvix_Headers_Dir}/Model_Analyzer/Model_Analyzer_Abstract.hpp")
set(Interface_Header "${Evolvix_Headers_Dir}/Internal_Rep/Interface/Interface.hpp")
file(GLOB DAE_IDAS_Dense_Header "${Evolvix_Headers_Dir}/Model_Analyzer/DAE_IDAS_Dense/*.hpp")

#Gather all the .cpp files for the DAE_IDAS_Dense Library
file(GLOB DAE_IDAS_Dense_CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

#Construct the library
add_library(DAE_IDAS_Dense_Library STATIC 
	${DAE_IDAS_Dense_Header} 
	${Model_Analyzer_Header} 
	${DAE_IDAS_Dense_CPP_FILES}
	${Interface_Header})