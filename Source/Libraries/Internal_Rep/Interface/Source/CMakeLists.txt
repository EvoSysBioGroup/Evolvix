cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Interface library
file(GLOB Interface_Header "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface/Interface.hpp")
file(GLOB Proto_Header "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/*.h")

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")

#Gather all the .cpp files for the Interface Library
file(GLOB Interface_CPP_File "${CMAKE_CURRENT_SOURCE_DIR}/Interface.cpp")
file(GLOB Proto_CPP_File "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/*.cc")

#Construct the library
add_library(Interface_Library STATIC 
	${Interface_CPP_File} 
	${Proto_CPP_File} 
	${Proto_Header} 
	${Interface_Header})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

target_link_libraries(Interface_Library "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf/src/.libs/libprotobuf.a")
target_link_libraries(Interface_Library "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf/src/.libs/libprotobuf-lite.a")
target_link_libraries(Interface_Library "$ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf/src/.libs/libprotoc.a")
