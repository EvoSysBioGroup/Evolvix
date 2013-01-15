cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include/")
include_directories("${ROOT_DIR}/Source/")


#Gather all the header files for the SDM library
file(GLOB SDM_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/*.h")
set(Tool_abstract_Header "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h")
set(Evolvix_Internal_Representation_Header "${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h")
set(Defined_Propensity_Functions_Header "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.h")

#Gather all the .cpp files for the SDM Library
file(GLOB SDM_CPP_FILES "./*.cpp")


#Construct the library
add_library(Sorting_Direct_Method_Library STATIC ${SDM_Headers} 
	${Tool_abstract_Header} ${SDM_CPP_FILES} 
	${Evolvix_Internal_Representation_Header}
    ${Defined_Propensity_Functions_Header})