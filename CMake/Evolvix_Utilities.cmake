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
#   Build Targets - Non-code related build targets
##
#/////////////////////////////////////////////////////////////////////////////

macro(Add_Evolvix_Clean_CMake_Target)
    if(NOT TARGET Evolvix_Clean_CMake)
        add_custom_target(Evolvix_Clean_CMake
            COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/cmake_install.cmake"
            COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/CMakeCache.txt"
            COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/CTestTestfile.cmake"
            COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/DartConfiguration.tcl"
            COMMAND ${CMAKE_COMMAND} -E remove -f        "${EVOLVIX_BUILD_ROOT_DIR}/Makefile"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}/CMakeFiles"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}/CMakeScripts"
        )
    endif()
endmacro()

macro(Add_Evolvix_Clean_All_Target)
    if(NOT TARGET Evolvix_Clean_All)
        add_custom_target(Evolvix_Clean_All
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${EVOLVIX_BUILD_ROOT_DIR}"
        )
    endif()
endmacro()

#/////////////////////////////////////////////////////////////////////////////


#/////////////////////////////////////////////////////////////////////////////
##
#   Function to remove Evolvix related build files prior to meta-building the project
#   
#   Files and directories are added manually as necessary
##
#/////////////////////////////////////////////////////////////////////////////
function(Clean_Evolvix_Build_Components)
    message("Cleaning the Evolvix Build directory and CMake files")
    file(REMOVE "${EVOLVIX_BUILD_ROOT_DIR}/cmake_install.cmake")
    file(REMOVE "${EVOLVIX_BUILD_ROOT_DIR}/CTestTestfile.cmake")
    file(REMOVE "${EVOLVIX_BUILD_ROOT_DIR}/DartConfiguration.tcl")
    file(REMOVE "${EVOLVIX_BUILD_ROOT_DIR}/Makefile")

    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DIR}")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DOCUMENTATION_DIR}")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_ROOT_DIR}/Testing")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_ROOT_DIR}/Evolvix.xcodeproj")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_ROOT_DIR}/CMakeFiles")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_ROOT_DIR}/CMakeScripts")

    file(REMOVE "${EVOLVIX_BUILD_ROOT_DIR}/CMakeCache.txt")
    
    # We just blew out the cache, so we need to set our global variables again
    include("${CMAKE_SOURCE_DIR}/Evolvix_Global_Config.cmake")
    
endfunction()
#/////////////////////////////////////////////////////////////////////////////


#/////////////////////////////////////////////////////////////////////////////
##
#   Function to delete all of the external dependency related build files
#
#   All of the external dependency build files should be in the Evolvix/Build/Dependencies folder
##
#/////////////////////////////////////////////////////////////////////////////
function(Clean_Evolvix_Dependencies_Dir)
    message("Cleaning the Evolvix Dependencies directory")
    file(REMOVE_RECURSE "${EVOLVIX_BUILD_DEPS_DIR}")
endfunction()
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

    # Set user configurable options from the command line or GUI
    option(WithDocs     "Produce generated Devloper Documents"                                              OFF)
    option(DocsOnly     "Only produce developer documentation, then exit"                                   OFF)
    option(CleanEvolvix "Clean the Evolvix build directory before meta-building the project"                ON)
    option(CleanDeps    "Clean the external dependencies build folder before meta-building the project"     OFF)
    option(NoTests      "Turn off the unit and integration tests targets"                                   OFF)
    
    # Handle cleaning requests here since it wipes out the cache files
    # We need to do this so we can save variables again to the cache
    if(CleanEvolvix AND NOT WIN32)
        Clean_Evolvix_Build_Components()
    endif()

    if(CleanDeps)
        Clean_Evolvix_Dependencies_Dir()
    endif()
    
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



