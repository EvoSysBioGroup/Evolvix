#NEED TO ADD ALL DEPENDENCY STUFF IN THIS FILE, OTHERWISE CMAKE CAN'T FIND THE LIBS
#IN THE OTHER CMAKE FILES

project(evolvix)
cmake_minimum_required(VERSION 2.8.12.2)
include(ExternalProject)
include(CTest)

function(include_dirs)
	include_directories("/usr/local/include")
	include_directories(${DEP_DIR})
	include_directories(${DEP_DIR}/gmock-1.7.0/include)
	include_directories(${DEP_DIR}/gmock-1.7.0/gtest/include)
	include_directories(${DEP_DIR}/cppzmq)
	include_directories(${Boost_INCLUDE_DIRS})
	include_directories(${DEP_DIR}/zeromq_tests)
	include_directories(${DEP_DIR}/zeromq_tests)
	include_directories(${DEP_DIR}/zeromq_tests)
	include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)	
	include_directories(${CMAKE_CURRENT_BINARY_DIR}/bin/protobuf)
endfunction()

if(WIN32)
	message(FATAL "The CMakeLists file does not currently support Windows.")
endif()

set(PROJECT_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(CMAKE_OUTPUT_DIR "${CMAKE_BINARY_DIR}/bin")
set(DEP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dependencies")

#flags need to be set before adding subdirectories
if(UNIX AND NOT APPLE)
	set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} "-std=c++11")
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG -O0")
elseif(APPLE)
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11")
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++")
	set(CMAKE_XCODE_ATTRIBUTE_GCC_WARN_PEDANTIC YES)
else()
	message(FATAL "Cannot handle Windows")
endif()

#boost
#can't put the boost stuff in a function, because then the lib var isn't visible
set(Boost_THREADAPI pthread.so)
set(Boost_USE_STATIC_LIBS OFF)
set(CMAKE_FIND_LIBRARY_SUFFIXES .a .so .dylib)
set(CMAKE_FIND_LIBRARY_PREFIXES lib)
find_package(Boost REQUIRED COMPONENTS log system thread date_time filesystem)
list(REMOVE_ITEM Boost_LIBRARIES "/usr/lib/x86_64-linux-gnu/libpthread.a")

#threads
#need to find the threads package before adding the gmock subdirectory
find_package(Threads REQUIRED)

#gmock
add_subdirectory(${DEP_DIR}/gmock-1.7.0)

#hiredis
find_library(hiredis_lib hiredis "/usr/local/lib")

#zeromq
find_library(zeromq_lib zmq PATHS "/usr/local/lib")

#protobuf
find_library(protobuf_lib protobuf PATH "/usr/local/lib")

#sqlite
find_library(sqlite3_lib sqlite3 PATH "/usr/local/x86_64-linux-gnu")

include_dirs()

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src" ${CMAKE_OUTPUT_DIR})
