#
#  @file  SetVersionInfo.cmake
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 12/17/2013  Authors and contributors as listed in the corresponding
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

include(${CMAKE_CURRENT_LIST_DIR}/Version.cmake)

# Check for git so we can get the current branch name and hash
find_package(Git)

# Grab the branch, hash, and user name from git if possible
if(GIT_FOUND)
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" rev-parse --abbrev-ref HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE git_cmd_result 
        OUTPUT_VARIABLE git_branch_name
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    if(NOT ${git_cmd_result} EQUAL 0)
        message(SEND_ERROR "The command to get the current git branch failed with this result: ${git_cmd_result} and with this output: ${git_branch_name}")
        set(GIT_BRANCH_NAME "GIT_COMMAND_FAILED_TO_RETRIEVE_NAME" CACHE INTERNAL "")
    elseif("${git_branch_name}" STREQUAL "HEAD")
        set(GIT_BRANCH_NAME "WORKING_IN_DETACHED_HEAD"            CACHE INTERNAL "")
    else()
        set(GIT_BRANCH_NAME ${git_branch_name}                    CACHE INTERNAL "")
    endif()

    execute_process(
        COMMAND "${GIT_EXECUTABLE}" rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE git_cmd_result 
        OUTPUT_VARIABLE git_sha1_hash
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    if(NOT ${git_cmd_result} EQUAL 0)
        message(SEND_ERROR "The command to get the current git SHA1 hash failed with this result: ${git_cmd_result} and with this output: ${git_sha1_hash}")
        set(GIT_SHA1_SHORT "GIT_COMMAND_FAILED_TO_RETRIEVE_HASH"  CACHE INTERNAL "")
    else()
        set(GIT_SHA1_SHORT ${git_sha1_hash}                       CACHE INTERNAL "")
    endif()

    execute_process(
        COMMAND "${GIT_EXECUTABLE}" config user.name
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE git_cmd_result 
        OUTPUT_VARIABLE git_current_user_name
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    if(NOT ${git_cmd_result} EQUAL 0)
        if( "${git_cmd_result}" STREQUAL "" )
            message("The command to get the current git user.name failed. User name does not appear to have been set.")
            message(SEND_ERROR "Use the following command to set your user name: git config --global user.name \"Your Name\"")
        else()
            message(SEND_ERROR "The command to get the current git user.name failed with this result: ${git_cmd_result} and with this output: ${git_current_user_name}")
        endif()
        set(GIT_USER_NAME "GIT_COMMAND_FAILED_TO_RETRIEVE_USER_NAME" CACHE INTERNAL "")
    else()
        set(GIT_USER_NAME ${git_current_user_name}                   CACHE INTERNAL "")
    endif()

else()
        message(SEND_ERROR "Git was not found on this system. Unable to get branch name and hash.")
        set(GIT_BRANCH_NAME "GIT_NOT_FOUND" CACHE INTERNAL "")
        set(GIT_SHA1_SHORT  "GIT_NOT_FOUND" CACHE INTERNAL "")
        set(GIT_USER_NAME   "GIT_NOT_FOUND" CACHE INTERNAL "")
endif()

message("EVOLVIX_VERSION_HEADER_TEMPLATE: ${EVOLVIX_VERSION_HEADER_TEMPLATE}")
message("EVOLVIX_VERSION_HEADER:          ${EVOLVIX_VERSION_HEADER}")

configure_file(
  ${EVOLVIX_VERSION_HEADER_TEMPLATE}
  ${EVOLVIX_VERSION_HEADER}
  @ONLY
)
