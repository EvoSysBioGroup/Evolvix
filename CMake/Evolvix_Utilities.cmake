#
#  @file  Evolvix_Utilities.cmake
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 7/22/13  Authors and contributors as listed in the corresponding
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




#/////////////////////////////////////////////////////////////////////////////
##
#   Build the Doxygen generated developer documentation
##
#/////////////////////////////////////////////////////////////////////////////
    # ToDo : This should also be implemented as a custom target so that it can be generated via a build generator
function(Build_Evolvix_Developer_Docs)

    # Make sure the build version of the Documentation folder exists
    file(MAKE_DIRECTORY "${EVOLVIX_BUILD_DOCUMENTATION_DIR}")
    file(MAKE_DIRECTORY "${EVOLVIX_BUILD_DEVELOPER_DOCS_DIR}")
    
    # Generate standard Doxygen output
    configure_file("${EVOLVIX_DOXYFILE_MAIN_IN}" "${EVOLVIX_DOXYFILE_MAIN_OUT}")
    execute_process(
        COMMAND "${DOXYGEN_EXECUTABLE}" "${EVOLVIX_DOXYFILE_MAIN_OUT}"
        WORKING_DIRECTORY "${EVOLVIX_SOURCE_DIR}"
    )

    # Generate documentation for the Evolvix protocol buffer messages
    configure_file("${EVOLVIX_DOXYFILE_QUEST_MESSAGE_IN}" "${EVOLVIX_DOXYFILE_QUEST_MESSAGE_OUT}")
    execute_process(
        COMMAND "${DOXYGEN_EXECUTABLE}" "${EVOLVIX_DOXYFILE_QUEST_MESSAGE_OUT}"
        WORKING_DIRECTORY "${EVOLVIX_SOURCE_QUEST_PROTO_DIR}"
    )

endfunction()
#/////////////////////////////////////////////////////////////////////////////



#/////////////////////////////////////////////////////////////////////////////
##
#   This is where inconsistency between command line args is detected.
#   It is also used to set up global variables related to the command line args.
##
#/////////////////////////////////////////////////////////////////////////////
function(Process_Command_Line_Args)

    # Sort out the build type. Limit the choices to Debug or Release until other types are implemented.
    if(DEFINED CMAKE_BUILD_TYPE)
        string(TOUPPER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_UPPERCASE)
        if("${CMAKE_BUILD_TYPE_UPPERCASE}" STREQUAL "DEBUG")
            set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the build type: Debug, or Release")
        elseif("${CMAKE_BUILD_TYPE_UPPERCASE}" STREQUAL "RELEASE")
            set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the build type: Debug, or Release")
        else()
            set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the build type: Debug, or Release")
            message(WARNING "The value passed to CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE} was not recognized.  Debug used as default.")
        endif()
    else()
       set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the build type: Debug, or Release")
    endif()

    # Set user configurable options from the command line or GUI
    option(WithDocs     "Produce generated Devloper Documents"                                              OFF)
    option(DocsOnly     "Only produce developer documentation, then exit"                                   OFF)
    option(NoTests      "Turn off the unit and integration tests targets"                                   OFF)
        
    # Translate the shorter command line args into more readable variable names and save to cache
    set(PRODUCE_EVOLVIX_DOCUMENTATION      ${WithDocs}     CACHE INTERNAL "")
    set(PRODUCE_ONLY_EVOLVIX_DOCUMENTATION ${DocsOnly}     CACHE INTERNAL "")
    set(EVOLVIX_DONT_GENERATE_TEST_TARGETS ${NoTests}      CACHE INTERNAL "")

    # Set flags for finding external dependencies not included with the Evolvix package
    if(PRODUCE_ONLY_EVOLVIX_DOCUMENTATION OR PRODUCE_EVOLVIX_DOCUMENTATION)
        set(EVOLVIX_FIND_DOXYGEN TRUE CACHE INTERNAL "")
        set(EVOLVIX_FIND_PYTHON TRUE  CACHE INTERNAL "")        
    endif()

endfunction()
#/////////////////////////////////////////////////////////////////////////////



#/////////////////////////////////////////////////////////////////////////////
##
#   Look for any tools that we need but that are not included in the Evolvix project
##
#/////////////////////////////////////////////////////////////////////////////
macro(Find_System_Installed_External_Dependencies)

    if(EVOLVIX_FIND_DOXYGEN)
        find_package(Doxygen)
    endif()    

    if(EVOLVIX_FIND_PYTHON)
        find_package(PythonInterp)
    endif()
    
endmacro()
#/////////////////////////////////////////////////////////////////////////////



#/////////////////////////////////////////////////////////////////////////////
##
#   Takes list of files to find in a given path and returns true if they are all found
##
##  File_List -  the *variable name* of the variable containing the list of file names
##  File_Path -  the base path to search in as a string
##  Result_Var - the *name* of the variable to store the result in
##
#/////////////////////////////////////////////////////////////////////////////
function(Find_Files File_List File_Path Result_Var)
    
    foreach(item ${${File_List}})
        get_filename_component(File_Name ${item} NAME)
        find_file(File_Found
            ${File_Name}
            PATHS ${File_Path}
            NO_DEFAULT_PATH
            NO_CMAKE_ENVIRONMENT_PATH
            NO_CMAKE_PATH
            NO_SYSTEM_ENVIRONMENT_PATH
            NO_CMAKE_SYSTEM_PATH
        )
        if(NOT File_Found)
            set(${Result_Var} FALSE PARENT_SCOPE)
            return()
        endif()
    endforeach()

    set(${Result_Var} TRUE PARENT_SCOPE)

endfunction()
#/////////////////////////////////////////////////////////////////////////////



#/////////////////////////////////////////////////////////////////////////////
##
#   This sets the runtime-link type for MSVC
##
#/////////////////////////////////////////////////////////////////////////////
macro(configure_msvc_runtime_static)

	foreach(flag_var
		CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_DEBUG CMAKE_CXX_FLAGS_RELEASE
		CMAKE_CXX_FLAGS_MINSIZEREL CMAKE_CXX_FLAGS_RELWITHDEBINFO)
		if(${flag_var} MATCHES "/MD")
			string(REGEX REPLACE "/MD" "/MT" ${flag_var} "${${flag_var}}")
		endif()
	endforeach()
endmacro()


#/////////////////////////////////////////////////////////////////////////////
##
#   This function processes peripheral tasks, like producing documentation
##
#/////////////////////////////////////////////////////////////////////////////
macro(Process_Build_Independent_Command_Line_Args)

    # Handle producing documenation as necessary
    if(PRODUCE_ONLY_EVOLVIX_DOCUMENTATION OR PRODUCE_EVOLVIX_DOCUMENTATION)
        if(DOXYGEN_FOUND)
            Build_Evolvix_Developer_Docs()
            message("Documentation is in XXX.")
            if(PRODUCE_ONLY_EVOLVIX_DOCUMENTATION)
                set(EVOLVIX_EXIT_BEFORE_META_BUILD TRUE)
                message("Documentation only requested. The project will not be configured. Have fun developing Evolvix!")
            endif()
        else()
            message("Developer documentation was requested, but Doxygen was not found on this computer.")
            message(FATAL_ERROR "Doxygen is required to produce the Evolvix developer documentation.")
        endif()
    endif()

endmacro()







#/////////////////////////////////////////////////////////////////////////////
##
#   The following set of functions prints most of the properties for a given target.
#   It's useful for troubleshooting targets.
#
#   Usage: echo_targets( ${List_of_Targets_or_Single_Target_Name} )
#
#   Source: http://www.kitware.com/blog/home/post/390
##
#/////////////////////////////////////////////////////////////////////////////

function(echo_target_property tgt prop)

  # v for value, d for defined, s for set
  get_property(v TARGET ${tgt} PROPERTY ${prop})
  get_property(d TARGET ${tgt} PROPERTY ${prop} DEFINED)
  get_property(s TARGET ${tgt} PROPERTY ${prop} SET)

  # only produce output for values that are set

  if(s)
    message("tgt='${tgt}' prop='${prop}'")
    message("  value='${v}'")
    message("  defined='${d}'")
    message("  set='${s}'")
    message("")
  endif()

endfunction()

 

function(echo_target tgt)

  if(NOT TARGET ${tgt})
    message("There is no target named '${tgt}'")
    return()
  endif()

  set(props
DEBUG_OUTPUT_NAME
DEBUG_POSTFIX
RELEASE_OUTPUT_NAME
RELEASE_POSTFIX
ARCHIVE_OUTPUT_DIRECTORY
ARCHIVE_OUTPUT_DIRECTORY_DEBUG
ARCHIVE_OUTPUT_DIRECTORY_RELEASE
ARCHIVE_OUTPUT_NAME
ARCHIVE_OUTPUT_NAME_DEBUG
ARCHIVE_OUTPUT_NAME_RELEASE
AUTOMOC
AUTOMOC_MOC_OPTIONS
BUILD_WITH_INSTALL_RPATH
BUNDLE
BUNDLE_EXTENSION
COMPILE_DEFINITIONS
COMPILE_DEFINITIONS_DEBUG
COMPILE_DEFINITIONS_RELEASE
COMPILE_FLAGS
DEBUG_POSTFIX
RELEASE_POSTFIX
DEFINE_SYMBOL
ENABLE_EXPORTS
EXCLUDE_FROM_ALL
EchoString
FOLDER
FRAMEWORK
Fortran_FORMAT
Fortran_MODULE_DIRECTORY
GENERATOR_FILE_NAME
GNUtoMS
HAS_CXX
IMPLICIT_DEPENDS_INCLUDE_TRANSFORM
IMPORTED
IMPORTED_CONFIGURATIONS
IMPORTED_IMPLIB
IMPORTED_IMPLIB_DEBUG
IMPORTED_IMPLIB_RELEASE
IMPORTED_LINK_DEPENDENT_LIBRARIES
IMPORTED_LINK_DEPENDENT_LIBRARIES_DEBUG
IMPORTED_LINK_DEPENDENT_LIBRARIES_RELEASE
IMPORTED_LINK_INTERFACE_LANGUAGES
IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG
IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE
IMPORTED_LINK_INTERFACE_LIBRARIES
IMPORTED_LINK_INTERFACE_LIBRARIES_DEBUG
IMPORTED_LINK_INTERFACE_LIBRARIES_RELEASE
IMPORTED_LINK_INTERFACE_MULTIPLICITY
IMPORTED_LINK_INTERFACE_MULTIPLICITY_DEBUG
IMPORTED_LINK_INTERFACE_MULTIPLICITY_RELEASE
IMPORTED_LOCATION
IMPORTED_LOCATION_DEBUG
IMPORTED_LOCATION_RELEASE
IMPORTED_NO_SONAME
IMPORTED_NO_SONAME_DEBUG
IMPORTED_NO_SONAME_RELEASE
IMPORTED_SONAME
IMPORTED_SONAME_DEBUG
IMPORTED_SONAME_RELEASE
IMPORT_PREFIX
IMPORT_SUFFIX
INCLUDE_DIRECTORIES
INSTALL_NAME_DIR
INSTALL_RPATH
INSTALL_RPATH_USE_LINK_PATH
INTERPROCEDURAL_OPTIMIZATION
INTERPROCEDURAL_OPTIMIZATION_DEBUG
INTERPROCEDURAL_OPTIMIZATION_RELEASE
LABELS
LIBRARY_OUTPUT_DIRECTORY
LIBRARY_OUTPUT_DIRECTORY_DEBUG
LIBRARY_OUTPUT_DIRECTORY_RELEASE
LIBRARY_OUTPUT_NAME
LIBRARY_OUTPUT_NAME_DEBUG
LIBRARY_OUTPUT_NAME_RELEASE
LINKER_LANGUAGE
LINK_DEPENDS
LINK_FLAGS
LINK_FLAGS_DEBUG
LINK_FLAGS_RELEASE
LINK_INTERFACE_LIBRARIES
LINK_INTERFACE_LIBRARIES_DEBUG
LINK_INTERFACE_LIBRARIES_RELEASE
LINK_INTERFACE_MULTIPLICITY
LINK_INTERFACE_MULTIPLICITY_DEBUG
LINK_INTERFACE_MULTIPLICITY_RELEASE
LINK_SEARCH_END_STATIC
LINK_SEARCH_START_STATIC
LOCATION
LOCATION_DEBUG
LOCATION_RELEASE
MACOSX_BUNDLE
MACOSX_BUNDLE_INFO_PLIST
MACOSX_FRAMEWORK_INFO_PLIST
MAP_IMPORTED_CONFIG_DEBUG
MAP_IMPORTED_CONFIG_RELEASE
OSX_ARCHITECTURES
OSX_ARCHITECTURES_DEBUG
OSX_ARCHITECTURES_RELEASE
OUTPUT_NAME
OUTPUT_NAME_DEBUG
OUTPUT_NAME_RELEASE
POST_INSTALL_SCRIPT
PREFIX
PRE_INSTALL_SCRIPT
PRIVATE_HEADER
PROJECT_LABEL
PUBLIC_HEADER
RESOURCE
RULE_LAUNCH_COMPILE
RULE_LAUNCH_CUSTOM
RULE_LAUNCH_LINK
RUNTIME_OUTPUT_DIRECTORY
RUNTIME_OUTPUT_DIRECTORY_DEBUG
RUNTIME_OUTPUT_DIRECTORY_RELEASE
RUNTIME_OUTPUT_NAME
RUNTIME_OUTPUT_NAME_DEBUG
RUNTIME_OUTPUT_NAME_RELEASE
SKIP_BUILD_RPATH
SOURCES
SOVERSION
STATIC_LIBRARY_FLAGS
STATIC_LIBRARY_FLAGS_DEBUG
STATIC_LIBRARY_FLAGS_RELEASE
SUFFIX
TYPE
VERSION
VS_DOTNET_REFERENCES
VS_GLOBAL_WHATEVER
VS_GLOBAL_KEYWORD
VS_GLOBAL_PROJECT_TYPES
VS_KEYWORD
VS_SCC_AUXPATH
VS_SCC_LOCALPATH
VS_SCC_PROJECTNAME
VS_SCC_PROVIDER
VS_WINRT_EXTENSIONS
VS_WINRT_REFERENCES
WIN32_EXECUTABLE
XCODE_ATTRIBUTE_WHATEVER
)

  message("======================== ${tgt} ========================")
  foreach(p ${props})
    echo_target_property("${t}" "${p}")
  endforeach()
  message("")
endfunction()


function(echo_targets)
  set(tgts ${ARGV})
  foreach(t ${tgts})
    echo_target("${t}")
  endforeach()
endfunction()


