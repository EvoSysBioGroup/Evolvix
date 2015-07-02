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

project(${target_name}_QuestProto)

set(source_files)
set(header_files)

file(GLOB_RECURSE proto_files "${CMAKE_CURRENT_SOURCE_DIR}/quest_messages/*.proto")

set(source_dir  ${CMAKE_CURRENT_SOURCE_DIR}/source)
set(include_dir include)
set(message_dir ${CMAKE_CURRENT_SOURCE_DIR}/quest_messages)

set(Quest_dir      include/Evolvix/${package_name}/Quest)
set(Quest_dir_full ${CMAKE_CURRENT_SOURCE_DIR}/${Quest_dir})

# Put together the base of the protocol buffer command.
set(Generate_Protobuf_COMMAND "${PROTOC_BIN}" "-I=${message_dir}" "--cpp_out=${source_dir}")

# Iterate through the *.proto files that were found and generate a custom command to produce sources from them
foreach(file ${proto_files})

    get_filename_component(temp_base_name ${file} NAME_WE)
    set(temp_base_name    ${temp_base_name}.pb)

    set(temp_header_src   ${source_dir}/${temp_base_name}.h)
    set(temp_header_dest  ${Quest_dir_full}/${temp_base_name}.h)
    set(temp_cc_file_name ${source_dir}/${temp_base_name}.cc)

    list(APPEND header_files "${temp_header_dest}")
    list(APPEND source_files "${temp_cc_file_name}")

    add_custom_command(
        OUTPUT "${temp_header_dest}" "${temp_cc_file_name}"
        COMMAND ${Generate_Protobuf_COMMAND} "${file}"
        COMMAND ${CMAKE_COMMAND} -E rename "${temp_header_src}" "${temp_header_dest}"
        DEPENDS "${file}"
    )
    
endforeach()

add_library(${target_name}_QuestProto 
    ${DEFAULT_EXCLUDE_FROM_ALL}
	${header_files}
	${source_files}
)

target_link_libraries(${target_name}_QuestProto
    PROTOBUF_LIB
    PROTOC_LIB
)

target_include_directories(${target_name}_QuestProto
    
    PUBLIC
    # Include the libraries header files for building and for consuming packages
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}>"
    "$<INSTALL_INTERFACE:${include_dir}>"

    # Including the header dir explicitly is necessary, since the generated files assume they are all in the same directory, which they will not be
    "$<BUILD_INTERFACE:${Quest_dir_full}>"
    "$<INSTALL_INTERFACE:${Quest_dir}>"
)

install(TARGETS ${target_name}_QuestProto EXPORT ${EXPORT_NAME}
  LIBRARY DESTINATION "${PACKAGE_LIB_DIR}"
  ARCHIVE DESTINATION "${PACKAGE_LIB_DIR}"
  RUNTIME DESTINATION "${PACKAGE_BIN_DIR}"
  INCLUDES DESTINATION "${PACKAGE_INCLUDE_DIR}"
)

