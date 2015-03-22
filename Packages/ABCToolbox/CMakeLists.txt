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

# TEMP
find_package(Git REQUIRED)
# END TEMP

set(ABCToolbox_git_repo https://github.com/sakeel/ABCtoolbox.git)
set(ABCToolbox_Append_Version TRUE)
set(ABCT_EXCLUDE_FROM_ALL EXCLUDE_FROM_ALL)

# Turn on the flag to let the next version know it's current
set(ABCToolbox_Current TRUE)

# Add version 2.0.0
set(ABCT_2_0_0_Source_Path  ${CMAKE_CURRENT_LIST_DIR}/2.0.0)

# Get the repo source
# This should be turned into a general function
message(STATUS "Attempting to provide ABCToolbox version 2.0.0 source.")
if(ABCToolbox_Current)
    message(STATUS "ABCToolbox version 2.0.0 is the current version.")
endif()

if(EXISTS "${ABCT_2_0_0_Source_Path}/CMakeLists.txt")
    message(STATUS "ABCToolbox version 2.0.0 source already detected.")
    message(STATUS "Attempting to update the ABCToolbox version 2.0.0 source")
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" fetch
        COMMAND "${GIT_EXECUTABLE}" pull
        WORKING_DIRECTORY "${ABCT_2_0_0_Source_Path}"
        RESULT_VARIABLE ABCT_git_result
    )
else()
    message(STATUS "Attempting to clone ABCToolbox version 2.0.0.")
    set(ABCToolbox_git_clone_cmd clone ${ABCToolbox_git_repo} --branch master --single-branch "${ABCT_2_0_0_Source_Path}")
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" ${ABCToolbox_git_clone_cmd}
        WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}"
        RESULT_VARIABLE ABCT_git_result
    )
endif()

# The repo should have been pulled down, so add it to the project
add_subdirectory("${ABCT_2_0_0_Source_Path}")

# Turn off the current version flag so any following version don't overwrite the targets
set(ABCToolbox_Current)

