
cmake_minimum_required(VERSION 2.8.10)
cmake_policy(SET CMP0015 NEW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Worker/*.hpp")

#Gather all the .cpp files for the Worker Library
file(GLOB Worker_CPP_Files "./*.cpp")


	
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/DAE_IDAS_Dense/Source" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/DAE_IDAS_Dense/bin/")
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Query/TimeSeries_Counts_Manager/Source" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Query/TimeSeries_Counts_Manager/bin/")
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Interface/Source" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Interface/bin/")
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Model_Analyzer/SSA_SDM/Source/" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Model_Analyzer/SSA_SDM/bin")

#Construct the library
add_library(Worker_Library STATIC 
	${Worker_Headers} 
	${Worker_CPP_Files})

target_link_libraries(Worker_Library TSM_Library)
target_link_libraries(Worker_Library Interface_Library)
target_link_libraries(Worker_Library SSA_SDM_Library)
target_link_libraries(Worker_Library DAE_IDAS_Dense_Library)


#Include project header dirs
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")


#Include all the dependency packages
find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(IDAS REQUIRED)
include_directories("${IDAS_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")
target_link_libraries(Worker_Tests ${BOOST_UNIT_TEST_LIBRARY})

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})
