
###
### CMakeList.txt file for producing the Evolvix_Worker Executable
###
### This binary ultimately parses e files and executes the simulations in them.
###

project ( Coordinator )

cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW) 

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")


#Include project header dirs
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")


#Include all the dependency packages
find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")


include_directories ("$ENV{EVOLVIX_ROOT_DIR}Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/")

# include ANTLR output
include_directories ("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/") 


#################### Evolvix_Parser library ######################
add_subdirectory ("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Parser/" "Evolvix_Parser_Library" )  




#################### This Compilation Unit: The Evolvix Worker ######################

## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Coordinator_Sources 
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Types.hpp"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Coordinator/Coordinator.hpp"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Coordinator/Source/Main.cpp"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Coordinator/Source/Coordinator.cpp"
)

#Construct executables
add_executable( Coordinator ${Evolvix_Coordinator_Sources})

# Link the Coordinator to its various libraries (that link to other libraries...). 
target_link_libraries (
		Coordinator
		Evolvix_Parser_Library
		"${PROTOBUF_LIB_DIR}/libprotobuf.a"
		"${PROTOBUF_LIB_DIR}/libprotoc.a"
) 