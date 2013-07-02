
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


#####
set(INTREP_SOURCE_DIR "$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep")


#####
#Include project header dirs

include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")


#####
#Include all the dependency packages

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost COMPONENTS Filesystem System REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")


include_directories ("$ENV{EVOLVIX_ROOT_DIR}Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/")


#####
# include ANTLR output
include_directories ("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/") 
add_subdirectory ("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Parser/" "${CMAKE_CURRENT_BINARY_DIR}/Parser" )


add_subdirectory("${INTREP_SOURCE_DIR}/Interface_Input/Source"       "${CMAKE_CURRENT_BINARY_DIR}/Interface_Input/bin")
add_subdirectory("${INTREP_SOURCE_DIR}/Interface_Output/Source"      "${CMAKE_CURRENT_BINARY_DIR}/Interface_Output/bin")
add_subdirectory("${INTREP_SOURCE_DIR}/Interface_Transformer/Source" "${CMAKE_CURRENT_BINARY_DIR}/Interface_Transformer/bin")
add_subdirectory("${INTREP_SOURCE_DIR}/Protobuf" "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf")
add_subdirectory("$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Tool/Lex_Cast" "${CMAKE_CURRENT_BINARY_DIR}/Tool/Lex_Cast/bin")




#################### This Compilation Unit: The Evolvix Worker ######################

## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Coordinator_Sources 
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Types.hpp"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Coordinator/Source/Main.cpp"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Coordinator/Source/Run_Multiple_Simulations.sh"
	"$ENV{EVOLVIX_ROOT_DIR}/Source/Coordinator/Source/Plot_Data.sh"
)



#Construct executables
add_executable( Coordinator ${Evolvix_Coordinator_Sources})



# Link the Coordinator to its various libraries (that link to other libraries...). 
target_link_libraries (
		Coordinator
		Evolvix_Parser_Library
	    Interface_Input_Lib
        Interface_Output_Lib
        Interface_Transformer_Lib
	    Evolvix_Protobuf_Lib
		Lex_Cast_Lib
		"${PROTOBUF_LIB_DIR}/libprotobuf.a"
		"${PROTOBUF_LIB_DIR}/libprotoc.a"
		"${BOOST_LIB_DIR}/libboost_filesystem.a"
		"${BOOST_LIB_DIR}/libboost_system.a"
)