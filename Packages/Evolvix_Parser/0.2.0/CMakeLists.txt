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

# Set the project name

# Grab all the grammar files
file(GLOB parser_grammar_files "${CMAKE_CURRENT_SOURCE_DIR}/grammar_files/*.g")

set(Generated_Files_Dir "${CMAKE_CURRENT_SOURCE_DIR}/generated")

set(generated_parser_headers)
set(generated_parser_sources)
set(generated_token_files)

## Set up the commands for the generated language files
foreach(grammar_file ${parser_grammar_files})

    # Calculate the names of the generated files
    get_filename_component(temp_base_name ${grammar_file} NAME_WE)
    set(lexer_basename      ${temp_base_name}Lexer)
    set(parser_basename     ${temp_base_name}Parser)

    set(lexer_cpp           ${Generated_Files_Dir}/${lexer_basename}.cpp)
    set(lexer_hpp           ${Generated_Files_Dir}/${lexer_basename}.hpp)
    set(parser_cpp          ${Generated_Files_Dir}/${parser_basename}.cpp)
    set(parser_hpp          ${Generated_Files_Dir}/${parser_basename}.hpp)
    set(token_file          ${Generated_Files_Dir}/${temp_base_name}.tokens)

    add_custom_command(
        OUTPUT "${lexer_cpp}" "${lexer_hpp}" "${parser_cpp}" "${parser_hpp}" "${token_file}"
        MAIN_DEPENDENCY "${grammar_file}"
        COMMAND ${CMAKE_COMMAND} -DGrammar_File:STRING=${grammar_file} -DGenerated_Dest:STRING=${Generated_Files_Dir} -P $<TARGET_FILE:ANTLR_3_4_GRAMMAR_PROCESSOR>
        VERBATIM
    )

    list(APPEND generated_parser_headers "${lexer_hpp}" "${parser_hpp}")
    list(APPEND generated_parser_sources "${lexer_cpp}" "${parser_cpp}")
    list(APPEND generated_token_files    "${token_file}")

endforeach()

## Now build the actual library

file(GLOB_RECURSE parser_source_files "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")
list(REMOVE_ITEM parser_source_files "${CMAKE_CURRENT_SOURCE_DIR}/source/main.cpp")


source_group(Grammar_Files           FILES
    ${parser_grammar_files}
)
source_group(Generated_Parser_Files  FILES
    ${generated_parser_sources}
    ${generated_parser_headers}
    ${generated_token_files}
)

#Construct the library
add_library(evolvix_parser_2 STATIC
    ${parser_source_files}
    ${generated_parser_sources}
)

include_directories(
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated"
    "${EVOLVIX_SOURCE_DIR}"
)

target_link_libraries(evolvix_parser_2
    Internal_Rep_Lib
    Logger_Lib
    BOOST_FILESYSTEM_LIB
    ANTLR_CPP_3_4
)

set_target_properties(evolvix_parser_2 PROPERTIES
	  INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(evolvix "${CMAKE_CURRENT_SOURCE_DIR}/source/main.cpp")
target_link_libraries(evolvix
    evolvix_parser_2
)

file(GLOB test_src "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp")
add_executable(parser_tests ${test_src})
add_test(parser_tests parser_tests)

target_link_libraries(parser_tests
    evolvix_parser_2 gmock gmock_main gtest "${CMAKE_THREAD_LIBS_INIT}" #only non-empty for Linux
)

