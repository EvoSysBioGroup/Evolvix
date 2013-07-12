

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

# Set some path variables for often used paths
SET(EVOLVIX_BUILD_PARSER_DIR "${EVOLVIX_BUILD_LIB_DIR}/Parser")
SET(EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/ANTLR_Cpp_Library/include")

#Include project header dirs
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf")


# include ANTLR output
include_directories ("${EVOLVIX_BUILD_PARSER_DIR}") 


#Include all the dependency packages

include_directories ("${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}")

find_package(Protobuf REQUIRED)
include_directories("${PROTOBUF_INCLUDE_DIR}")

find_package(Boost REQUIRED)
include_directories("${BOOST_INCLUDE_DIR}")


## add headers below to make CMake add headers to projects.
# define set of sources

set ( Evolvix_Parser_Library_Sources

    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRParser.hpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRParser.cpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRLexer.hpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRLexer.cpp"

    "${EVOLVIX_SOURCE_DIR}/Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"
    "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Evolvix_File_Parsing.cpp"

)


set ( ANTLR_Cpp_Headers

    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3baserecognizer.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3baserecognizer.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3bitset.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3bitset.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3collections.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3collections.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontoken.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontoken.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontree.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontree.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontreeadaptor.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontreeadaptor.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontreenodestream.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3commontreenodestream.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3convertutf.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3cyclicdfa.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3cyclicdfa.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3debugeventlistener.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3defs.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3errors.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3exception.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3exception.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3filestream.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3filestream.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3input.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3input.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3interfaces.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3intstream.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3intstream.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3lexer.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3lexer.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3memory.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3parser.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3parser.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3recognizersharedstate.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3recognizersharedstate.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3rewritestreams.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3rewritestreams.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3tokenstream.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3tokenstream.inl"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3traits.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3treeparser.hpp"
    "${EVOLVIX_SOURCE_ANTLR_INCLUDE_DIR}/antlr3treeparser.inl"
    "${EVOLVIX_SOURCE_LIB_DIR}/Parser/ANTLR/Evolvix_Language_Definition_ANTLR.g"
    "${EVOLVIX_SOURCE_LIB_DIR}/Parser/ANTLR/e.txt"
)



#Construct the library
add_library(Evolvix_Parser_Library STATIC 
    ${Evolvix_Parser_Library_Sources}
    ${ANTLR_Cpp_Headers}
)



