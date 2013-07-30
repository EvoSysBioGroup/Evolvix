#
#  @file  Evolvix_Utilities.cmake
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


if(NOT TARGET Evolvix_Clean_CMake)
    add_custom_target(Evolvix_Clean_CMake
        COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/cmake_install.cmake"
        COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/CMakeCache.txt"
        COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/CTestTestfile.cmake"
        COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/DartConfiguration.tcl"
        COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/Makefile"
        COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}/CMakeFiles"
        COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}/CMakeScripts"
    )
endif()


if(NOT TARGET Evolvix_Clean_All)
    add_custom_target(Evolvix_Clean_All
        COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}"
    )
endif()


function(Clean_Evolvix_Build_Components)
    message("Cleaning the Evolvix Build directory")
    file(REMOVE "${EVOLVIX_BUILD_DIR}/CMakeCache.txt")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DIR}")
    file(REMOVE_RECURSE "${EVOLVIX_DOCUMENTATION_DIR}")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DIR}/Evolvix.xcodeproj")
endfunction()

function(Clean_Evolvix_Dependencies_Dir)
    message("Cleaning the Evolvix Dependencies directory")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DEPS_DIR}")
endfunction()

