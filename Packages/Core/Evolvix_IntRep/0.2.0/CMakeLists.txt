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

# Set the package name if necessary
if(NOT package_name)
    set(package_name Evolvix_IntRep)
endif()

set(package_version 0_2_0)

project(${package_name}_${package_version})

set(source_dir    ${CMAKE_CURRENT_SOURCE_DIR}/source)
set(include_dir    ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(protobuf_dir ${CMAKE_CURRENT_SOURCE_DIR}/QuestProto)

file(GLOB_RECURSE   source_files    "${source_dir}/*.cpp")
file(GLOB_RECURSE   header_files    "${include_dir}/*.hpp")

add_subdirectory("${protobuf_dir}")
    
add_library(${package_name}_${package_version} STATIC 
    ${source_files}
    ${header_files}
)

target_link_libraries(${package_name}_${package_version}
    ${package_name}_${package_version}_QuestProto
)

message(WARNING "Lex_Cast should be made into an interface library, so int rep doesn't need to explicitly add dependencies to boost.")
add_dependencies(${package_name}_${package_version}
    boost
)

include_directories("${include_dir}")

set_target_properties(${package_name}_${package_version} PROPERTIES
	INTERFACE_INCLUDE_DIRECTORIES "${include_dir}"
)
