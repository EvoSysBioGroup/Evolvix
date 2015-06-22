#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 6/1/15  Authors and contributors as listed in the corresponding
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

cmake_policy(SET CMP0054 NEW)

# Set the package name if necessary
if(NOT package_name)
    set(package_name Evolvix)
endif()

# Set the package version string
set(package_version 0_1_0)

# Generate the project name based on the package name and version
set(target_name ${package_name}_${package_version})
project(${target_name})

# Set the locations of the source files
set(source_dir    ${CMAKE_CURRENT_SOURCE_DIR}/source)
set(test_dir        ${CMAKE_CURRENT_SOURCE_DIR}/test)

# Grab all the source files
file(GLOB_RECURSE   source_files    "${source_dir}/*.cpp")

# Build the actual binary 
add_executable(${target_name} 
    ${source_files}
)

# Make sure the name of the binary does not have the version in it
set_target_properties(${target_name} PROPERTIES OUTPUT_NAME ${package_name})

# Tell CMake to link the necessary libraries to the target bin
# This is target specific and can't really be generalized, other than possibly basic libs like logging
target_link_libraries(${target_name}
    Evolvix_SystemInitializer_0_1_0
    Evolvix_CLUI_0_1_0
    Coordinator
    Logger_Lib
    BOOST_FILESYSTEM_LIB
    BOOST_PROGRAM_OPTIONS_LIB
)

# Test if this is the default target version, in which case, make an alias for consumers to use
if("${package_name}_current" STREQUAL "${package_version}")
    add_executable(${package_name} ALIAS ${target_name})
endif()

# Copy over the files from the coordinator
add_custom_command(
    TARGET ${target_name}
    DEPENDS Coordinator

    # Copy the support files from the coordinator
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "$<TARGET_FILE_DIR:Coordinator>/Scripts"
        "$<TARGET_FILE_DIR:${target_name}>/Scripts"
    COMMAND ${CMAKE_COMMAND} -E rename
        "$<TARGET_FILE_DIR:${target_name}>/Scripts/Quest.Plot.Configuration.R"
        "$<TARGET_FILE_DIR:${target_name}>/Quest.Plot.Configuration.R"        
)

# Copy over the files from the coordinator
add_custom_command(
    TARGET ${target_name}
    DEPENDS Worker_MultiWorker

    # Copy the support files from the coordinator
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:${target_name}>/Workers"
    COMMAND ${CMAKE_COMMAND} -E copy
        "$<TARGET_FILE:Worker_MultiWorker>"
        "$<TARGET_FILE_DIR:${target_name}>/Workers"
)

# Grab a default quest file
# This should be parser specific, but this works for now.... sort of
add_custom_command(
    TARGET ${target_name}
    
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/../Examples/Models/Demo/Default_Quest.Evolvix.txt"
        "$<TARGET_FILE_DIR:${target_name}>/Default_Quest.Evolvix.txt"
)

# Add the tests for this target
add_subdirectory("${test_dir}")
