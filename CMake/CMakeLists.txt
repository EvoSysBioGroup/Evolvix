#
#  @file  CMakeLists.txt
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

# Bring in all the global project variables
# This needs to be set relative to the initially called listsfile since the root path isn't set yet.
# The full project root path will be handled in the following file.
include("${CMAKE_SOURCE_DIR}/Evolvix_Global_Config.cmake")
include(Evolvix_Utilities)

include(CMakeDependentOption)
include(CMakeParseArguments)

# Check for consistency and sanity with command line parameters and prep for next steps.
Process_Command_Line_Args()

# Not all external dependencies are included in the Evolvix repository.
# Find the necessary external dependencies
Find_System_Installed_External_Dependencies()

# Process any of the build-independent functions requested on the command line
# This includes cleaning and producing documentation
Process_Build_Independent_Command_Line_Args()

# There are valid conditions where we want to exit before actually producing generator files.  Test for that before continuing.
if(EVOLVIX_EXIT_BEFORE_META_BUILD)
    return()
endif()

# Set the project name.
project(Evolvix)

#I think CMAKE_CXX_COMPILER_ID is not set until after the project is declared
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
set(COMPILER "msvc")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    set(COMPILER "gcc")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
    set(COMPILER "clang")
else()
    message(FATAL_ERROR "Unsupported compiler. Supported compilers: msvc, gcc, clang.")
endif()

if(${COMPILER} STREQUAL "msvc")
    # Set warnings high so we tend towards better coding practices
    set(EVOLVIX_CMAKE_CXX_FLAGS      "${CMAKE_CXX_FLAGS} /Wall /Wp64"     CACHE INTERNAL "")
    set(EVOLVIX_CMAKE_CXX_FLAGS_DEPS "${CMAKE_CXX_FLAGS} /Wp64"           CACHE INTERNAL "")
else()
    # Set warnings high so we tend towards better coding practices
    set(EVOLVIX_CMAKE_CXX_FLAGS      "${CMAKE_CXX_FLAGS} -O0 -Wall -pedantic" CACHE INTERNAL "")
    set(EVOLVIX_CMAKE_CXX_FLAGS_DEPS  ${CMAKE_CXX_FLAGS}                  CACHE INTERNAL "")
endif()

set(APPLICATION_NAME ${PROJECT_NAME})

include(CTest)
include(Evolvix_External_Dependencies)

# Do whatever needs to be done specifically for Visual Studio
if("${COMPILER}" STREQUAL "msvc")
	# Workaround for gtest and gmock with C++11 on Windows
	add_definitions(-D_VARIADIC_MAX=10)
elseif(CMAKE_GENERATOR STREQUAL Xcode AND "${COMPILER}" STREQUAL "clang")
	# Hack to get Xcode to recognize this is a C++11 project.
	set(CMAKE_XCODE_ATTRIBUTE_GCC_VERSION "com.apple.compilers.llvm.clang.1_0")
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11")
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++")
elseif("${COMPILER}" STREQUAL "gcc")
    set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -std=c++11)
else()
    message(FATAL_ERROR "Should not reach this line")
endif()

if(UNIX AND NOT APPLE) #if Linux
    find_package(Threads REQUIRED) #need to link this to anything that uses BOOST_LOG_LIB
    check_library_exists(rt clock_gettime "time.h" HAVE_CLOCK_GETTIME)
    if(NOT HAVE_CLOCK_GETTIME)
        message(FATAL_ERROR "Could not find clock_gettime in the library rt.")
    endif()
endif()

# Set warnings high so we tend towards better coding practices
# set(CMAKE_CXX_FLAGS ${EVOLVIX_CMAKE_CXX_FLAGS})

add_definitions(-DBOOST_CHRONO_HEADER_ONLY)

# Include the most commonly used header directories
# ToDo : This should be removed. Evolvix headers should be moved to build
include_directories("${EVOLVIX_SOURCE_DIR}")


# Set up all the external projects included in the Evolvix repository
Build_All_Evolvix_External_Dependencies()

#######################
##
#  Add Evolvix shared libraries to the build system
##

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Tool/Lex_Cast" "${EVOLVIX_BUILD_TOOL_DIR}/Lex_Cast")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Source"     "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep")
add_subdirectory("${EVOLVIX_SOURCE_PARSER_DIR}"            "${EVOLVIX_BUILD_PARSER_DIR}/lib")
add_subdirectory("${EVOLVIX_SOURCE_LOGGER_DIR}/Source"     "${EVOLVIX_BUILD_LOGGER_DIR}/lib")


#######################
##
#  Add executables of the Evolvix project to the build system
##

add_subdirectory("${EVOLVIX_SOURCE_WORKERS_DIR}/Source"	"${EVOLVIX_BUILD_WORKERS_DIR}")
add_subdirectory("${EVOLVIX_SOURCE_COORDINATOR_DIR}"   	"${EVOLVIX_BUILD_COORDINATOR_DIR}")


#######################
##
#  Add additional targets
##

Add_Evolvix_Clean_CMake_Target()
Add_Evolvix_Clean_All_Target()


#######################
##
#  Add test executables unless directed not to by the user
##

if(NOT EVOLVIX_DONT_GENERATE_TEST_TARGETS)
    if(UNIX AND NOT APPLE)
        find_package(Threads) #need this for gtest
    endif()

    add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Parser/Test"       "${EVOLVIX_BUILD_LIB_DIR}/Parser" )
    #add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep/Test" "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Test" )
    
    #add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Test" "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Test")
    
    add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test" 
        "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test")
    
    add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Test"
        "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/Test")
        
    add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/CFD/Test"
        "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/CFD/Test")
        
    add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Tool/Test"
        "${EVOLVIX_BUILD_LIB_DIR}/Tool/Test")

    add_subdirectory("${EVOLVIX_SOURCE_LOGGER_DIR}/Test"
        "${EVOLVIX_BUILD_LOGGER_DIR}/Test")
    
    add_subdirectory("${EVOLVIX_SOURCE_WORKERS_DIR}/Test"
        "${EVOLVIX_BUILD_WORKERS_DIR}/Test")
        

endif()
