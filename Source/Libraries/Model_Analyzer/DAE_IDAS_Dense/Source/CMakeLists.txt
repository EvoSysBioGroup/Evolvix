#
#  @file  CMakeLists.txt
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

if(${CMAKE_SOURCE_DIR} EQUAL ${CMAKE_CURRENT_LIST_DIR})
    include("${CMAKE_SOURCE_DIR}/../../../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(${EVOLVIX_CMAKE_UTILITY_PATH}/Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()

Set_Up_External_Project_IDAS()
Set_Up_External_Project_muparser()

set(Model_Analyzer_Header "${EVOLVIX_HEADER_DIR}/Model_Analyzer/Model_Analyzer.hpp")
set(nCr_Header "${EVOLVIX_HEADER_DIR}/Tool/nCr.hpp")
file(GLOB DAE_IDAS_Dense_Headers "${EVOLVIX_HEADER_DIR}/Model_Analyzer/DAE_IDAS_Dense/*.hpp")
set(transformer_Header "${EVOLVIX_HEADER_DIR}/Tool/transformer.hpp")
file(GLOB DAE_IDAS_Dense_CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

#Construct the library
add_library(DAE_IDAS_Dense_Lib STATIC
    ${Model_Analyzer_Header} 
	${DAE_IDAS_Dense_Headers} 
	${transformer_Header}
    ${nCr_Header}
	${DAE_IDAS_Dense_CPP_FILES}
)
	
add_dependencies(DAE_IDAS_Dense_Lib muparser idas)

include_directories(${TIMESERIES_OBSERVER_0_1_0_INCLUDE_DIR})
	
target_link_libraries(DAE_IDAS_Dense_Lib
    Logger_Lib
	debug       "${SUNDIALS_IDAS_D_LIB}"
    debug       "${SUNDIALS_NVECSER_D_LIB}"
	debug       "${MUPARSER_D_LIB}"
	optimized   "${MUPARSER_LIB}"
	optimized   "${SUNDIALS_IDAS_LIB}"
    optimized   "${SUNDIALS_NVECSER_LIB}"
)

