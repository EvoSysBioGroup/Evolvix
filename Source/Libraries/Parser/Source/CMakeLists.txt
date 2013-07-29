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

#Include all the dependency packages
include_directories("${EVOLVIX_HEADER_ANTLR_DIR}")


file(GLOB EVOLVIX_HEADER_PARSER_FILES       "${EVOLVIX_HEADER_PARSER_DIR}/*.hpp")
file(GLOB EVOLVIX_SOURCE_PARSER_FILES       "${EVOLVIX_SOURCE_PARSER_DIR}/Source/*.cpp")

file(GLOB EVOLVIX_HEADER_PARSER_ANTLR_FILES "${EVOLVIX_HEADER_PARSER_DIR}/ANTLR/*.hpp")
file(GLOB EVOLVIX_SOURCE_PARSER_ANTLR_FILES "${EVOLVIX_SOURCE_PARSER_DIR}/Source/ANTLR/*.cpp")

## add headers below to make CMake add headers to projects.
# define set of sources

set ( Evolvix_Parser_Library_Sources
    ${EVOLVIX_HEADER_PARSER_FILES}
    ${EVOLVIX_SOURCE_PARSER_FILES}
    
    ${EVOLVIX_HEADER_PARSER_ANTLR_FILES}
    ${EVOLVIX_SOURCE_PARSER_ANTLR_FILES}
    
    "${EVOLVIX_SOURCE_PARSER_DIR}/Source/ANTLR/Evolvix_Language_Definition_ANTLR.g"
    "${EVOLVIX_SOURCE_PARSER_DIR}/Source/e.txt"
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

file(COPY "${EVOLVIX_SOURCE_PARSER_DIR}/Source/e.txt" DESTINATION "${EVOLVIX_BUILD_PARSER_DIR}")
file(COPY "${EVOLVIX_SOURCE_PARSER_DIR}/Source/Example-FoxesRabbits.Evolvix.txt" DESTINATION "${EVOLVIX_BUILD_PARSER_DIR}")

find_package(Java)

if(${Java_JAVA_EXECUTABLE})
    set(ANTLR_OPTIONS " -report -verbose ")
    set(ANTLR_COMMAND "${Java_JAVA_EXECUTABLE} -jar ${ANTLR_JAR_FILE} -o ${EVOLVIX_SOURCE_PARSER_DIR}/Source  ${ANTLR_OPTIONS} ${EVOLVIX_SOURCE_PARSER_DIR}/Source/ANTLR/Evolvix_Language_Definition_ANTLR.g")
    message("Attempting to compile the C++ sources for the ANTLR lexer and parser for the Evolvix grammar.")
    message("Using the following ANTLR options:    ${ANTLR_OPTIONS}")
    message("If you just want to regenerate the parser code without running the whole build script, copy and past the following lines in a terminal window:")
    message("")
    message("${ANTLR_COMMAND}")
    message("")
    
    add_custom_command(
        TARGET Evolvix_Parser_Library
        PRE_BUILD
        COMMAND ${ANTLR_COMMAND}
        COMMAND ${CMAKE_COMMAND} -E copy "${EVOLVIX_SOURCE_PARSER_DIR}/Source/Evolvix_Language_Definition_ANTLRLexer.hpp" "${EVOLVIX_HEADER_PARSER_DIR}/ANTLR"
        COMMAND ${CMAKE_COMMAND} -E copy "${EVOLVIX_SOURCE_PARSER_DIR}/Source/Evolvix_Language_Definition_ANTLRParser.hpp" "${EVOLVIX_HEADER_PARSER_DIR}/ANTLR"
        COMMAND ${CMAKE_COMMAND} -E remove "${EVOLVIX_SOURCE_PARSER_DIR}/Source/Evolvix_Language_Definition_ANTLRParser.hpp" 
        COMMAND ${CMAKE_COMMAND} -E remove "${EVOLVIX_SOURCE_PARSER_DIR}/Source/Evolvix_Language_Definition_ANTLRLexer.hpp"
    )
endif()

add_dependencies(Evolvix_Parser_Library boost)

