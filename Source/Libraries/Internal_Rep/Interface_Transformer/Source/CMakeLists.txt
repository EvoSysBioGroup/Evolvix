
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

file(GLOB Interface_Transformer_Headers   "${EVOLVIX_HEADER_INTREP_DIR}/Interface_Transformer.hpp")
file(GLOB Interface_Transformer_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Transformer_Lib STATIC 
	${Interface_Transformer_Headers} 
	${Interface_Transformer_CPP_Files})
	
include_directories("${EVOLVIX_SOURCE_DIR}/")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf/")

include_directories(${EVOLVIX_BUILD_DEPS_DIR}/include)


