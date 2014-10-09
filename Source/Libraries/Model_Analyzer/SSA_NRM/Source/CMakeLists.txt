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

if(${CMAKE_SOURCE_DIR} EQUAL ${CMAKE_CURRENT_LIST_DIR})
    include("${CMAKE_SOURCE_DIR}/../../../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()

Set_Up_External_Project_muparser()

set(TCMalloc_D_lib ${CMAKE_CURRENT_SOURCE_DIR}/Packages/gperftools/2.2.1/x64/Debug/libtcmalloc_minimal-debug.lib)
if(NOT EXISTS ${TCMalloc_D_lib})
    message("The tcmalloc debug library was not found.  You need to build it manually to use it.")
    set(TCMalloc_D_lib)
endif()

set(TCMalloc_lib ${CMAKE_CURRENT_SOURCE_DIR}/Packages/gperftools/2.2.1/x64/Release/libtcmalloc_minimal.lib)
if(NOT EXISTS ${TCMalloc_lib})
    message("The tcmalloc release library was not found.  You need to build it manually to use it.")
    set(TCMalloc_lib)
endif()

set(Model_Analyzer_Header "${EVOLVIX_HEADER_DIR}/Model_Analyzer/model_analyzer.hpp")
set(Types_Header "${EVOLVIX_HEADER_DIR}/types.hpp")
set(nCr_Header "${EVOLVIX_HEADER_DIR}/Tool/nCr.hpp")
set(RNG_Header "${EVOLVIX_HEADER_DIR}/Tool/random_number_generator.hpp")
set(Propensity_Function_Utils_Header "${EVOLVIX_HEADER_DIR}/Tool/propensity_function_utils.hpp")
file(GLOB SSA_NRM_Headers "${EVOLVIX_HEADER_DIR}/Model_Analyzer/SSA_NRM/*.hpp")

file(GLOB SSA_NRM_CPP_Files
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${EVOLVIX_SOURCE_LIB_DIR}/Tool/random_number_generator.cpp"
    "${EVOLVIX_SOURCE_LIB_DIR}/Tool/propensity_function_utils.cpp")

#Construct the library
add_library(SSA_NRM_Lib STATIC
    ${Model_Analyzer_Header}
    ${Types_Header}
    ${nCr_Header}
    ${RNG_Header}
    ${Propensity_Function_Utils_Header}
    ${SSA_NRM_Headers}  
    ${SSA_NRM_CPP_Files}
)

include_directories(${TIMESERIES_OBSERVER_0_1_0_INCLUDE_DIR})

add_dependencies(SSA_NRM_Lib muparser Internal_Rep_Lib TSM_Lib)

target_link_libraries(SSA_NRM_Lib
    Internal_Rep_Lib
    TSM_Lib
    Logger_Lib
    debug     "${MUPARSER_D_LIB}"
    optimized "${MUPARSER_LIB}"
    debug     "${TCMalloc_D_lib}"
    optimized "${TCMalloc_lib}"
)


