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

set(E_ABCT_Wrapper_git_repo gitolite@144.92.142.11:RMODEL_KESK_ParamEstim_ABC)
set(E_ABCT_Wrpper_EXCLUDE_FROM_ALL EXCLUDE_FROM_ALL)

# Add version 0.1.0
set(E_ABCT_Wrapper_0_1_0_Source_Path  ${CMAKE_CURRENT_LIST_DIR}/0.1.0)

# Get the repo source
# This should be turned into a general function
message(STATUS "Attempting to provide the Evolvix wrapper for ABCToolbox version 0.1.0.")

if(IS_DIRECTORY "${E_ABCT_Wrapper_0_1_0_Source_Path}/abc")
    message(STATUS "Evolvix wrapper for ABCToolbox version 0.1.0 already detected.")
else()
    message(STATUS "Attempting to clone Evolvix wrapper for ABCToolbox version 0.1.0.")
    set(E_ABCT_Wrapper_git_clone_cmd clone ${E_ABCT_Wrapper_git_repo} --branch master --single-branch "${E_ABCT_Wrapper_0_1_0_Source_Path}")
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" ${E_ABCT_Wrapper_git_clone_cmd}
        WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}"
        RESULT_VARIABLE ABCT_git_result
    )
endif()

# This won't work for now, since there is no CMakeLists.txt file in the repo
# The repo should have been pulled down, so add it to the project
#add_subdirectory("${E_ABCT_Wrapper_0_1_0_Source_Path}")

# Here is where we're going to hack something together
if(IS_DIRECTORY "${E_ABCT_Wrapper_0_1_0_Source_Path}/abc")
    add_custom_target(Evolvix_ABCToolbox_Wrapper
        COMMAND "${CMAKE_COMMAND}" -E remove_directory "${E_ABCT_Wrapper_0_1_0_Source_Path}/PDFs"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory "${E_ABCT_Wrapper_0_1_0_Source_Path}/abc" "${CMAKE_CURRENT_BINARY_DIR}/abc"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:ABCestimator> "${CMAKE_CURRENT_BINARY_DIR}/abc/run_abc/ABCestimator"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:ABCsampler> "${CMAKE_CURRENT_BINARY_DIR}/abc/run_abc/ABCsampler"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:Evolvix> "${CMAKE_CURRENT_BINARY_DIR}/abc/run_abc/Evolvix"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:Worker_SSA_SDM> "${CMAKE_CURRENT_BINARY_DIR}/abc/run_abc/Worker_SSA_SDM"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:Worker_DAE_IDAS_Dense> "${CMAKE_CURRENT_BINARY_DIR}/abc/run_abc/Worker_DAE_IDAS_Dense"
        DEPENDS ABCestimator ABCsampler Evolvix Worker_SSA_SDM Worker_DAE_IDAS_Dense
    )
else()
    message(WARNING "The Evolvix ABCToolbox wrapper repo does not appear to have been downloaded correctly.")
    message(WARNING "The Evolvix ABCToolbox wrapper will not be available during this build.")
endif()
