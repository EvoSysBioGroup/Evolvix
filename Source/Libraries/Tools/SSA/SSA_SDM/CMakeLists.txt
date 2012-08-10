cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
file(REMOVE_RECURSE "${CMAKE_CURRENT_BINARY_DIR}/")

project(SSA_SDM)

#Include all the headers
include_directories("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_50_0/")
include_directories("${Root_Dir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/include")
include_directories("${Root_Dir}/Source/Evolvix_Headers/SSA_SDM")
include_directories("${Root_Dir}/Source/Evolvix_Headers/")


#Gather all the header files for the SDM library
file(GLOB SDM_Headers "${Root_Dir}/Source/Evolvix_Headers/SSA_SDM/*.h")
set(Generator_and_Analyzer_Abstract_Header "${Root_Dir}/Source/Evolvix_Headers/Generator_and_Analyzer_Abstract.h")
set(Evolvix_Parsed_Model_Header "${Root_Dir}/Source/Evolvix_Headers/Evolvix_Parsed_Model.h")
set(Tool_Exception_Header "${Root_Dir}/Source/Evolvix_Headers/Tool_Exception.h")



#Gather all the .cpp files for the SDM Library
file(GLOB SDM_CPP_FILES "./Library_Source/*.cpp")


#Construct the library
add_library(Sorting_Direct_Method STATIC ${SDM_Headers} 
	${Generator_and_Analyzer_Abstract_Header} ${SDM_CPP_FILES} 
	${Evolvix_Parsed_Model_Header} ${Tool_Exception_Header})


#ONLY_BUILDING_LIBRARY_FLAG is set to true if we are not building the SDM test source code
#In other words, we only enter the "if" statement when we are building the SDM #test source code
if(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")

	add_executable(SDM_Test "./Test_Source/SDM_Test.cpp")
	target_link_libraries(SDM_Test Sorting_Direct_Method)
	target_link_libraries(SDM_Test "${Root_Dir}/Source/Dependencies/Free/muparser/muparser_v2_2_2/lib/libmuparser.dylib")
    target_link_libraries(SDM_Test "${Root_Dir}/Source/Dependencies/Free/boost/boost_1_50_0/stage/lib/libboost_unit_test_framework.a")

endif(NOT "${ONLY_BUILDING_LIBRARY_FLAG}")