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

###############################################################################
###
#   Start Package customization area. Most of the vars here can/should be changed.
###
###############################################################################

# Wipe out version variables if necessary
cmake_policy(SET CMP0048 NEW)

# Silence quoted variable warning
cmake_policy(SET CMP0054 NEW)

# Set the package name if necessary
if(NOT package_name)
    set(package_name Evolvix)
endif()

# Set the package type. Must be either 'library' or 'executable'
set(package_type executable)

# Set the locations of the source files
set(source_dir  ${CMAKE_CURRENT_SOURCE_DIR}/source)
set(test_dir    ${CMAKE_CURRENT_SOURCE_DIR}/test)

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version 0)
set(package_minor_version 1)
set(package_patch_version 0)

# List the link libraries here so it's easier to set up a package
set(package_link_libraries
    Evolvix_SystemInitializer_0_1_0
    Logger_Lib
    BOOST_FILESYSTEM_LIB
    BOOST_PROGRAM_OPTIONS_LIB
)

###############################################################################
###
#   End Package customization area
###
###############################################################################


# Allow parent packages to specify prefixes and postfixes for compatibility reasons
set(package_name ${PACKAGE_PREFIX}${package_name}${PACKAGE_POSTFIX})

# Build the version vars for later use
set(package_version_under   ${package_major_version}_${package_minor_version}_${package_patch_version})
set(package_version_point   ${package_major_version}.${package_minor_version}.${package_patch_version})

# Generate the target name based on the package name and version if specified
if(TARGET_APPEND_VERSION)
    set(target_name ${package_name}_${package_version_under})
else()
    set(target_name ${package_name})
endif()

project(${target_name}
    VERSION ${package_version_point}
)

# Grab all the source files, both cpp and hpp files to add for IDE's like Xcode and MSVC
file(GLOB_RECURSE   source_files    "${source_dir}/*.cpp")

# Build the target
set(target_add_parameters
    ${target_name} 
    ${DEFAULT_EXCLUDE_FROM_ALL}
    ${source_files}
)
if("${package_type}" STREQUAL "library")
    add_library(${target_add_parameters})
elseif("${package_type}" STREQUAL "executable")
    add_executable(${target_add_parameters})
endif()

# Make sure the name of the binary does not have the version in it
set_target_properties(${target_name} PROPERTIES OUTPUT_NAME ${package_name})

# Tell CMake to link the necessary libraries to the current target
target_link_libraries(${target_name}
    ${package_link_libraries}
)

# Test if this is the default target version, in which case, make an alias for consumers to use
if(NOT package_current OR ("${package_current}" STREQUAL "${package_version_point}"))
    if("${package_type}" STREQUAL "library")
        add_library(${package_name} ALIAS ${target_name})
    else()
        add_executable(${package_name} ALIAS ${target_name})
    endif()
endif()

# Add the tests for this target
add_subdirectory("${test_dir}")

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

install(TARGETS ${target_name} EXPORT ${EXPORT_NAME}
  LIBRARY DESTINATION "${PACKAGE_LIB_DIR}"
  ARCHIVE DESTINATION "${PACKAGE_LIB_DIR}"
  RUNTIME DESTINATION "${PACKAGE_BIN_DIR}"
  INCLUDES DESTINATION "${PACKAGE_INCLUDE_DIR}"
  OPTIONAL
)
