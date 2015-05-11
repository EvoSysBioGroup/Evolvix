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
    message(WARNING "PAPAGENO is not supported on Windows.")
	return()
endif()

set(package_name PAPAGENO)
set(${package_name}_git_repo https://github.com/PAPAGENO-devels/papageno.git)

#/////////////////////////////////////////////////////////////////////////////
##
#   Add master
##
#/////////////////////////////////////////////////////////////////////////////

set(package_branch master)
set(package_version master)
set(${package_name}_Current False)

Populate_Evolvix_Package_Source(${package_name} ${package_version} ${package_name}_Current GIT ${${package_name}_git_repo} ${package_branch})

execute_process(COMMAND python2 --version
    RESULT_VARIABLE python2_ret_code
    OUTPUT_QUIET
    ERROR_QUIET
)

if(python2_ret_code)
    set(warning_msg "PAPAGENO requires python2 to be in the path.")
    set(warning_msg "${warning_msg}\nIf a python version 2.x is available, then make a symbolic link to it.\n\nFor example: 'sudo ln -s /usr/bin/python /usr/bin/python2'")
    message(WARNING ${warning_msg})
endif()

#################################################################################

