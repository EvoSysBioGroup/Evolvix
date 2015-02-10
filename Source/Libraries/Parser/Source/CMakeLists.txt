#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 7/22/13  Authors and contributors as listed in the corresponding
#                code repository of this file and associated organizations if applicable.
#                All rights reserved.
#/////////////////////////////////////////////////////////////////////////////
#  Redistribution and use in source and binary forms, with or without modification,
#  are permitted provided that the following conditions are met:
#   - Redistributions of source code must retain the above copyright notice,
#     this list of conditions and the following disclaimer.
#   - Redistributions in binary form must reproduce the above copyright notice,
#     this list of conditions and the following disclaimer in the documentation
#     and/or other materials provided with the distribution.
#   - Neither the names of authors nor the names of their organizations nor
#     the names of other contributors to the project may be used to endorse or promote
#     products derived from this software without specific prior written permission.
#  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
#  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
#  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
#  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
#  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
#  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
#  OF THE POSSIBILITY OF SUCH DAMAGE.
#/////////////////////////////////////////////////////////////////////////////

if(${CMAKE_SOURCE_DIR} EQUAL ${CMAKE_CURRENT_LIST_DIR})
    include("${CMAKE_SOURCE_DIR}/../../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(${EVOLVIX_CMAKE_UTILITY_PATH}/Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()

Set_Up_External_Project_boost()
Set_Up_External_Project_ANTLR()

# Set the project name
project(Evolvix_Parser_Lib)

# ANTLR assumes the cpp and hpp files are in the same directory, so we need to include the header dir explicitly
include_directories("${EVOLVIX_HEADER_ANTLR_DIR}")
include_directories("${EVOLVIX_HEADER_PARSER_DIR}")

# Put any headers here
set(Evolvix_Parser_Header_Files
    "${EVOLVIX_HEADER_DIR}/Parser.hpp"
)

# Grab all the grammar files
file(GLOB_RECURSE Evolvix_Language_Grammar_Files "${EVOLVIX_SOURCE_GRAMMAR_DIR}/*.g")

# And any non-generated source files here
set(Evolvix_Parser_Source_Files
    "${EVOLVIX_SOURCE_PARSER_DIR}/Parser.cpp"
)

# And any generated files here
file(GLOB_RECURSE Evolvix_Generated_Parser_Headers      "${EVOLVIX_HEADER_PARSER_DIR}/*.hpp")
file(GLOB_RECURSE Evolvix_Generated_Parser_Sources      "${EVOLVIX_SOURCE_PARSER_DIR}/Evolvix_Parser_Generated/*.cpp")
file(GLOB_RECURSE Evolvix_Generated_Grammar_Token_Files "${EVOLVIX_SOURCE_PARSER_DIR}/Evolvix_Parser_Generated/*.tokens")

foreach(file ${Evolvix_Generated_Parser_Sources})
    set_source_files_properties(${file} PROPERTIES COMPILE_FLAGS "-w")
endforeach()

source_group(Grammar_Files           FILES ${Evolvix_Language_Grammar_Files})
source_group(Generated_Parser_Files  FILES ${Evolvix_Generated_Parser_Sources} ${Evolvix_Generated_Parser_Headers} ${Evolvix_Generated_Grammar_Token_Files} )

#Construct the library
add_library(Evolvix_Parser_Lib STATIC 
    ${Evolvix_Parser_Header_Files}
    ${Evolvix_Parser_Source_Files}
    
    ${Evolvix_Generated_Parser_Sources}
    ${Evolvix_Generated_Parser_Headers}
    ${Evolvix_Generated_Grammar_Token_Files}
    
    ${Evolvix_Language_Grammar_Files}
)

target_link_libraries(Evolvix_Parser_Lib
    Internal_Rep_Lib
    Logger_Lib
    BOOST_FILESYSTEM_LIB
)

add_dependencies(Evolvix_Parser_Lib ANTLR boost)

