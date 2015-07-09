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
    set(package_name CommandLineUI)
endif()

# Set the package type. Must be either 'library' or 'executable'
set(package_type    library)

# Set the locations of the source files
set(source_dir  source)
set(include_dir include)
set(test_dir    test)

if(EPM_SUPERBUILD_PACKAGE)
    # Set the install locations relative to the superbuild install root
    set(package_bin_root ${EPM_SB_INSTALL_BIN_PATH})
    set(package_lib_root  ${EPM_SB_INSTALL_LIB_PATH})
    set(package_archive_root  ${EPM_SB_INSTALL_INCLUDE_PATH})
    set(package_include_root  ${EPM_SB_INSTALL_INCLUDE_PATH})
    # include path is complicated:
    #   <prefix>/(${all_include} OR ${SB_INCLUDE})/${package_name}[/${version_point}[/${SB_INCLUDE}]/${package_name]
else()
    set(package_bin_root ${EPM_INSTALL_BIN_ROOT})
    set(package_lib_root  ${EPM_INSTALL_LIB_PATH})
    set(package_archive_root  ${EPM_INSTALL_INCLUDE_PATH})
    set(package_include_root  ${EPM_INSTALL_INCLUDE_PATH})
endif()

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version 0)
set(package_minor_version 1)
set(package_patch_version 0)
set(package_release_version 0)
set(package_merge_version 0)

# List the link libraries here so it's easier to set up a package
set(package_link_libraries
    PUBLIC Coordinator
    PRIVATE Logger_Lib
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

# Allow parent packages to specify prefixes and postfixes for compatibility reasons
set(package_name ${EPM_PACKAGE_PREFIX}${package_name}${EPM_PACKAGE_SUFFIX})

# Build the version vars for later use
set(package_version_under   ${package_major_version}_${package_minor_version}_${package_patch_version})
set(package_version_point   ${package_major_version}.${package_minor_version}.${package_patch_version})

set(package_header_path  ${package_include_root}/${package_name})

# Generate the target name based on the package name and version if specified
if(EPM_SUPPORT_MULTIPLE_VERSIONS)
    set(target_name ${package_name}_${package_version_under})
    set(package_include_path ${package_include_root}/${package_header_path}/${package_version_point})
else()
    set(target_name ${package_name})
    set(package_include_path ${package_header_path})
endif()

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
file(GLOB_RECURSE   header_files    "${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}/*.hpp")

# If this is the current version, make sure we include it in ALL, otherwise, use the global setting
if(target_current)
    set(target_exclude_from_all)
else()
    set(target_exclude_from_all ${DEFAULT_EXCLUDE_FROM_ALL})
endif()

# Build the target
set(target_add_parameters
    ${target_name}
    ${target_exclude_from_all}
    ${source_files}
    ${header_files}
)
if("${package_type}" STREQUAL "library")
    add_library(${target_add_parameters})
    
    set_target_properties(${target_name} PROPERTIES
    	# Set the public version string
    	VERSION ${package_version_point}
    )
    
    if(NOT BUILD_SHARED_LIBRARIES)
        # Set the compiler definitions for consumers of the static target
        target_compile_definitions(${target_name}
            PUBLIC ${package_name}_STATIC_DEFINE
        )
    else()
        set_target_properties(${target_name} PROPERTIES
            # Set the shared library soversion for compatability
            SOVERSION ${package_major_version}
        )
    endif()

elseif("${package_type}" STREQUAL "executable")
    add_executable(${target_add_parameters})
    set_target_properties(${target_name} PROPERTIES
        # Make sure the name of the binary does not have the version in it even if the target does
        OUTPUT_NAME ${package_name}
    )
    if(EPM_SUPPORT_MULTIPLE_VERSIONS)
        set_target_properties(${target_name} PROPERTIES
            # Set the public version string
            # This will name the binary as ${package_name}-${package_version_point} and make a ${package_name} symlink
            VERSION ${package_version_point}
        )
    endif()
endif()

set_target_properties(${target_name} PROPERTIES
	# Publish the version details for consumers
	INTERFACE_${target_name}_MAJOR_VERSION ${package_major_version}
	INTERFACE_${target_name}_MINOR_VERSION ${package_minor_version}
	INTERFACE_${target_name}_PATCH_VERSION ${package_patch_version}
	INTERFACE_${target_name}_RELEASE_VERSION ${package_release_version}
	INTERFACE_${target_name}_MERGE_VERSION ${package_merge_version}
)

# Include the libraries header files for building and for consuming packages
target_include_directories(${target_name} PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}>"
    "$<INSTALL_INTERFACE:${package_include_path}>"
)

# Tell CMake to link the necessary libraries to the current target
target_link_libraries(${target_name}
    ${package_link_libraries}
)

# Test if this is the default target version, in which case, make an alias for consumers to use
if(target_current AND EPM_SUPPORT_MULTIPLE_VERSIONS)
    if("${package_type}" STREQUAL "library")
        add_library(${package_name} ALIAS ${target_name})
    else()
        add_executable(${package_name} ALIAS ${target_name})
    endif()
endif()

# Add the tests for this target
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")




#################################
##
#  Handle the packaging and installation configuration
##

set(target_cmake_config_output_path ${CMAKE_CURRENT_BINARY_DIR})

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
  RUNTIME DESTINATION "${package_evolvix_bin_base}"
  INCLUDES DESTINATION "${package_evolvix_header_base}"
  OPTIONAL
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
  "${target_cmake_config_output_path}/${target_name}ConfigVersion.cmake"
  VERSION ${package_version_point}
  COMPATIBILITY ExactVersion
)

export(EXPORT ${EXPORT_NAME}
  FILE "${target_cmake_config_output_path}/${target_name}Targets.cmake"
  NAMESPACE Evolvix::
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/${package_name}Config.cmake.in"
    "${target_cmake_config_output_path}/${target_name}Config.cmake"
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
    "${target_cmake_config_output_path}/${target_name}Config.cmake"
    "${target_cmake_config_output_path}/${target_name}ConfigVersion.cmake"
  DESTINATION
    "${ConfigPackageLocation}"
)
