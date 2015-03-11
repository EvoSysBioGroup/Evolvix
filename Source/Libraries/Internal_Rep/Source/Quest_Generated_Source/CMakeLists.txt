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

# set(Evolvix_Quest_CC_Files)
# set(Evolvix_Quest_Header_Files)
set(protobuf_src_dir ${CMAKE_CURRENT_SOURCE_DIR}/../Quest_Messages)
file(GLOB_RECURSE proto_src "${protobuf_src_dir}/*.proto")

#Iterate through the *.proto files that were found and generate a custom command to produce sources from them
foreach(file ${proto_src})
    get_filename_component(base_name ${file} NAME_WE)
    set(output_path ${CMAKE_CURRENT_SOURCE_DIR}/${base_name})

    set(quest_headers ${quest_headers} ${output_path}.pb.h)
    set(quest_cpp ${quest_cpp} ${output_path}.pb.cc)
	
    add_custom_command(
        OUTPUT ${output_path}.pb.h ${output_path}.pb.cc
        COMMAND protoc -I=${protobuf_src_dir} --cpp_out=. ${file}
        DEPENDS ${file}
		WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    )
endforeach()

add_library(Evolvix_Quest_Lib STATIC 
	${quest_headers}
	${quest_cpp}
)
set_target_properties(Evolvix_Quest_Lib PROPERTIES
	INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}"
)

# # Including the header dir explicitly is necessary, since the generated files assume they are all in the same directory, which they will not be
# include_directories("${EVOLVIX_HEADER_QUEST_LIB_DIR}")

target_link_libraries(Evolvix_Quest_Lib
	protobuf_lib
	protoc_lib
)