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

# Set the locations of the source files relative to this CMakeLists.txt file
set(source_dir  source)
set(test_dir    test)

# Set the install locations
set(package_bin_path ${EVOLVIX_BIN_ROOT})
set(package_lib_path  ${EVOLVIX_LIB_ROOT})
set(package_archive_path  ${EVOLVIX_LIB_ROOT})
set(package_header_rel_path  ${EVOLVIX_HEADER_DIR_NAME}/${package_name})

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version 0)
set(package_minor_version 1)
set(package_patch_version 0)
set(package_release_version 0)
set(package_merge_version 0)

# List the link libraries here so it's easier to set up a package
set(package_link_libraries
    PRIVATE Evolvix_SystemInitializer_0_1_0
    PRIVATE Logger_Lib
    PRIVATE BOOST_FILESYSTEM_LIB
    PRIVATE BOOST_PROGRAM_OPTIONS_LIB
)

# Set the compatability string. This can be anything, but the full package version makes accidentally linking disimilar version impossible
# **note that this is the variable name to evaluate later, not the string itself 
set(compatible_version_var package_version_point)

###############################################################################
###
#   End Package customization area
###
###############################################################################

# Build the version vars for later use
set(package_version_under   ${package_major_version}_${package_minor_version}_${package_patch_version})
set(package_version_point   ${package_major_version}.${package_minor_version}.${package_patch_version})

if(EPM_SUPPORT_MULTIPLE_VERSIONS)
    # Generate the target name based on the package name and version if specified
    set(target_name ${package_name}_${package_version_under})
    # Set up the public include path for the project
    set(package_include_path ${EVOLVIX_INCLUDE_ROOT}/${package_header_rel_path}/${package_version_point})
else()
    set(target_name ${package_name})
    set(package_include_path ${EVOLVIX_INCLUDE_ROOT})
endif()
set(package_header_path  ${package_include_path}/${package_header_rel_path})

# Test if this is the default target version and set flag for later use
if(NOT package_current OR ("${package_current}" STREQUAL "${package_version_point}"))
    set(target_current ON)
else()
    set(target_current OFF)
endif()

project(${target_name}
    VERSION ${package_version_point}
)

# Grab all the source files, both cpp and hpp files to add for IDE's like Xcode and MSVC
file(GLOB_RECURSE   source_files    "${CMAKE_CURRENT_SOURCE_DIR}/${source_dir}/*.cpp")

# If this is the current version, make sure we include it in ALL, otherwise, use the global setting
if(target_current)
    set(target_exclude_from_all)
else()
    set(target_exclude_from_all ${DEFAULT_EXCLUDE_FROM_ALL})
endif()

# Build the target
set(target_add_parameters
    ${target_name} 
    ${DEFAULT_EXCLUDE_FROM_ALL}
    ${source_files}
)
if("${package_type}" STREQUAL "library")
    add_library(${target_add_parameters})
    
    # Set the compiler definitions for consumers of the target
    if(NOT BUILD_SHARED_LIBRARIES)
        target_compile_definitions(${target_name}
            PUBLIC ${package_name}_STATIC_DEFINE
        )
    endif()
    set_target_properties(${target_name} PROPERTIES
        
        # Set the public version string
        VERSION ${package_version_point}

        # Set the shared library soversion for compatability
        SOVERSION ${package_major_version}

    )
elseif("${package_type}" STREQUAL "executable")
    add_executable(${target_add_parameters})
    set_target_properties(${target_name} PROPERTIES
        # Make sure the name of the binary does not have the version in it
        OUTPUT_NAME ${package_name}
        # Otherwise, you could set version like:
    	# Set the public version string
    	#VERSION ${package_version_point}
        # Which will create a bin named package_version and a symlink to it named package
    )
endif()

set_target_properties(${target_name} PROPERTIES	
    # Publish the version details for consumers
    INTERFACE_${target_name}_MAJOR_VERSION ${package_major_version}
    INTERFACE_${target_name}_MINOR_VERSION ${package_minor_version}
    INTERFACE_${target_name}_PATCH_VERSION ${package_patch_version}
    INTERFACE_${target_name}_RELEASE_VERSION ${package_release_version}
    INTERFACE_${target_name}_MERGE_VERSION ${package_merge_version}
)

# Tell CMake to link the necessary libraries to the current target
target_link_libraries(${target_name}
    ${package_link_libraries}
)

# Test if this is the default target version, in which case, make an alias for consumers to use
if(target_current)
    if("${package_type}" STREQUAL "library")
        add_library(${package_name} ALIAS ${target_name})
    else()
        add_executable(${package_name} ALIAS ${target_name})
    endif()
endif()

# Add the tests for this target
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")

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

#################################
##
#  Handle the packaging and installation configuration
##

set(target_cmake_config_output_path ${CMAKE_CURRENT_BINARY_DIR}/Evolvix)

if("${package_type}" STREQUAL "library")
    include(GenerateExportHeader)

    generate_export_header(${target_name}
        BASE_NAME ${package_name}
    )

    install(
        FILES
            "${CMAKE_CURRENT_BINARY_DIR}/${package_name}_export.h"
        DESTINATION
            "${package_evolvix_header_base}/${package_evolvix_rel_header_path}"
    )

    foreach(header_file ${header_files})
        file(RELATIVE_PATH rel_path "${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}" "${header_file}")
        get_filename_component(rel_install_dir "${rel_path}" DIRECTORY)
        file(TO_CMAKE_PATH "${package_evolvix_header_base}/${rel_install_dir}" rel_install_dir)
        install(
            FILES
                "${header_file}"
            DESTINATION
                "${rel_install_dir}"
        )
    endforeach()

endif()

install(TARGETS ${target_name} EXPORT ${EXPORT_NAME}
    LIBRARY DESTINATION "${PACKAGE_LIB_DIR}"
    ARCHIVE DESTINATION "${PACKAGE_LIB_DIR}"
    RUNTIME DESTINATION "${PACKAGE_BIN_DIR}"
    INCLUDES DESTINATION "${package_evolvix_header_base}"
    OPTIONAL
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${target_name}ConfigVersion.cmake"
    VERSION ${package_version_point}
    COMPATIBILITY ExactVersion
)

export(EXPORT ${EXPORT_NAME}
    FILE "${CMAKE_CURRENT_BINARY_DIR}/${target_name}Targets.cmake"
    NAMESPACE Evolvix::
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/${package_name}Config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${target_name}Config.cmake"
    INSTALL_DESTINATION cmake
    NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

set(ConfigPackageLocation cmake)
install(EXPORT ${EXPORT_NAME}
    FILE
        ${target_name}Targets.cmake
    NAMESPACE
        Evolvix::
    DESTINATION
        "${ConfigPackageLocation}"
)
install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${target_name}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${target_name}ConfigVersion.cmake"
    DESTINATION
        "${ConfigPackageLocation}"
)
