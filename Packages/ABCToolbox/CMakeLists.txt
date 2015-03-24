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

if(WIN32)
    message(STATUS "ABCToolbox is not supported on Windows.")
	return()
endif()

set(package_name ABCToolbox)
set(${package_name}_git_repo https://github.com/sakeel/ABCtoolbox.git)

# Tell the package targets to append the version to the target name to avoid target name collisions between different versions
set(${package_name}_Append_Version TRUE)

# Tell the targets to not build by default. They will only build if they are dependencies for other targets
set(${package_name}_EXCLUDE_FROM_ALL EXCLUDE_FROM_ALL)


#/////////////////////////////////////////////////////////////////////////////
##
#   Add Version 2.0.0
##
#/////////////////////////////////////////////////////////////////////////////

set(package_version 2.0.0)
set(package_branch dev-2.0.0)

# Let this version know it's current (i.e. make aliases)
set(${package_name}_Current TRUE)

Populate_Evolvix_Package_Source(${package_name} ${package_version} ${package_name}_Current GIT ${${package_name}_git_repo} ${package_branch})

add_subdirectory("${${package_name}_Package_Path}")

# Turn off the current version flag so any following version don't overwrite the targets
set(${package_name}_Current)

#################################################################################



