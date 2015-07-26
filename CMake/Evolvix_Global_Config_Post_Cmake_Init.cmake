#
#  @file  Evolvix_Global_Config_Post_Cmake_Init.cmake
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

#########
#########
#
# System specific configuration
#
#########
cmake_policy(SET CMP0054 NEW)
#CMAKE_CXX_COMPILER_ID is not set until after the project is declared
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
	set(EVOLVIX_COMPILER "msvc"                                           CACHE INTERNAL "")
	configure_msvc_runtime_static()
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    set(EVOLVIX_COMPILER "gcc"                                            CACHE INTERNAL "")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang" OR "${CMAKE_CXX_COMPILER_ID}" STREQUAL "AppleClang")
    set(EVOLVIX_COMPILER "clang"                                          CACHE INTERNAL "")
else()
    message(FATAL_ERROR "Unsupported compiler: \"${CMAKE_CXX_COMPILER_ID}\". Supported compilers: msvc, gcc, clang.")
endif()

# Do whatever needs to be done specifically for Visual Studio
if("${EVOLVIX_COMPILER}" STREQUAL "msvc")

    # Flags for improved build times and run performance
    set(CMAKE_CXX_FLAGS         "${CMAKE_CXX_FLAGS} /MP" CACHE INTERNAL "")
    set(CMAKE_CXX_FLAGS_Release "${CMAKE_CXX_FLAGS_Release} /MP /Qpar /Gm- /GL /LTCG /favor:INTEL64 /Gw" CACHE INTERNAL "")

    # Write a file that will use the above commands to their fullest if msbuild is used
    if(DEFINED CMAKE_VS_MSBUILD_COMMAND)
        file(WRITE "${CMAKE_BINARY_DIR}/msbuild.cmake"
            "execute_process(COMMAND \"${CMAKE_VS_MSBUILD_COMMAND}\" Evolvix.sln /p:Configuration=Release /m:8 /target:ALL_BUILD)"
        )
    endif()
    
	# Workaround for gtest and gmock with C++11 on Windows
	add_definitions(-D_VARIADIC_MAX=10)
    

elseif(CMAKE_GENERATOR STREQUAL Xcode AND "${EVOLVIX_COMPILER}" STREQUAL "clang")
	# Hack to get Xcode to recognize this is a C++11 project.
	set(CMAKE_XCODE_ATTRIBUTE_GCC_VERSION "com.apple.compilers.llvm.clang.1_0")
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11")
	set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++")
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fvisibility=hidden -fvisibility-inlines-hidden")
elseif("${EVOLVIX_COMPILER}" STREQUAL "clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -stdlib=libc++")
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fvisibility=hidden -fvisibility-inlines-hidden")
elseif("${EVOLVIX_COMPILER}" STREQUAL "gcc")
    set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -std=c++11)
    set(CMAKE_EXE_LINKER_FLAGS "-static-libgcc -static-libstdc++")
else()
    message(FATAL_ERROR "Unknown generator detected: ${CMAKE_GENERATOR} or bad compiler: ${EVOLVIX_COMPILER}")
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



# The CMAKE_SIZEOF_VOID_P and CMAKE_SYSTEM_... variables are not set until after project is declared
# ToDo: Support real cross-compiling. This is a hack since I can't find an easy way to do this in Cmake (according to several forum posts, there is no easy solution)
#       To do it right will take some time to develop and configure. We don't need it right now anyway.

# Get the hosts address size for use later in dtermining how to build
#       This actually looks at the host OS's pointer size during the build to determine the address size, not the target OS.
math(EXPR EVOLVIX_TARGET_ADDRESS_MODEL '8*${CMAKE_SIZEOF_VOID_P}')
if(${EVOLVIX_TARGET_ADDRESS_MODEL} EQUAL 32 OR ${EVOLVIX_TARGET_ADDRESS_MODEL} EQUAL 64)
    set(EVOLVIX_TARGET_ADDRESS_MODEL ${EVOLVIX_TARGET_ADDRESS_MODEL} CACHE INTERNAL "")
else()
    message(FATAL_ERROR "Non-standard address size: ${EVOLVIX_TARGET_ADDRESS_MODEL}")
endif()

# Now try to get the processor type
if("${CMAKE_SYSTEM_PROCESSOR}" MATCHES "AMD64" OR "${CMAKE_SYSTEM_PROCESSOR}" MATCHES "x86_64")
    set(EVOLVIX_TARGET_SYSTEM_ARCHITECTURE  AMD64   CACHE INTERNAL "")
elseif("${CMAKE_SYSTEM_PROCESSOR}" MATCHES "i[3-6]86" OR "${CMAKE_SYSTEM_PROCESSOR}" MATCHES "x86")
    set(EVOLVIX_TARGET_SYSTEM_ARCHITECTURE  x86   CACHE INTERNAL "")
elseif("${CMAKE_SYSTEM_PROCESSOR}" MATCHES "ia64")
    set(EVOLVIX_TARGET_SYSTEM_ARCHITECTURE  ia64  CACHE INTERNAL "")
else()
    message(FATAL_ERROR "Unknown architecture: \"${CMAKE_SYSTEM_PROCESSOR}\" detected in Cmake/Evolvix_Global_Config_Post_Cmake_Init.cmake.")
endif()
