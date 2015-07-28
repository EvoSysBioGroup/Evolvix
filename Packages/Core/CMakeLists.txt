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

##########################
##  CMake options
##########################
option(BUILD_SHARED_LIBS "Build shared libraries? Default is static." OFF)

##########################
##  CTest options
##########################

##########################
##  CPack options
##########################

set(CPACK_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION ON CACHE BOOL "Make sure we error out if someone did something silly, like set an absolute install path" FORCE)

set(CPACK_COMPONENTS_ALL_IN_ONE_PACKAGE ON CACHE BOOL "Put all components into a single package file.")



##########################
##########################
##  Evolvix Package Manager Config
##########################
##########################

##########################
##  Superbuild options
##########################

set(EPM_SUPPORT_MULTIPLE_VERSIONS ON CACHE BOOL "Should packages try to support multiple versions of themselves?")

set(EPM_HOME_FOLDER  CACHE STRING "The path relative to <prefix> where all things should go.")
set(EPM_DEV_FOLDER  CACHE STRING "The path relative to <prefix> where all things development should go.")
set(EPM_RUN_FOLDER  CACHE STRING "The path relative to <prefix> where components necessary to run userland Evolvix go.")

##########################
##  Package Options
##########################
option(EPM_BUILD_ALL  "Build all the packages and their versions? This could take a while." OFF)
set(EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME Package_Specific_Macros.cmake CACHE STRING "The name of the file containing supporting macro code.")
mark_as_advanced(EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME)

##########################
## Install options
##########################
# This all probably seems convoluted, and it is. But we need each of these broken down like this for the packages.
# At least the way I'm doing this we do. There may be a more elegant way to decide where to install super build
# package files vs external dependencies, but that's for another version.
set(EPM_INSTALL_BIN_ROOT "bin" CACHE STRING "The root location to install binaries into for all projects.")
set(EPM_INSTALL_LIB_ROOT "lib" CACHE STRING "The root location to install shared libraries into for all projects.")
set(EPM_INSTALL_ARCHIVE_ROOT "lib" CACHE STRING "The root location to install static libraries into for all projects.")
set(EPM_INSTALL_INCLUDE_ROOT "include" CACHE STRING "The root location to install headers into for all projects.")

##########################
## EPM Packaging options
##########################


##########################
# Message options
##########################
#option(EPM_CMAKE_VERBOSE "Generate verbose CMake messages? Helps with debugging meta-build issues." OFF)
#option(EPM_BUILD_VERBOSE "Generate all the compiler and linker messages? Helps improve code quality." OFF)


##########################
# Compiler options
##########################
#option(EPM_BUILD_PEDANTIC "Adhere to strict language standards? This improves portability." ON)


##########################
##  Set up some details based on options set above
##########################

# This tells the add_ commands to make ALL depend on the targets or not, which means they either will
# or will not build by default. Regardless, they will build if another target depends on them, or if built specifically.
if(EPM_BUILD_ALL)
    set(DEFAULT_EXCLUDE_FROM_ALL)
else()
    set(DEFAULT_EXCLUDE_FROM_ALL EXCLUDE_FROM_ALL)
endif()

##########################
##  Evolvix package specific configuration
##########################
set(EVOLVIX_BIN_ROOT ${EPM_INSTALL_BIN_ROOT}/Evolvix)
set(EVOLVIX_LIB_ROOT  ${EPM_INSTALL_LIB_ROOT})
set(EVOLVIX_ARCHIVE_ROOT  ${EPM_INSTALL_ARCHIVE_ROOT})
set(EVOLVIX_INCLUDE_ROOT  ${EPM_INSTALL_INCLUDE_ROOT})
set(EVOLVIX_HEADER_DIR_NAME  Evolvix)


set(EVOLVIX_LIB_PREFIX e CACHE STRING "What to prefix on Evolvix lib files to avoid collisions with other projects in common lib folders.")

set(EVOLVIX_TARGET_STANDARD_LINK_LIBS
    PRIVATE
        Logger_Lib
)

hunter_add_package(GTest)
find_package(GTest CONFIG REQUIRED)

set(EVOLVIX_TEST_STANDARD_LINK_LIBS
    PRIVATE
        Logger_Lib
        GTest::gtest
        ${CMAKE_THREAD_LIBS_INIT} #non-empty unless using Linux
)
##########################
##  This is where the packages get included in the project
##########################

# Now find the packages
Detect_Packages("${CMAKE_CURRENT_SOURCE_DIR}" Detected_Packages)

# And add them to the project
Add_Packages(Detected_Packages)
