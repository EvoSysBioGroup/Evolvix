
cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0015 NEW) 

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

set(CMAKE_MODULE_PATH "$ENV{EVOLVIX_ROOT_DIR}/Build_Scripts/CMake_Modules")

project(Parser)

#Include project header dirs
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Source/")
include_directories("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Internal_Rep/Protobuf/")


# include ANTLR output
include_directories ("$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/") 


#Include all the dependency packages

include_directories ("$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost COMPONENTS Unit_Test REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")


## add headers below to make CMake add headers to projects.
# define set of sources

set ( Evolvix_Parser_Library_Sources

    "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRParser.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRParser.cpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRLexer.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Build/Libraries/Parser/Evolvix_Language_Definition_ANTLRLexer.cpp"

    "$ENV{EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Parser/Evolvix_File_Parsing.cpp"

)


set ( ANTLR_Cpp_Headers

    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3baserecognizer.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3baserecognizer.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3bitset.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3bitset.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3collections.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3collections.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontoken.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontoken.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontree.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontree.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreeadaptor.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreeadaptor.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreenodestream.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3commontreenodestream.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3convertutf.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3cyclicdfa.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3cyclicdfa.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3debugeventlistener.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3defs.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3errors.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3exception.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3exception.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3filestream.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3filestream.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3input.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3input.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3interfaces.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3intstream.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3intstream.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3lexer.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3lexer.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3memory.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3parser.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3parser.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3recognizersharedstate.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3recognizersharedstate.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3rewritestreams.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3rewritestreams.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3tokenstream.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3tokenstream.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3traits.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3treeparser.hpp"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Dependencies/Free/ANTLR/ANTLR_Cpp_Library/include/antlr3treeparser.inl"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Parser/ANTLR/Evolvix_Language_Definition_ANTLR.g"
    "$ENV{EVOLVIX_ROOT_DIR}/Source/Libraries/Parser/ANTLR/e.txt"
)



#Construct the library
add_library(Evolvix_Parser_Library STATIC 
    ${Evolvix_Parser_Library_Sources}
    ${ANTLR_Cpp_Headers}
)



