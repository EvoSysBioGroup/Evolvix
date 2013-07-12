
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

file(GLOB Interface_Transformer_Headers   "${EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface_Transformer.hpp")
file(GLOB Interface_Transformer_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(Interface_Transformer_Lib STATIC 
	${Interface_Transformer_Headers} 
	${Interface_Transformer_CPP_Files})
	
include_directories("${EVOLVIX_ROOT_DIR}/Source/")
include_directories("${EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost)
include_directories(${BOOST_INCLUDE_DIR})




