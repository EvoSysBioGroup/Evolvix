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
    set(package_name Generated_Parser)
endif()

# Set the package type. Must be either 'library' or 'executable'
set(package_type    library)

# Set the locations of the source files relative to this CMakeLists.txt file
set(source_dir  source)
set(include_dir include)
set(grammar_dir grammar_files)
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
    PUBLIC ANTLR_CPP_3_4
    PUBLIC Evolvix_IntRep_0_1_0
    PRIVATE Logger_Lib
    PRIVATE MUPARSER_LIB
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
set(package_version_underscore   ${package_major_version}_${package_minor_version}_${package_patch_version})
set(package_version_point   ${package_major_version}.${package_minor_version}.${package_patch_version})

if(EPM_SUPPORT_MULTIPLE_VERSIONS)
    # Generate the target name based on the package name and version if specified
    set(target_name ${package_name}_${package_version_underscore})
    # Set up the public include path for the project
    set(package_include_path ${EVOLVIX_INCLUDE_ROOT}/${package_header_rel_path}/${package_version_point})
else()
    set(target_name ${package_name})
    set(package_include_path ${EVOLVIX_INCLUDE_ROOT})
endif()
set(package_header_path  ${package_include_path}/${package_header_rel_path})

# Test if this is the default target version and set flag for later use
if(NOT package_default_version OR ("${package_default_version}" STREQUAL "${package_version_point}"))
    set(target_current ON)
else()
    set(target_current OFF)
endif()

project(${target_name}
    VERSION ${package_version_point}
)

############################
##
#   Specific to this package
#   
#   Generate the cpp and hpp files from the grammar
##
############################

# Output path for the quest header files.
set(abs_header_dir ${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}/${package_header_rel_path})
set(abs_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/${source_dir})

if(NOT EXISTS "${abs_header_dir}")
    execute_process(
        COMMAND  ${CMAKE_COMMAND} -E make_directory "${abs_header_dir}"
    )
endif()

if(NOT EXISTS "${abs_source_dir}")
    execute_process(
        COMMAND  ${CMAKE_COMMAND} -E make_directory "${abs_source_dir}"
    )
endif()

# Grab all the grammar files
file(GLOB grammar_files "${CMAKE_CURRENT_SOURCE_DIR}/${grammar_dir}/*.g")

## Set up the commands for the generated language files
foreach(grammar_file ${grammar_files})

    # Calculate the names of the generated files
    get_filename_component(temp_base_name ${grammar_file} NAME_WE)
    set(lexer_basename   ${temp_base_name}Lexer)
    set(parser_basename  ${temp_base_name}Parser)

    set(tmp_lexer_hpp    ${abs_source_dir}/${lexer_basename}.hpp)
    set(tmp_parser_hpp   ${abs_source_dir}/${parser_basename}.hpp)

    set(dst_lexer_cpp    ${abs_source_dir}/${lexer_basename}.cpp)
    set(dst_lexer_hpp    ${abs_header_dir}/${lexer_basename}.hpp)
    set(dst_parser_cpp   ${abs_source_dir}/${parser_basename}.cpp)
    set(dst_parser_hpp   ${abs_header_dir}/${parser_basename}.hpp)
    set(dst_token_file   ${abs_source_dir}/${temp_base_name}.tokens)
    
    add_custom_command(
        OUTPUT  "${dst_lexer_cpp}" "${dst_parser_cpp}" "${dst_lexer_hpp}" "${dst_parser_hpp}" "${dst_token_file}"
        MAIN_DEPENDENCY "${grammar_file}"
        COMMAND ${CMAKE_COMMAND} "-DGrammar_File:STRING=${grammar_file}" "-DGenerated_Dest:STRING=${abs_source_dir}" -P $<TARGET_FILE:ANTLR_3_4_GRAMMAR_PROCESSOR>
        COMMAND ${CMAKE_COMMAND} -E rename "${tmp_lexer_hpp}" "${dst_lexer_hpp}" 
        COMMAND ${CMAKE_COMMAND} -E rename "${tmp_parser_hpp}" "${dst_parser_hpp}" 
        VERBATIM
    )
    
    list(APPEND source_files "${dst_lexer_cpp}" "${dst_parser_cpp}")
    list(APPEND header_files "${dst_lexer_hpp}" "${dst_parser_hpp}")
    list(APPEND token_files   "${dst_token_file}")

endforeach()

source_group(Grammar_Files FILES
    ${grammar_files}
)

source_group(Token_Files FILES
    ${token_files}
)

############################
##
#   End Package Specific Code
##
############################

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
	INTERFACE_${target_name}_MAJOR_VERSION 		${package_major_version}
	INTERFACE_${target_name}_MINOR_VERSION 		${package_minor_version}
	INTERFACE_${target_name}_PATCH_VERSION 		${package_patch_version}
	INTERFACE_${target_name}_RELEASE_VERSION	${package_release_version}
	INTERFACE_${target_name}_MERGE_VERSION 		${package_merge_version}
)

# Include the libraries header files for building and for consuming packages
target_include_directories(${target_name} PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${include_dir}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
    "$<INSTALL_INTERFACE:${package_include_path}>"
    
    "$<BUILD_INTERFACE:${abs_header_dir}>"
    "$<INSTALL_INTERFACE:${include_dir}/${package_header_rel_path}>"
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
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")
else()
    message(WARNING "${target_name} should have some tests associated with it, but it doesn't...")
endif()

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
