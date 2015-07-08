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

include(Utilities.cmake)

option(BUILD_SHARED_LIBS "Build shared libraries? Default is static." OFF)

option(TARGET_APPEND_VERSION "Tell sub-packages whether or not to use their full version to avoid version conflicts"  ON)

option(EVOLVIX_SUPERBUILD "Is this the main Evolvix repo that builds everything else?" ON)
option(PACKAGE_BUILD_ALL  "Build all the packages and their versions? This could take a while." OFF)

if(PACKAGE_BUILD_ALL)
    set(DEFAULT_EXCLUDE_FROM_ALL)
else()
    set(DEFAULT_EXCLUDE_FROM_ALL EXCLUDE_FROM_ALL)
endif()

option(PACKAGE_CMAKE_VERBOSE "Generate verbose CMake messages? Helps with debugging meta-build issues." OFF)
option(PACKAGE_BUILD_VERBOSE "Generate all the compiler and linker messages? Helps improve code quality." OFF)
option(PACKAGE_BUILD_PEDANTIC "Adhere to strict language standards? This improves portability." ON)

# Make sure we error out if someone did something silly, like set an absolute install path
set(CPACK_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION ON)

# Now find the packages
Detect_Packages("${CMAKE_CURRENT_SOURCE_DIR}" Detected_Packages)

# And add them to the project
Add_Packages(Detected_Packages)
