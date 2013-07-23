#
#  @file  Evolvix_Global_Config.cmake
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 7/11/13  Authors and contributors as listed in the corresponding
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

######################################
##
#  Set CMake behavior and policies
##

# Set minimum required cmake version
cmake_minimum_required(VERSION 2.8)

# Suppress the no minimum version set error message
CMAKE_POLICY(SET CMP0000 OLD)

# See http://www.cmake.org/Wiki/CMake_Cross_Compiling for details
SET(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
SET(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY NEVER)
SET(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE NEVER)

######################################
##
#  Set Evolvix specific global variables
##

SET(APPLICATION_VERSION_MAJOR   "0")     # Signifies incompatabilities between version
SET(APPLICATION_VERSION_MINOR   "0")     # Signficant changes, enough for production release, but compatability is guaranteed
SET(APPLICATION_VERSION_PATCH   "2")     # Bug fixes and minor modifications to existing features
SET(APPLICATION_VERSION_RELEASE "ALPHA") # ALPHA, BETA, RC1, RC2, or "" for final production release

# Build the base version string
SET(APPLICATION_VERSION "${APPLICATION_VERSION_MAJOR}.${EVOLVIX_VERSION_MINOR}}.${APPLICATION_VERSION_MINOR}.${APPLICATION_VERSION_PATCH}")

# Append the release type if it's not empty, i.e. anything other than a production release
IF(NOT APPLICATION_VERSION_RELEASE EQUAL "")
   SET(APPLICATION_VERSION  "${APPLICATION_VERSION}-${APPLICATION_VERSION_RELEASE}")
ENDIF()

# Set the root Evolvix project directory
# It is the parent dir of the current file's parent dir.  I guess that means its the grandparent dir...
SET(EVOLVIX_ROOT_DIR        "${CMAKE_CURRENT_LIST_DIR}/.." CACHE INTERNAL "")

# Tell CMake where to find the CMake files like the find modules
SET(CMAKE_MODULE_PATH       "${EVOLVIX_ROOT_DIR}/CMake")

# ToDo: Remove this line. Set an environment variable with the root project dir. This is for compatibility with previous versions of our cmake files and can be removed once those have been updated.
SET(ENV{EVOLVIX_ROOT_DIR}   "${EVOLVIX_ROOT_DIR}")

# Set project header dir paths
SET(EVOLVIX_HEADER_DIR      "${EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers" CACHE INTERNAL "")

# Set project wide source Paths
SET(EVOLVIX_SOURCE_DIR      "${EVOLVIX_ROOT_DIR}/Source"         CACHE INTERNAL "")
SET(EVOLVIX_SOURCE_LIB_DIR  "${EVOLVIX_SOURCE_DIR}/Libraries"    CACHE INTERNAL "")
SET(EVOLVIX_SOURCE_DEPS_DIR "${EVOLVIX_SOURCE_DIR}/Dependencies" CACHE INTERNAL "")

# Set project wide build Paths
SET(EVOLVIX_BUILD_ROOT_DIR  "${EVOLVIX_ROOT_DIR}/Build"          CACHE INTERNAL "")
SET(EVOLVIX_BUILD_DIR       "${EVOLVIX_BUILD_ROOT_DIR}/Evolvix"  CACHE INTERNAL "")
SET(EVOLVIX_BUILD_LIB_DIR   "${EVOLVIX_BUILD_DIR}/Libraries"     CACHE INTERNAL "")
SET(EVOLVIX_BUILD_TOOL_DIR  "${EVOLVIX_BUILD_LIB_DIR}/Tool"      CACHE INTERNAL "")
SET(EVOLVIX_BUILD_DEPS_DIR  "${EVOLVIX_BUILD_ROOT_DIR}/Dependencies"     CACHE INTERNAL "")

# Documentation Path
SET(EVOLVIX_DOCUMENTATION_DIR "${EVOLVIX_BUILD_ROOT_DIR}/Documentation"  CACHE INTERNAL "")

#########
#########
#
# Individual component paths
#
#########

# Internal Representation
SET(EVOLVIX_HEADER_INTREP_DIR "${EVOLVIX_HEADER_DIR}/Internal_Rep")
SET(EVOLVIX_SOURCE_INTREP_DIR "${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep")
SET(EVOLVIX_BUILD_INTREP_DIR  "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep")

# Parser Library
SET(EVOLVIX_SOURCE_PARSER_DIR "${EVOLVIX_SOURCE_LIB_DIR}/Parser")
SET(EVOLVIX_BUILD_PARSER_DIR  "${EVOLVIX_BUILD_LIB_DIR}/Parser")
    
# Worker
SET(EVOLVIX_SOURCE_WORKERS_DIR "${EVOLVIX_SOURCE_DIR}/Workers/Source")
SET(EVOLVIX_BUILD_WORKERS_DIR  "${EVOLVIX_BUILD_DIR}/Workers")

# Coordinator
SET(EVOLVIX_SOURCE_COORDINATOR_DIR "${EVOLVIX_SOURCE_DIR}/Coordinator")
SET(EVOLVIX_BUILD_COORDINATOR_DIR  "${EVOLVIX_BUILD_DIR}/Coordinator")


#########
#########
#
# Dependencies paths
#
#########

# ANTLR (ToDo : At some point the files here should get copied into Build/Dependencies/include
SET(EVOLVIX_HEADER_ANTLR_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/ANTLR_Cpp_Library/include")

# boost 
SET(EVOLVIX_SOURCE_BOOST_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost_1_52_0")

# muparser 
SET(EVOLVIX_SOURCE_MUPARSER_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3")

# Protocol Buffers
SET(EVOLVIX_SOURCE_PROTOBUF_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ProtocolBuffers")

# sundials IDAS
SET(EVOLVIX_SOURCE_IDAS_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials/idas-1.1.0")

# gtest
SET(EVOLVIX_SOURCE_GTEST_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gtest-1.6.0")

# gmock
SET(EVOLVIX_SOURCE_GMOCK_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.6.0")

