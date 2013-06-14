cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/sundials/cvodes-2.7.0/Evolvix_build/include/")
include_directories("${ROOT_DIR}/Source/")


#Gather all the header files for the ODE_CVODES library
file(GLOB ODE_CVODES_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODES/*.h")
set(Tool_abstract_Header "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h")
set(Evolvix_Internal_Representation_Header "${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Internal_Representation.h")

#Gather all the .cpp files for the ODE_CVODES Library
file(GLOB ODE_CVODES_CPP_FILES "./*.cpp")
set(ODE_Input_Index "${ROOT_DIR}/Source/Evolvix_Headers/Tools/ModelAnalyzers/ODE_Input_Index.cpp")

#Construct the library
add_library(ODE_CVODES_Library STATIC 
	${ODE_CVODES_Headers} 
	${Tool_abstract_Header} 
	${ODE_CVODES_CPP_FILES}
	${ODE_Input_Index}
	${Evolvix_Internal_Representation_Header})