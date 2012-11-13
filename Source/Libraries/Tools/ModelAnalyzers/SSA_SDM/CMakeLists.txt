cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

project(SSA_SDM)

#Include all the headers
include_directories("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_51_0/")
include_directories("${Root_Dir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")
include_directories("${Root_Dir}/Source/")


#Gather all the header files for the SDM library
file(GLOB SDM_Headers "${Root_Dir}/Source/Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/*.h")
set(Tool_abstract_Header "${Root_Dir}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h")
set(Evolvix_Internal_Representation_Header "${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h")
set(Defined_Propensity_Functions_Header "${Root_Dir}/Source/Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.h")

#Gather all the .cpp files for the SDM Library
file(GLOB SDM_CPP_FILES "./Source/*.cpp")


#Construct the library
add_library(Sorting_Direct_Method STATIC ${SDM_Headers} 
	${Tool_abstract_Header} ${SDM_CPP_FILES} 
	${Evolvix_Internal_Representation_Header}
    ${Defined_Propensity_Functions_Header})
    
#Call the TimeSeries_Manager CMake file
add_subdirectory("${Root_Dir}/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager")


#ONLY_BUILDING_LIBRARY_FLAG is set to true if we are not building the SDM test source code
#In other words, we only enter the "if" statement when we are building the SDM #test source code
if(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")

	add_executable(SDM_Test "./Test/SDM_Test.cpp")
	target_link_libraries(SDM_Test Sorting_Direct_Method)
	target_link_libraries(SDM_Test "${Root_Dir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/lib/libmuparser.a")
	target_link_libraries(SDM_Test TimeSeries_Counts_Manager)
endif(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")