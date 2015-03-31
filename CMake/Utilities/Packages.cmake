#
#  @file  Evolvix_Utilities.cmake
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

#/////////////////////////////////////////////////////////////////////////////
#   Print source type error message
#/////////////////////////////////////////////////////////////////////////////
function(Print_Package_Source_Type_Error_Msg source_type)
    message(STATUS "${source_type} is not currently supported as an Evolvix package source.")
    message(FATAL_ERROR "Please contribute to the Evolvix project by making this work with your project and sending us a patch. Thanks!!!")
endfunction()


#/////////////////////////////////////////////////////////////////////////////
##
#   Pull down package sources and populate the packages folder via git
##
#/////////////////////////////////////////////////////////////////////////////
function(Git_Clone repo_source dest_dir commit_id)
    # If the directory exists and has a cmake lists file, just update it
    # This is relevant only for working branches. Release branches should not need to be updated
    if(IS_DIRECTORY "${dest_dir}/.git")
        message(STATUS "A repository at ${dest_dir} already exists.")
        message(STATUS "Attempting to update the repo located at ${dest_dir}")
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" fetch
            COMMAND "${GIT_EXECUTABLE}" checkout ${commit_id}
            COMMAND "${GIT_EXECUTABLE}" pull
            WORKING_DIRECTORY "${dest_dir}"
            RESULT_VARIABLE git_result
        )
    else()
        message(STATUS "Attempting to clone ${repo_source}")
        set(git_clone_cmd clone ${repo_source} --branch ${commit_id} --single-branch "${dest_dir}")
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" ${git_clone_cmd}
            RESULT_VARIABLE git_result
        )
    endif()
    
    if(git_result)
        message(FATAL_ERROR "Cloning of commit ${commit_id} in git repository ${repo_source} to ${dest_dir} failed. Aborting meta-build.")
    else()
        message(STATUS "Cloning of commit ${commit_id} in git repository ${repo_source} to ${dest_dir}.")
    endif()
endfunction()


#/////////////////////////////////////////////////////////////////////////////
##
#   Locate a package sources and populate the packages folder
##
#/////////////////////////////////////////////////////////////////////////////
function(Populate_Evolvix_Package_Source package_name package_version package_current source_type)
#Optional : source_location source_ID)

    set(${package_name}_Package_Path ${EVOLVIX_SOURCE_PACKAGES_DIR}/${package_name}/${package_version})
    set(${package_name}_Package_Path ${${package_name}_Package_Path} PARENT_SCOPE)
    list(GET ARGN 0 source_location)
    list(GET ARGN 1 source_ID)
    
    message(STATUS "Attempting to provide ${package_name} version ${package_version} source.")
    if(package_current)
        message(STATUS "${package_name} version ${package_version} is the current version.")
    endif()

    if(${source_type} STREQUAL TAR_GZ)
        Print_Package_Source_Type_Error_Msg("Tar/Gzip")
    elseif(${source_type} STREQUAL ZIP)
        Print_Package_Source_Type_Error_Msg("Zip")
    elseif(${source_type} STREQUAL GIT)
        message("git clone args: '${source_location}' '${${package_name}_Package_Path}' '${source_ID}'")
        Git_Clone(${source_location} "${${package_name}_Package_Path}" ${source_ID})
    elseif(${source_type} STREQUAL SVN)
        Print_Package_Source_Type_Error_Msg("Subversion")
    elseif(${source_type} STREQUAL HG)
        Print_Package_Source_Type_Error_Msg("Mercurial")
    elseif(${source_type} STREQUAL SYSTEM)
        Print_Package_Source_Type_Error_Msg("System installed source")
    else()
        Print_Package_Source_Type_Error_Msg("Unrecognized source type (${source_type})")
    endif()    

endfunction()

#/////////////////////////////////////////////////////////////////////////////


