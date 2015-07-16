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

# Set the locations of the source files relative to this CMakeLists.txt file
set(source_dir  source)
set(include_dir include)
set(test_dir    test)

set(package_bin_path            ${EVOLVIX_BIN_ROOT})
set(package_lib_path            ${EVOLVIX_LIB_ROOT})
set(package_archive_path        ${EVOLVIX_LIB_ROOT})
set(package_header_rel_path     ${EVOLVIX_HEADER_DIR_NAME}/${package_name})

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version   0)
set(package_minor_version   1)
set(package_patch_version   0)
set(package_release_version 0)
set(package_merge_version   0)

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

epm_target_prep()

epm_target_add()

epm_target_configure()

epm_target_add_tests()

#################################
##
#  Handle the packaging and installation configuration
##

# Set the path for the CMake config files. The root current bin dir should be fine.
set(target_cmake_config_output_path ${CMAKE_CURRENT_BINARY_DIR})

if("${package_type}" STREQUAL "library")
    # if this is a library, we need to export lib settings and install the header files
	include(GenerateExportHeader)

   set(package_export_header "${CMAKE_CURRENT_BINARY_DIR}/include/${package_header_rel_path}/${package_name}_export.h")
	generate_export_header(${target_name}
	    BASE_NAME ${package_name}
        EXPORT_FILE_NAME "${package_export_header}"
	)

	install(
	    FILES
	        "${package_export_header}"
	    DESTINATION
	        "${package_header_path}"
	)
	
	foreach(header_file ${header_files})
	    file(RELATIVE_PATH relative_header_path "${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}" "${header_file}")
	    get_filename_component(relative_header_install_dir "${relative_header_path}" DIRECTORY)
	    file(TO_CMAKE_PATH "${package_include_path}/${relative_header_install_dir}" relative_header_install_dir)
	    install(
	      FILES
	        "${header_file}"
	      DESTINATION
	        "${relative_header_install_dir}"
	    )
	endforeach()

endif()

# Tell CMake what to use as root dirs for each artifact type
install(TARGETS ${target_name} EXPORT ${EXPORT_NAME}
    LIBRARY DESTINATION   "${package_lib_path}"
    ARCHIVE DESTINATION   "${package_archive_path}"
    RUNTIME DESTINATION   "${package_bin_path}"
    INCLUDES DESTINATION  "${package_header_path}"
    OPTIONAL
)

# Publish some version info so consumers know what version this is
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

# For both libs and bins, publish some configuration info that is useful when consuming this target
# This is target specific and the .in file needs to be tailored to the target. Some won't need this.
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/${package_name}Config.cmake.in"
    "${target_cmake_config_output_path}/${target_name}Config.cmake"
    INSTALL_DESTINATION cmake
    NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

# Now tell CMake to install the CMake config files along with the target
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
