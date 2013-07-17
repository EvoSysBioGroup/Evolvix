#///
#///  @file  CMakeLists.txt
#///
#///  Licensing of this file is governed by the Evolvix Contributors License Agreement
#///  as described at http://evolvix.org/intro/legal
#///
#///  The license chosen for this file is the BSD-3-Clause
#///  ( http://opensource.org/licenses/BSD-3-Clause ):
#///
#///  Copyright (c) 7/11/13  Authors and contributors as listed in the corresponding
#///                code repository of this file and associated organizations if applicable.
#///                All rights reserved.
#////////////////////////////////////////////////////////////////////////////////
#///  Redistribution and use in source and binary forms, with or without modification,
#///  are permitted provided that the following conditions are met:
#///   - Redistributions of source code must retain the above copyright notice,
#///     this list of conditions and the following disclaimer.
#///   - Redistributions in binary form must reproduce the above copyright notice,
#///     this list of conditions and the following disclaimer in the documentation
#///     and/or other materials provided with the distribution.
#///   - Neither the names of authors nor the names of their organizations nor
#///     the names of other contributors to the project may be used to endorse or promote
#///     products derived from this software without specific prior written permission.
#///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
#///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
#///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
#///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
#///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
#///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
#///  OF THE POSSIBILITY OF SUCH DAMAGE.
#////////////////////////////////////////////////////////////////////////////////
#///  @todo      <#ToDo_here#>
#///  @bug       <#ToDo_here#>
#////////////////////////////////////////////////////////////////////////////////
#///  @brief     <#ToDo_brief_description#>
#///  @details   <#ToDo_detailed_description#>
#////////////////////////////////////////////////////////////////////////////////

# Set the project name
PROJECT(Evolvix_Parser_Library)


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



