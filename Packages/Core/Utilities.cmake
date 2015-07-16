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

macro(epm_target_prep)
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
endmacro()

macro(epm_add_target)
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
endmacro()

macro(epm_target_configure)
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
endmacro()

macro(epm_target_add_tests)
    # Add the tests for this target
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")
        add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/${test_dir}")
    else()
        message(WARNING "${target_name} should have some tests associated with it, but it doesn't...")
    endif()
endmacro()








####################
# This macro will look in a given root directory for sub-folders with CMakeLists files
# It then passes the list on to the calling code in the variable named in Detected_Dirs_Var
####################
macro(Detect_CMake_Subdirs Root_Dir Detected_Dirs_Var)

    # Clear the incoming variable
    # For example, this becomes 'set(Detected_Versions)' if Detected_Versions is the
    # variable name that is being passed in to the macro
    set(${Detected_Dirs_Var})

    file(GLOB dir_content "${Root_Dir}/*")      # Get all the content in the Root_Dir
    foreach(item ${dir_content})                # Loop through the content one item at a time
        if(IS_DIRECTORY "${item}")              # Filter for only directories
            if(EXISTS "${item}/CMakeLists.txt") # Filter for dirs with CMakeLists files only
                list(APPEND ${Detected_Dirs_Var} "${item}") # Add those dirs to the list
            endif()
        endif()
    endforeach()
endmacro()


####################
# Take a variable with directories to add, loop over them, and add them
####################

macro(Add_CMake_Subdirs Detected_Dirs_Var)
    foreach(subdir ${${Detected_Dirs_Var}})
            add_subdirectory("${subdir}")
    endforeach()
endmacro()



####################
# Some alias hacks to make calls easier to understand in the calling context
# These just rename the above macros to be context specific
####################

# Package context
macro(Detect_Packages Source_Dir Detected_Packages_Var)
    Detect_CMake_Subdirs("${Source_Dir}" ${Detected_Packages_Var})
endmacro()
macro(Add_Packages Detected_Packages_Var)
    Add_CMake_Subdirs(${Detected_Packages_Var})
endmacro()

# Version context
macro(Detect_Versions Source_Dir Detected_Versions_Var)
    Detect_CMake_Subdirs("${Source_Dir}" ${Detected_Versions_Var})
endmacro()
macro(Add_Versions Detected_Versions_Var)
    Add_CMake_Subdirs(${Detected_Versions_Var})
endmacro()

