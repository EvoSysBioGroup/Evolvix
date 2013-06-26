cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..") 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

#Gather all the header files for the TSM library
file(GLOB TSM_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Query/TimeSeries_Counts_Manager/*.hpp")

#set(Model_Analyzer_Header "${ROOT_DIR}/Source/Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp")

#set(Interface_Header "${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Interface.hpp")

#Gather all the .cpp files for the TSM Library
file(GLOB TSM_CPP_FIles "./*.cpp")

#Construct the library
add_library(TSM_Library STATIC ${TSM_Headers} 
#	${Model_Analyzer_Header} 
#	${Interface_Header}
	${TSM_CPP_FIles})
	