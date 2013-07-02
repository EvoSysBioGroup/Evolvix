
cmake_minimum_required(VERSION 2.8.10)
cmake_policy(SET CMP0015 NEW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

#Gather all the header files for the Worker library
file(GLOB Worker_Headers "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/*.hpp")

#Gather all the .cpp files for the Worker Library
file(GLOB Worker_CPP_Files "./Worker.cpp")

#Construct the library
add_library(Worker_Lib STATIC 
	${Worker_Headers} 
	${Worker_CPP_Files})

#Include project header dir
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src")

#Include all the dependency packages
find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(IDAS REQUIRED)
include_directories("${IDAS_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

find_package(muParser REQUIRED)
include_directories(${MUPARSER_INCLUDE_DIR})
