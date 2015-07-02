#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 6/1/15  Authors and contributors as listed in the corresponding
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

set(generated_target ${target_name}_generated)
project(${generated_target})

set(source_dir   source)
set(grammar_dir  grammar_files)
set(include_dir  include)
set(header_dir   ${include_dir}/Evolvix/Parser)

set(source_files)
set(header_files)
set(token_files)

# Grab all the grammar files
file(GLOB grammar_files "${CMAKE_CURRENT_SOURCE_DIR}/${grammar_dir}/*.g")

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}")
    execute_process(
        COMMAND  ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}"
    )
endif()

## Set up the commands for the generated language files
foreach(grammar_file ${grammar_files})

    # Calculate the names of the generated files
    get_filename_component(temp_base_name ${grammar_file} NAME_WE)
    set(lexer_basename   ${temp_base_name}Lexer)
    set(parser_basename  ${temp_base_name}Parser)

    set(tmp_lexer_hpp    ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/${lexer_basename}.hpp)
    set(tmp_parser_hpp   ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/${parser_basename}.hpp)

    set(dst_lexer_cpp    ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/${lexer_basename}.cpp)
    set(dst_lexer_hpp    ${CMAKE_CURRENT_SOURCE_DIR}/${header_dir}/${lexer_basename}.hpp)
    set(dst_parser_cpp   ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/${parser_basename}.cpp)
    set(dst_parser_hpp   ${CMAKE_CURRENT_SOURCE_DIR}/${header_dir}/${parser_basename}.hpp)
    set(dst_token_file   ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/${temp_base_name}.tokens)
    
    add_custom_command(
        OUTPUT  "${dst_lexer_cpp}" "${dst_parser_cpp}" "${dst_lexer_hpp}" "${dst_parser_hpp}" "${dst_token_file}"
        MAIN_DEPENDENCY "${grammar_file}"
        COMMAND ${CMAKE_COMMAND} -DGrammar_File:STRING=${grammar_file} -DGenerated_Dest:STRING=${CMAKE_CURRENT_SOURCE_DIR}/${source_dir} -P $<TARGET_FILE:ANTLR_3_4_GRAMMAR_PROCESSOR>
        COMMAND ${CMAKE_COMMAND} -E rename "${tmp_lexer_hpp}" "${dst_lexer_hpp}" 
        COMMAND ${CMAKE_COMMAND} -E rename "${tmp_parser_hpp}" "${dst_parser_hpp}" 
        VERBATIM
    )
    
    list(APPEND source_files "${dst_lexer_cpp}" "${dst_parser_cpp}")
    list(APPEND header_files "${dst_lexer_hpp}" "${dst_parser_hpp}")
    list(APPEND token_files   "${dst_token_file}")

endforeach()

source_group(Grammar_Files FILES
    ${grammar_files}
)

source_group(Token_Files FILES
    ${token_files}
)

add_library(${generated_target}
    ${DEFAULT_EXCLUDE_FROM_ALL}
    ${source_files}
    ${header_files}
)

target_link_libraries(${generated_target}
    Evolvix_IntRep_0_2_0
    Logger_Lib
    BOOST_FILESYSTEM_LIB
    ANTLR_CPP_3_4
    MUPARSER_LIB
)

# Include the libraries header files for building and for consuming packages
target_include_directories(${generated_target}
    PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}>"
    "$<INSTALL_INTERFACE:${include_dir}>"
    
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${header_dir}>"
    "$<INSTALL_INTERFACE:${header_dir}>"
)

install(TARGETS ${generated_target} EXPORT ${EXPORT_NAME}
  LIBRARY DESTINATION "${PACKAGE_LIB_DIR}"
  ARCHIVE DESTINATION "${PACKAGE_LIB_DIR}"
  RUNTIME DESTINATION "${PACKAGE_BIN_DIR}"
  INCLUDES DESTINATION "${PACKAGE_INCLUDE_DIR}"
)
