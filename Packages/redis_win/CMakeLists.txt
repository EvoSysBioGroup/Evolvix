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

if(NOT WIN32)
    return()
endif()

set(REDIS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/redis-2.8.19")
set(REDIS_BUILD_DIR "${REDIS_DIR}/msvs/x64")

add_custom_target(redis ALL
    WORKING_DIRECTORY "${REDIS_DIR}/msvs"
    COMMAND msbuild RedisServer.sln /t:hiredis /t:RedisServer /p:Configuration=$<CONFIG>\;Platform=x64
)

add_library(redis_lib STATIC IMPORTED GLOBAL)
add_dependencies(redis_lib redis)
set_target_properties(redis_lib PROPERTIES
	IMPORTED_LOCATION_DEBUG "${REDIS_BUILD_DIR}/Debug/hiredis.lib"
	IMPORTED_LOCATION_RELEASE "${REDIS_BUILD_DIR}/Release/hiredis.lib"
	INTERFACE_LINK_LIBRARIES "${REDIS_BUILD_DIR}/$<CONFIG>/Win32_Interop.lib"
	INTERFACE_INCLUDE_DIRECTORIES "${REDIS_DIR}/deps"
)

add_executable(redis_server IMPORTED GLOBAL)
set_target_properties(redis_server PROPERTIES
	IMPORTED_LOCATION_DEBUG "${REDIS_BUILD_DIR}/Debug/redis-server.exe"
	IMPORTED_LOCATION_RELEASE "${REDIS_BUILD_DIR}/Release/redis-server.exe"
)
