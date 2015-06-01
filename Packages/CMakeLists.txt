#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 3/26/15  Authors and contributors as listed in the corresponding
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

include("${EVOLVIX_CMAKE_UTILITY_PATH}/Packages.cmake")

set(Detected_Packages)

# Get all the directories in packages
#file(GLOB dir_content "*")
#foreach(item ${dir_content})
#    if(IS_DIRECTORY "${item}")
#        if(EXISTS "${item}/CMakeLists.txt")
#            list(APPEND Detected_Packages ${item})
#        endif()
#    endif()
#endforeach()

# Manually add packages here using list append
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/ANTLR)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/ABCToolbox)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/Evolvix_ABCToolbox_Wrapper)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/node)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/Evolvix_IntRep)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/Evolvix_Parser)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/redis_unix)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/redis_win)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/Timeseries_Observer)
list(APPEND Detected_Packages ${CMAKE_CURRENT_LIST_DIR}/virtualenv)

foreach(package ${Detected_Packages})
        add_subdirectory("${package}")
endforeach()