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
    include("${CMAKE_SOURCE_DIR}/../../../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(${EVOLVIX_CMAKE_UTILITY_PATH}/Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()

Set_Up_External_Project_protocol_buffers()

set(Evolvix_Quest_CC_Files)
set(Evolvix_Quest_Header_Files)

file(GLOB_RECURSE Evolvix_Proto_Files "${EVOLVIX_SOURCE_QUEST_PROTO_DIR}/*.proto")

# Put together the base of the protocol buffer command.
set(Generate_Protobuf_COMMAND ${PROTOC_BIN} -I=${EVOLVIX_SOURCE_QUEST_PROTO_DIR} --cpp_out=${EVOLVIX_SOURCE_QUEST_LIB_DIR})

# Iterate through the *.proto files that were found and generate a custom command to produce sources from them
foreach(file ${Evolvix_Proto_Files})

    get_filename_component(temp_base_name ${file} NAME_WE)
    set(temp_base_name    ${temp_base_name}.pb)

    set(temp_header_src   ${EVOLVIX_SOURCE_QUEST_LIB_DIR}/${temp_base_name}.h)
    set(temp_header_dest  ${EVOLVIX_HEADER_QUEST_LIB_DIR}/${temp_base_name}.h)
    set(temp_cc_file_name ${EVOLVIX_SOURCE_QUEST_LIB_DIR}/${temp_base_name}.cc)

    set(Evolvix_Quest_Header_Files ${Evolvix_Quest_Header_Files} ${temp_header_dest})
    set(Evolvix_Quest_CC_Files     ${Evolvix_Quest_CC_Files}     ${temp_cc_file_name})

    add_custom_command(
        OUTPUT ${temp_header_dest} ${temp_cc_file_name}
        COMMAND ${Generate_Protobuf_COMMAND} ${file}
        COMMAND ${CMAKE_COMMAND} -E rename ${temp_header_src} ${temp_header_dest}
        DEPENDS ${file}
    )
    
endforeach()

add_library(Evolvix_Quest_Lib STATIC 
	${Evolvix_Quest_Header_Files}
	${Evolvix_Quest_CC_Files}
)

# Including the header dir explicitly is necessary, since the generated files assume they are all in the same directory, which they will not be
include_directories("${EVOLVIX_HEADER_QUEST_LIB_DIR}")

target_link_libraries(Evolvix_Quest_Lib
    debug "${PROTOBUF_D_LIB}"
    debug "${PROTOC_D_LIB}"
    optimized "${PROTOBUF_LIB}"
    optimized "${PROTOC_LIB}"
)

add_dependencies(Evolvix_Quest_Lib protobuf)

set_target_properties(Evolvix_Quest_Lib PROPERTIES COMPILE_FLAGS "-Wno-shorten-64-to-32")