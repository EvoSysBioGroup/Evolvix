

# Root needs to be at Top Level Evolvix folder to have all Builds be in the Build folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

#Include project header dirs
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf")

# include ANTLR output
include_directories ("${EVOLVIX_BUILD_PARSER_DIR}")


#Include all the dependency packages
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
include_directories("${EVOLVIX_HEADER_ANTLR_DIR}")

## add headers below to make CMake add headers to projects.
# define set of sources

set ( Evolvix_Parser_Library_Sources

    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRParser.hpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRParser.cpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRLexer.hpp"
    "${EVOLVIX_BUILD_PARSER_DIR}/Evolvix_Language_Definition_ANTLRLexer.cpp"

    "${EVOLVIX_HEADER_DIR}/Parser/Evolvix_File_Parsing.hpp"
    "${EVOLVIX_SOURCE_PARSER_DIR}/Evolvix_File_Parsing.cpp"

    "${EVOLVIX_SOURCE_PARSER_DIR}/ANTLR/Evolvix_Language_Definition_ANTLR.g"
    "${EVOLVIX_SOURCE_PARSER_DIR}/ANTLR/e.txt"
)


FILE(GLOB ANTLR_Cpp_Headers

    "${EVOLVIX_HEADER_ANTLR_DIR}/*.hpp"
    "${EVOLVIX_HEADER_ANTLR_DIR}/*.inl"
)



#Construct the library
add_library(Evolvix_Parser_Library STATIC 
    ${Evolvix_Parser_Library_Sources}
    ${ANTLR_Cpp_Headers}
)



