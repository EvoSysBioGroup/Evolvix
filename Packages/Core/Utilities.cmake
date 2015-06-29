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

macro(Detect_CMake_Subdirs Root_Dir Detected_Dirs_Var)
    set(${Detected_Dirs_Var})

    # Get all the directories in packages
    file(GLOB dir_content "${Root_Dir}/*")
    foreach(item ${dir_content})
        if(IS_DIRECTORY "${item}")
            if(EXISTS "${item}/CMakeLists.txt")
                list(APPEND ${Detected_Dirs_Var} "${item}")
            endif()
        endif()
    endforeach()
endmacro()

macro(Add_CMake_Subdirs Detected_Dirs_Var)
    foreach(subdir ${${Detected_Dirs_Var}})
            add_subdirectory("${subdir}")
    endforeach()
endmacro()

# Just some alias hacks to make calls easier to understand in the context
macro(Detect_Packages Source_Dir Detected_Packages_Var)
    Detect_CMake_Subdirs("${Source_Dir}" ${Detected_Packages_Var})
endmacro()
macro(Add_Packages Detected_Packages_Var)
    Add_CMake_Subdirs(${Detected_Packages_Var})
endmacro()

macro(Detect_Versions Source_Dir Detected_Versions_Var)
    Detect_CMake_Subdirs("${Source_Dir}" ${Detected_Versions_Var})
endmacro()
macro(Add_Versions Detected_Versions_Var)
    Add_CMake_Subdirs(${Detected_Versions_Var})
endmacro()

