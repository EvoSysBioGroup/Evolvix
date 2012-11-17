cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..") 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/")
include_directories("${ROOT_DIR}/Source/")

#Gather all the header files for the TSM library
file(GLOB TSM_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/*.h")

set(ModelAnalyzer_abstract_Header "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h")

set(Evolvix_Internal_Representation_Header "${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h")

#Gather all the .cpp files for the TSM Library
file(GLOB TSM_CPP_FIles "./*.cpp")

#Construct the library
add_library(TSM_Library STATIC ${TSM_Headers} 
	${ModelAnalyzer_abstract_Header} ${TSM_CPP_FIles} 
    ${MultiIndex_TSM}
	${Evolvix_Internal_Representation_Header})