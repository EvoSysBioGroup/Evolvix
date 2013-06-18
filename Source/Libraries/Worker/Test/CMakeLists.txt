cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "${ROOT_DIR}/Source/Worker/*.hpp")
set(ModelAnalyzer_abstract_Header "${ROOT_DIR}/Source/Evolvix_Headers/Model_Analyzer/ModelAnalyzer_abstract.hpp")
set(Interface_Header "${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Interface.hpp")
set(TSM_Header "${ROOT_DIR}/Source/Evolvix_Headers/Query/TimeSeries_Counts_Manager/*.hpp")

#Gather all the .cpp files for the SDM Library
file(GLOB SDM_CPP_FILES "./*.cpp")


#Construct the library
add_library(Sorting_Direct_Method_Library STATIC ${SDM_Headers} 
	${Tool_abstract_Header} ${SDM_CPP_FILES} 
	${Evolvix_Internal_Representation_Header}
    ${Defined_Propensity_Functions_Header})