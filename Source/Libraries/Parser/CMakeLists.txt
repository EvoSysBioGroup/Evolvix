# Loewe 2012-07-29 CMakeList.txt file for producing Evolvix_Library
# Loewe 2012-08-05 adjusted name of Evolvix_Parsed_Model.h
# Loewe 2012-09-27 Completely Rewritten
# Loewe 2012-11-28 Adjusted to new locations of Antlr output files

cmake_minimum_required(VERSION 2.8)

# Fix how CMake passes relative directories to the linker. see "cmake --help-policy CMP0015" for details.
cmake_policy(SET CMP0015 NEW) 

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../..")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

#######
#include all of the headers
# include the main include files as well
include_directories ("${ROOT_DIR}/Source/Evolvix_Headers/")

# Make sure the compiler can find include files from the ANTLR Cpp library  
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/") 

# include ANTLR output
include_directories ("${ROOT_DIR}/Build/Libraries/Parser/") 

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_52_0/") 

## add headers below to make CMake add headers to projects.
# define set of sources
set ( Evolvix_Parser_Library_Sources 



"${ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRParser.hpp"
"${ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRParser.cpp"

"${ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRLexer.hpp"
"${ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRLexer.cpp"

"${ROOT_DIR}/Source/Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"
"${ROOT_DIR}/Source/Libraries/Parser/Evolvix_File_Parsing.cpp"

"${ROOT_DIR}/Source/Evolvix_Headers/Parser/MoveData_From_ANTLR_To_Internal_Representation.hpp"
"${ROOT_DIR}/Source/Libraries/Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.cpp"

"${ROOT_DIR}/Source/Evolvix_Headers/Internal_Rep/Evolvix_Internal_Representation.hpp"

"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3baserecognizer.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3baserecognizer.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3bitset.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3bitset.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3collections.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3collections.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontoken.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontoken.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontree.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontree.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreeadaptor.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreeadaptor.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreenodestream.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreenodestream.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3convertutf.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3cyclicdfa.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3cyclicdfa.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3debugeventlistener.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3defs.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3errors.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3exception.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3exception.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3filestream.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3filestream.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3input.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3input.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3interfaces.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3intstream.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3intstream.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3lexer.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3lexer.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3memory.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3parser.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3parser.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3recognizersharedstate.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3recognizersharedstate.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3rewritestreams.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3rewritestreams.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3tokenstream.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3tokenstream.inl"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3traits.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3treeparser.hpp"
"${ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3treeparser.inl"

)



#Construct the library
add_library(Evolvix_Parser_Library STATIC 
    ${Evolvix_Parser_Library_Sources}
    ${ANTLR_Cpp_Headers}
)



