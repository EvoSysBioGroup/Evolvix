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

macro(Generate_Protobuf_Source)
    # Output path for the quest header files.
    set(Evolvix_Messages_Absolute_Path_of_Generated_Header  
            ${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}/${package_header_rel_path})

    if(NOT EXISTS "${Evolvix_Messages_Absolute_Path_of_Generated_Header}")
        execute_process(
            COMMAND ${CMAKE_COMMAND} -E make_directory "${Evolvix_Messages_Absolute_Path_of_Generated_Header}"
        )
    endif()
    
    # Put together the base of the protocol buffer command.
    # This puts all the output into the source dir. Then we move the headers to the header dir
    set(abs_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir})
    set(abs_message_dir ${CMAKE_CURRENT_SOURCE_DIR}/${message_dir})
    set(Generate_Protobuf_COMMAND "${PROTOC_BIN}" "-I=${abs_message_dir}" "--cpp_out=${abs_source_dir}")

    # Iterate through the *.proto files that were found and generate a custom command to produce sources from them
    file(GLOB_RECURSE proto_files "${abs_message_dir}/*.proto")
    foreach(file ${proto_files})

        get_filename_component(temp_base_name ${file} NAME_WE)
        set(temp_base_name    ${temp_base_name}.pb)

        # Construct the paths where the files will be generated and where they headers should be moved
        set(temp_header_src   "${abs_source_dir}/${temp_base_name}.h")
        set(temp_header_dest  "${Evolvix_Messages_Absolute_Path_of_Generated_Header}/${temp_base_name}.h")
        set(temp_cc_file_name "${abs_source_dir}/${temp_base_name}.cc")

        # Add the constructed file paths to the list of files to build the target with
        list(APPEND header_files "${temp_header_dest}")
        list(APPEND source_files "${temp_cc_file_name}")

        # Now make the command that will generate the protobuf code
        add_custom_command(
            OUTPUT "${temp_header_dest}" "${temp_cc_file_name}"
            COMMAND ${Generate_Protobuf_COMMAND} "${file}"
            COMMAND ${CMAKE_COMMAND} -E rename "${temp_header_src}" "${temp_header_dest}"
            DEPENDS "${file}"
        )
    endforeach()
endmacro()