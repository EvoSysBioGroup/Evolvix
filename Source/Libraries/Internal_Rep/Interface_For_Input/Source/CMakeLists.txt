cmake_minimum_required(VERSION 2.8.10)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

file(GLOB Interface_For_Input_Headers "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Interface_For_Input/*.hpp")
file(GLOB Interface_For_Input_CPP_Files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

file(GLOB Evolvix_Proto_Headers "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/*.h")
file(GLOB Evolvix_Proto_CC "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/*.cc")
source_group("Evolvix_Protobuf\\Headers" FILES ${Evolvix_Proto_Headers})
source_group("Evolvix_Protobuf\\Source" FILES ${Evolvix_Proto_CC})

add_library(Interface_For_Input_Lib STATIC 
	${Interface_For_Input_CPP_Files} 
	${Interface_For_Input_Headers}
	${Evolvix_Proto_Headers}
	${Evolvix_Proto_CC})
	
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}//Source/Dependencies/Free/ProtocolBuffers/protobuf-2.5.0/src")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")

set(Protobuf_Lib_Dir $ENV{EVOLVIX_ROOT_DIR}/Build/Dependencies/Protobuf/lib)
target_link_libraries(Interface_For_Input_Lib
    "${Protobuf_Lib_Dir}/libprotobuf.a"
    "${Protobuf_Lib_Dir}/libprotobuf-lite.a"
    "${Protobuf_Lib_Dir}/libprotoc.a")