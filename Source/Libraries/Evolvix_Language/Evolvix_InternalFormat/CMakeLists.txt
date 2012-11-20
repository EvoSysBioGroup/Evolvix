
###
### CMakeList.txt file for producing the Evolvix_InternalFormat Library
###
### This library ultimately parses e files, stores them in the internal protocol buffers format
### and facilitates access from the C++ code as well as reading and writing from/to disk.
###

### Change log for this file.
# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Library
# Loewe 2012-08-05 adjusted name of Evolvix_Parsed_Model.h
# Loewe 2012-09-27 Completely Rewritten
# Loewe 2012-11-15 Rewritten again to include more Evolvix datastructures


cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 



# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(Root_Dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")


# include the main include files as well
include_directories ("${Root_Dir}/Source/")


# Make sure the compiler can find include files from the Protocol Buffers library    
#include_directories ("${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/") 
include_directories ("${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/include/") 
#include_directories (/usr/include/sys/) 


# include Protocol Buffers output
include_directories ("${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/") 


# Make sure the compiler can find include files from our Boost library. 
include_directories ("${Root_Dir}/Source/Dependencies/Free/boost/boost_1_51_0/") 



## Protocol Buffers is built independently...
## call the CMake file for the ANTLR runtime
## add_subdirectory ("${Root_Dir}/Source/Dependencies/Free/ANTLR_C_Library/" "ANTLR_C_Library" )  



# Make sure the linker can find the ANTLR library once it is built. 
#link_directories ("${Root_Dir}/Build/Dependencies/ANTLR") 



# Make sure the linker can find the Protocol Buffers library once it is built. 
link_directories ("${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib") 





## add headers below to make CMake add headers to projects.
# define set of sources
# No GLOB on this occasion; there are only few files.
set ( Evolvix_InternalFormat_Library_sources 

"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.cpp"


# Wrapper Classes that hide the ProtocolBuffer classes
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.cpp"
"${Root_Dir}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.h"
      "${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.cpp"

# One manual header that includes all automatically generated header files
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/Evolvix_InternalFormat_Proto.h"


# The Automatically generated ProtocolBuffer classes
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.cc"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.h"
"${Root_Dir}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.cc"


)





#  use the following for a library
##Construct the library
#add_library(Evolvix_Parser_Library STATIC 
#    ${Evolvix_InternalFormat_Library_sources} 
#)



#Construct executables
#add_executable( Evolvix_InternalFormat_Library     ${Evolvix_InternalFormat_Library_sources}  )
add_library( Evolvix_InternalFormat_Library     ${Evolvix_InternalFormat_Library_sources}  )


# see example in http://snikt.net/index.php/2010/04/01/howto-use-cmake-with-cc-projects
# for use of dependencies.
#add_dependencies( Evolvix_InternalFormat_Library ANTLR_v_3_4_C_Runtime_Library )

# Link the Evolvix_InternalFormat_Library to the ANTLR library. 
target_link_libraries (Evolvix_InternalFormat_Library "${Root_Dir}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/lib/libprotobuf.a") 

