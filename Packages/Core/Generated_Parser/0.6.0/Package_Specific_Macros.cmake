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

macro(Generate_Parser_Source)
    # Output path for the quest header files.
    set(abs_header_dir ${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}/${package_header_rel_path})
    set(abs_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir})

    if(NOT EXISTS "${abs_header_dir}")
        execute_process(
            COMMAND  ${CMAKE_COMMAND} -E make_directory "${abs_header_dir}"
        )
    endif()

    if(NOT EXISTS "${abs_source_dir}")
        execute_process(
            COMMAND  ${CMAKE_COMMAND} -E make_directory "${abs_source_dir}"
        )
    endif()

    # Grab all the grammar files
    file(GLOB grammar_files "${CMAKE_CURRENT_SOURCE_DIR}/${grammar_dir}/*.g")

    ## Set up the commands for the generated language files
    foreach(grammar_file ${grammar_files})

        # Calculate the names of the generated files
        get_filename_component(temp_base_name ${grammar_file} NAME_WE)
        set(lexer_basename   ${temp_base_name}Lexer)
        set(parser_basename  ${temp_base_name}Parser)

        set(tmp_lexer_hpp    ${abs_source_dir}/${lexer_basename}.hpp)
        set(tmp_parser_hpp   ${abs_source_dir}/${parser_basename}.hpp)

        set(dst_lexer_cpp    ${abs_source_dir}/${lexer_basename}.cpp)
        set(dst_lexer_hpp    ${abs_header_dir}/${lexer_basename}.hpp)
        set(dst_parser_cpp   ${abs_source_dir}/${parser_basename}.cpp)
        set(dst_parser_hpp   ${abs_header_dir}/${parser_basename}.hpp)
        set(dst_token_file   ${abs_source_dir}/${temp_base_name}.tokens)
    
        add_custom_command(
            OUTPUT  "${dst_lexer_cpp}" "${dst_parser_cpp}" "${dst_lexer_hpp}" "${dst_parser_hpp}" "${dst_token_file}"
            MAIN_DEPENDENCY "${grammar_file}"
            COMMAND ${CMAKE_COMMAND} "-DGrammar_File:STRING=${grammar_file}" "-DGenerated_Dest:STRING=${abs_source_dir}" -P $<TARGET_FILE:ANTLR_3_5_2_GRAMMAR_PROCESSOR>
            COMMAND ${CMAKE_COMMAND} -E rename "${tmp_lexer_hpp}" "${dst_lexer_hpp}" 
            COMMAND ${CMAKE_COMMAND} -E rename "${tmp_parser_hpp}" "${dst_parser_hpp}" 
            VERBATIM
        )
    
        list(APPEND source_files "${dst_lexer_cpp}" "${dst_parser_cpp}")
        list(APPEND header_files "${dst_lexer_hpp}" "${dst_parser_hpp}")
        list(APPEND token_files   "${dst_token_file}")

    endforeach()

    foreach(file ${source_files})
        set_source_files_properties(${file} PROPERTIES COMPILE_FLAGS "-w")
    endforeach()

    source_group(Grammar_Files FILES
        ${grammar_files}
    )

    source_group(Token_Files FILES
        ${token_files}
    )
endmacro()