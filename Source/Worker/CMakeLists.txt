
###
### CMakeList.txt file for producing the Evolvix_Worker Executable
###
### This binary ultimately parses e files and executes the simulations in them.
###

project ( Evolvix_Worker )

### Change log for this file.
# 2012-11-18 LLoewe Created file from CMakeList.txt for Evolvix_InternalFormat Library
#

cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")


# include the main include files as well
include_directories ("${ROOT_DIR}/Source/")



#################### Protocol Buffers ######################

#### Generic ####

# Make sure the compiler can find include files from the Protocol Buffers library    
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/include/") 
## Protocol Buffers as a runtime library is built independently...

# Make sure the linker can find the Protocol Buffers library once it is built. 
#link_directories ("${ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib") 

#### Evolvix Specific ####


# include Protocol Buffers output
include_directories ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/") 


#################### Boost ######################

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/") 


# Make sure the compiler can find include files from the ANTLR C library as well as antlr3config.h  
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/") 
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/") 

# include ANTLR output
include_directories ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_Parser/ANTLR/output/") 


#################### Evolvix_Parser library ######################
add_subdirectory ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_Parser/" "Evolvix_Parser_Library" )  



#################### Evolvix_InternalFormat library ######################
add_subdirectory ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/" "Evolvix_InternalFormat_Library" )  


#################### This Compilation Unit: The Evolvix Worker ######################


## add headers below to make CMake add headers to projects.
# define set of sources
# No GLOB on this occasion; there are only few files.
set ( Evolvix_Worker_Sources 
	"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"
	"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.cpp"
	"${ROOT_DIR}/Source/Worker/Evolvix_Worker_Main.cpp"
)

#Construct executables
add_executable( Evolvix_Worker ${Evolvix_Worker_Sources})

# Link the Evolvix_Worker to its various libraries (that link to other libraries...). 
target_link_libraries (
		Evolvix_Worker
		Evolvix_Parser_Library
		Evolvix_InternalFormat_Library
		ANTLR_v_3_4_C_Runtime_Library 
		"${ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib/libprotobuf.a"
) 