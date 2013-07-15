
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Include all the headers
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf")

#Gather all the header files for the TSM library
file(GLOB TSM_Headers "${EVOLVIX_HEADER_DIR}/Query/TimeSeries_Amounts_Manager/*.hpp")

#Gather all the .cpp files for the TSM Library
file(GLOB TSM_CPP_FIles "./*.cpp")

#Construct the library
add_library(TSM_Lib STATIC ${TSM_Headers} 
	${TSM_CPP_FIles})
	