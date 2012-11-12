cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..") 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
file(REMOVE_RECURSE "${CMAKE_CURRENT_BINARY_DIR}/")

project(TimeSeries_Counts_Manager)

#Include all the headers
include_directories("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_51_0/")
include_directories("${Root_Dir}/Source/")


#Gather all the header files for the TSM library
file(GLOB TSM_Headers "${Root_Dir}/Source/Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/*.h")
set(ModelAnalyzer_abstract_Header "${Root_Dir}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h")
set(MultiIndex_TSM "${Root_Dir}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source/MultiIndex.cpp")
set(Evolvix_Parsed_Model_Header "${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h")

#Gather all the .cpp files for the TSM Library
file(GLOB TSM_CPP_FIles "./Source/*.cpp")


#Construct the library
add_library(TimeSeries_Counts_Manager STATIC ${SDM_Headers} 
	${ModelAnalyzer_abstract_Header} ${TSM_CPP_FIles} 
    ${MultiIndex_TSM})
	${Evolvix_Parsed_Model_Header}


#ONLY_BUILDING_LIBRARY_FLAG is set to true if we are not building the SDM test source code
#In other words, we only enter the "if" statement when we are building the SDM #test source code
if(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")

	add_executable(SDM_Test "./Test/TSM_test.cpp")
	target_link_libraries(TSM_Test TimeSeries_Counts_Manager)
endif(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")