cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW)

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/")
include_directories("${ROOT_DIR}/Source/")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "${ROOT_DIR}/Source/Evolvix_Headers/Worker/*.hpp")

#Gather all the .cpp files for the Worker Library
file(GLOB Worker_CPP_FILES "./*.cpp")

add_subdirectory("${ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "${ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Library")
add_subdirectory("${ROOT_DIR}/Source/Libraries/Query/TimeSeries_Counts_Manager/Source" "${ROOT_DIR}/Build/Libraries/Query/TimeSeries_Counts_Manager/bin/TSM_Library")
add_subdirectory("${ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source" "${ROOT_DIR}/Build/Libraries/Internal_Rep/Interface/bin/Interface_Library")

#Construct the library
add_library(Worker_Library STATIC 
	${Worker_Headers} 
	${Worker_CPP_FILES})


target_link_libraries(Worker_Library DAE_IDAS_Dense_Library)
target_link_libraries(Worker_Library TSM_Library)
target_link_libraries(Worker_Library Interface_Library)