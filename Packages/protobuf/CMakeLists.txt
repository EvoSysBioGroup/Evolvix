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

cmake_minimum_required(VERSION 3.0)

set(PROTOBUF_DIR ${CMAKE_CURRENT_SOURCE_DIR}/protobuf-2.6.1)

add_executable(protoc IMPORTED GLOBAL)
add_dependencies(protoc protobuf)

add_library(protoc_lib STATIC IMPORTED GLOBAL)
add_dependencies(protoc_lib protobuf)

add_library(protobuf_lib STATIC IMPORTED GLOBAL)
add_dependencies(protobuf_lib protobuf)

set_target_properties(protobuf_lib PROPERTIES
	INTERFACE_INCLUDE_DIRECTORIES "${PROTOBUF_DIR}/src/"
)

if(WIN32)
	add_custom_target(protobuf
		WORKING_DIRECTORY "${PROTOBUF_DIR}/vsprojects"
		COMMAND msbuild protobuf.sln /p:Configuration=$<CONFIG>\;Platform=x64
	)
	
	set_target_properties(protoc PROPERTIES
		IMPORTED_LOCATION_DEBUG "${PROTOBUF_DIR}/vsprojects/x64/Debug/protoc.exe"
		IMPORTED_LOCATION_RELEASE "${PROTOBUF_DIR}/vsprojects/x64/Release/protoc.exe"
	)

	set_target_properties(protoc_lib PROPERTIES
		IMPORTED_LOCATION_DEBUG "${PROTOBUF_DIR}/vsprojects/x64/Debug/libprotoc.lib"
		IMPORTED_LOCATION_RELEASE "${PROTOBUF_DIR}/vsprojects/x64/Release/libprotoc.lib"
	)
	 
	set_target_properties(protobuf_lib PROPERTIES
		IMPORTED_LOCATION_DEBUG "${PROTOBUF_DIR}/vsprojects/x64/Debug/libprotobuf.lib"
		IMPORTED_LOCATION_RELEASE "${PROTOBUF_DIR}/vsprojects/x64/Release/libprotobuf.lib"
	)
else()
	add_custom_target(protobuf
		WORKING_DIRECTORY "${PROTOBUF_DIR}"
		COMMAND ./configure && make
	)

	set_target_properties(protoc PROPERTIES
		IMPORTED_LOCATION "${PROTOBUF_DIR}/src/protoc"
	)

	set_target_properties(protoc_lib PROPERTIES
		IMPORTED_LOCATION "${PROTOBUF_DIR}/src/.libs/libprotoc.a"
	)
	
	set_target_properties(protobuf_lib PROPERTIES
		IMPORTED_LOCATION "${PROTOBUF_DIR}/src/.libs/libprotobuf.a"
	)
endif()
