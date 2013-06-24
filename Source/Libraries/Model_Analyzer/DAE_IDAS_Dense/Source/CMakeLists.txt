cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/include/")
include_directories("${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/include/")
include_directories("${ROOT_DIR}/Source/")


#Gather all the header files for the DAE_IDAS_Dense library
file(GLOB DAE_IDAS_Dense_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/*.hpp")
set(Model_abstract_Header "${ROOT_DIR}/Source/Evolvix_Headers/Model_Analyzer/Model_Analyzer_abstract.hpp")

#Gather all the .cpp files for the DAE_IDAS_Dense Library
file(GLOB DAE_IDAS_Dense_CPP_FILES "./*.cpp")

#Construct the library
add_library(DAE_IDAS_Dense_Library STATIC 
	${DAE_IDAS_Dense_Headers} 
	${Model_abstract_Header} 
	${DAE_IDAS_Dense_CPP_FILES})
	
target_link_libraries(DAE_IDAS_Dense_Library "${ROOT_DIR}/Source/Dependencies/Free/muparser/muparser_v2_2_3/Evolvix_build/lib/libmuparser.a")
target_link_libraries(DAE_IDAS_Dense_Library "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_idas.a")
target_link_libraries(DAE_IDAS_Dense_Library "${ROOT_DIR}/Source/Dependencies/Free/sundials/idas-1.1.0/Evolvix_build/lib/libsundials_nvecserial.a")