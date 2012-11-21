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
# Kurt 2012-11-20 Removed all of the unnecessary commands, which were commented out but not removed

cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

#######
#include all of the headers
# include the main include files as well
include_directories ("${ROOT_DIR}/Source/")

# Make sure the compiler can find include files from the Protocol Buffers library    
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/include/") 

# include Protocol Buffers output
include_directories ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/") 

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/")



########
#gather all the source code for the library
set (Evolvix_InternalFormat_Library_Sources 
		
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.cpp"

# Wrapper Classes that hide the ProtocolBuffer classes
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.h"

"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.cpp"

# One manual header that includes all automatically generated header files
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/Evolvix_InternalFormat_Proto.h"


# The Automatically generated ProtocolBuffer classes
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Part.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Law.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Link_Action_To_Part.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Model_Action.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Query_TimeSeriesCount.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Data_Variable.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__Task.pb.cc"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/Evolvix_Proto__WorkUnit.pb.cc"
)

#Construct the library
add_library(Evolvix_InternalFormat_Library ${Evolvix_InternalFormat_Library_Sources} )