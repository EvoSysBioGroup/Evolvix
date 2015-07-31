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
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE NEVER)

# Make sure static libs are the default
SET(BUILD_SHARED_LIBS OFF)


######################################
##
#  Set Evolvix specific global variables
##

# Set the root Evolvix project directory
# It is the parent dir of the current file's parent dir.
get_filename_component( EVOLVIX_ROOT_DIR   ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
set(EVOLVIX_ROOT_DIR            ${EVOLVIX_ROOT_DIR}                     CACHE INTERNAL "")

# Tell CMake where to find the CMake files like the find modules
set(EVOLVIX_CMAKE_MODULE_PATH   ${EVOLVIX_ROOT_DIR}/CMake               CACHE INTERNAL "")
set(EVOLVIX_CMAKE_UTILITY_PATH  ${EVOLVIX_CMAKE_MODULE_PATH}/Utilities  CACHE INTERNAL "")
set(CMAKE_MODULE_PATH           ${EVOLVIX_CMAKE_MODULE_PATH}            CACHE INTERNAL "")

# Set project header dir paths
set(EVOLVIX_HEADER_DIR          ${EVOLVIX_ROOT_DIR}/Source/Evolvix_Headers  CACHE INTERNAL "")

# Set project-wide source Paths
set(EVOLVIX_SOURCE_EXAMPLES_DIR ${EVOLVIX_ROOT_DIR}/Examples            CACHE INTERNAL "")
set(EVOLVIX_SOURCE_DIR          ${EVOLVIX_ROOT_DIR}/Source              CACHE INTERNAL "")
set(EVOLVIX_SOURCE_PACKAGES_DIR ${EVOLVIX_ROOT_DIR}/Packages            CACHE INTERNAL "")
set(EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR ${EVOLVIX_SOURCE_PACKAGES_DIR}/External CACHE INTERNAL "")
set(DOCUMENTATION_SOURCE_DIR    ${EVOLVIX_ROOT_DIR}/Documentation       CACHE INTERNAL "")
set(DESIGN_DOCS_SOURCE_DIR     ${EVOLVIX_ROOT_DIR}/DesignDocs            CACHE INTERNAL "")
set(EVOLVIX_SOURCE_LIB_DIR      ${EVOLVIX_SOURCE_DIR}/Libraries         CACHE INTERNAL "")
set(EVOLVIX_SOURCE_DEPS_DIR     ${EVOLVIX_SOURCE_DIR}/Dependencies      CACHE INTERNAL "")
set(EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR ${CMAKE_MODULE_PATH}/Build_Scripts CACHE INTERNAL "")

# Set project wide build Paths
set(EVOLVIX_BUILD_PACKAGES_DIR    ${CMAKE_BINARY_DIR}/Packages          CACHE INTERNAL "")
set(EVOLVIX_BUILD_DIR			  ${CMAKE_BINARY_DIR}/Evolvix	        CACHE INTERNAL "")
set(EVOLVIX_BUILD_LIB_DIR		  ${EVOLVIX_BUILD_DIR}/Libraries        CACHE INTERNAL "")
set(EVOLVIX_BUILD_TOOL_DIR		  ${EVOLVIX_BUILD_LIB_DIR}/Tool         CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEPS_DIR		  ${CMAKE_BINARY_DIR}/Dependencies      CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEPS_HEADER_DIR ${EVOLVIX_BUILD_DEPS_DIR}/include     CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEPS_LIB_D_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/lib/Debug   CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEPS_LIB_DIR    ${EVOLVIX_BUILD_DEPS_DIR}/lib/Release CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEPS_BUILD_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/Build       CACHE INTERNAL "")


# Documentation Path
set(EVOLVIX_BUILD_DOCUMENTATION_DIR  ${EVOLVIX_BUILD_DIR}/Documentation             CACHE INTERNAL "")
set(EVOLVIX_BUILD_DEVELOPER_DOCS_DIR ${EVOLVIX_BUILD_DOCUMENTATION_DIR}/Developer   CACHE INTERNAL "")
set(EVOLVIX_BUILD_DESIGN_DOCS_DIR  ${EVOLVIX_BUILD_DIR}/DesignDocs             CACHE INTERNAL "")

# Install details
set(EVOLVIX_INSTALL_PREFIX      "${EVOLVIX_BUILD_DIR}/Install"          CACHE INTERNAL "")
set(CMAKE_INSTALL_PREFIX        "${EVOLVIX_INSTALL_PREFIX}"             CACHE INTERNAL "")


#########
#########
#
# Individual component paths
#
#########

# Evolvix binary
set(EVOLVIX_SOURCE_EVOLVIX_SOURCE_DIR  ${EVOLVIX_SOURCE_DIR}/Evolvix/Source                   CACHE INTERNAL "")
set(EVOLVIX_SOURCE_EVOLVIX_TEST_DIR    ${EVOLVIX_SOURCE_DIR}/Evolvix/Test                     CACHE INTERNAL "")
set(EVOLVIX_BUILD_EVOLVIX_DIR          ${EVOLVIX_BUILD_DIR}/Evolvix                           CACHE INTERNAL "")
set(EVOLVIX_TEST_EVOLVIX_DIR           ${EVOLVIX_BUILD_EVOLVIX_DIR}/Test                      CACHE INTERNAL "")

# Internal Representation
set(EVOLVIX_HEADER_INTREP_DIR   ${EVOLVIX_HEADER_DIR}/Internal_Rep                            CACHE INTERNAL "")
set(EVOLVIX_SOURCE_INTREP_DIR   ${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep                        CACHE INTERNAL "")
set(EVOLVIX_BUILD_INTREP_DIR    ${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep                         CACHE INTERNAL "")

# Worker
set(EVOLVIX_SOURCE_WORKERS_DIR  ${EVOLVIX_SOURCE_DIR}/Workers                                 CACHE INTERNAL "")
set(EVOLVIX_BUILD_WORKERS_DIR   ${EVOLVIX_BUILD_DIR}/Workers                                  CACHE INTERNAL "")

# Coordinator
set(EVOLVIX_SOURCE_COORDINATOR_SOURCE_DIR ${EVOLVIX_SOURCE_DIR}/Coordinator/Source            CACHE INTERNAL "")
set(EVOLVIX_SOURCE_COORDINATOR_TEST_DIR   ${EVOLVIX_SOURCE_DIR}/Coordinator/Test              CACHE INTERNAL "")
set(EVOLVIX_BUILD_COORDINATOR_DIR         ${EVOLVIX_BUILD_DIR}/Coordinator                    CACHE INTERNAL "")
set(EVOLVIX_TEST_COORDINATOR_DIR          ${EVOLVIX_BUILD_COORDINATOR_DIR}/Test               CACHE INTERNAL "")

# Internal Representation
set(EVOLVIX_HEADER_QUEST_LIB_DIR   ${EVOLVIX_HEADER_INTREP_DIR}/Quest_Messages                CACHE INTERNAL "")
set(EVOLVIX_SOURCE_QUEST_LIB_DIR   ${EVOLVIX_SOURCE_INTREP_DIR}/Source/Quest_Generated_Source CACHE INTERNAL "")
set(EVOLVIX_SOURCE_QUEST_PROTO_DIR ${EVOLVIX_SOURCE_INTREP_DIR}/Source/Quest_Message_Files    CACHE INTERNAL "")
set(EVOLVIX_BUILD_QUEST_DIR        ${EVOLVIX_BUILD_INTREP_DIR}/Quest                          CACHE INTERNAL "")

#Logging
set(EVOLVIX_SOURCE_LOGGER_DIR   ${EVOLVIX_SOURCE_DIR}/Logger                                  CACHE INTERNAL "")
set(EVOLVIX_BUILD_LOGGER_DIR    ${EVOLVIX_BUILD_DIR}/Logger                                   CACHE INTERNAL "")

#Model analyzers
set(EVOLVIX_BUILD_SSA_SDM_DIR   ${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM               CACHE INTERNAL "")
set(EVOLVIX_BUILD_SSA_NRM_DIR   ${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_NRM               CACHE INTERNAL "")
set(EVOLVIX_BUILD_CFD_DIR       ${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/CFD                   CACHE INTERNAL "")
set(EVOLVIX_BUILD_DAE_IDAS_DIR  ${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense        CACHE INTERNAL "")
set(EVOLVIX_BUILD_TSM_DIR       ${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager     CACHE INTERNAL "")

#Tools
set(EVOLVIX_BUILD_TOOL_DIR ${EVOLVIX_BUILD_LIB_DIR}/Tool                                      CACHE INTERNAL "")

#########
#########
#
# Universal configuration
#
#########

# The universal dependency include dirs
include_directories(${EVOLVIX_BUILD_DEPS_DIR}/include)

#########
#########
#
# Specific files and misc. global variables
#
#########

set(EVOLVIX_DOXYFILE_MAIN_IN        ${EVOLVIX_SOURCE_DIR}/doxyfile.in                         CACHE INTERNAL "")
set(EVOLVIX_DOXYFILE_MAIN_OUT       ${EVOLVIX_BUILD_DEVELOPER_DOCS_DIR}/evolvix_doxyfile      CACHE INTERNAL "")

set(EVOLVIX_DOXYFILE_QUEST_MESSAGE_IN  ${EVOLVIX_SOURCE_QUEST_PROTO_DIR}/doxyfile.in              CACHE INTERNAL "")
set(EVOLVIX_DOXYFILE_QUEST_MESSAGE_OUT ${EVOLVIX_BUILD_DEVELOPER_DOCS_DIR}/quest_message_doxyfile CACHE INTERNAL "")


set(EVOLVIX_VERSION_HEADER_TEMPLATE ${EVOLVIX_HEADER_DIR}/Version.hpp.in                      CACHE INTERNAL "")
set(EVOLVIX_VERSION_HEADER          ${EVOLVIX_HEADER_DIR}/Version.hpp                         CACHE INTERNAL "")

# Example Quest files can go here
set(EVOLVIX_EXAMPLE_QUEST_FILES
    ${EVOLVIX_ROOT_DIR}/Examples/Models/Demo/Default_Quest.Evolvix.txt
    ${EVOLVIX_ROOT_DIR}/Examples/Models/Start_Here/1_Oxyglobin_HelloWorld.Evolvix.txt
    ${EVOLVIX_ROOT_DIR}/Examples/Models/Start_Here/2_PredatorPrey_SimpleToy.Evolvix.txt
    CACHE INTERNAL ""
)





#########
#########
#
# Vars for the new build system. Just so they are nice and organized when the old system goes away
#
#########

set(CMAKE_INSTALL_PREFIX        ${CMAKE_BINARY_DIR}/Install CACHE INTERNAL "")

set(EXPORT_NAME                 EvolvixTargets  CACHE INTERNAL "")
set(COMPONENT_NAME              EvolvixTargets  CACHE INTERNAL "")

set(PACKAGE_BIN_DIR             bin     CACHE INTERNAL "")
set(PACKAGE_INCLUDE_DIR         include CACHE INTERNAL "")
set(PACKAGE_LIB_DIR             lib     CACHE INTERNAL "")

include(ProcessorCount)
ProcessorCount(EVOLVIX_PARALLEL_JOBS)
