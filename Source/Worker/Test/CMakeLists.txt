#///
#///  @file  CMakeLists.txt
#///
#///  Licensing of this file is governed by the Evolvix Contributors License Agreement
#///  as described at http://evolvix.org/intro/legal
#///
#///  The license chosen for this file is the BSD-3-Clause
#///  ( http://opensource.org/licenses/BSD-3-Clause ):
#///
#///  Copyright (c) 7/11/13  Authors and contributors as listed in the corresponding
#///                code repository of this file and associated organizations if applicable.
#///                All rights reserved.
#////////////////////////////////////////////////////////////////////////////////
#///  Redistribution and use in source and binary forms, with or without modification,
#///  are permitted provided that the following conditions are met:
#///   - Redistributions of source code must retain the above copyright notice,
#///     this list of conditions and the following disclaimer.
#///   - Redistributions in binary form must reproduce the above copyright notice,
#///     this list of conditions and the following disclaimer in the documentation
#///     and/or other materials provided with the distribution.
#///   - Neither the names of authors nor the names of their organizations nor
#///     the names of other contributors to the project may be used to endorse or promote
#///     products derived from this software without specific prior written permission.
#///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
#///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
#///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
#///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
#///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
#///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
#///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
#///  OF THE POSSIBILITY OF SUCH DAMAGE.
#////////////////////////////////////////////////////////////////////////////////
#///  @todo      <#ToDo_here#>
#///  @bug       <#ToDo_here#>
#////////////////////////////////////////////////////////////////////////////////
#///  @brief     <#ToDo_brief_description#>
#///  @details   <#ToDo_detailed_description#>
#////////////////////////////////////////////////////////////////////////////////

# Set the project name.
PROJECT(Workers)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/")

add_subdirectory("${EVOLVIX_SOURCE_WORKER_DIR}/Source" "${EVOLVIX_BUILD_WORKER_DIR}/lib")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/bin/DAE_IDAS_Dense_Tests")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Test" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/bin/SSA_SDM_Tests")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Source" "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/bin/TSM_Lib")


#Include project header dir
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf/")

include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")

add_executable(Worker_Tests_SSA_SDM  "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Worker_Test.cpp")
add_executable(Worker_Tests_DAE_IDAS "${CMAKE_CURRENT_SOURCE_DIR}/DAE_IDAS_Dense_Worker_Test.cpp")

add_executable(Worker_SSA_SDM  "${CMAKE_CURRENT_SOURCE_DIR}/../Source/Worker_main.cpp")
add_executable(Worker_DAE_IDAS "${CMAKE_CURRENT_SOURCE_DIR}/../Source/Worker_main.cpp")

SET(Common_Worker_Components 
	Worker_Lib
	SSA_SDM_Lib
	DAE_IDAS_Dense_Lib
	Evolvix_Protobuf_Lib
	TSM_Lib
	Interface_Output_Lib
	"${MUPARSER_LIB}"
	"${PROTOBUF_LIBS}"
)

target_link_libraries(Worker_Tests_SSA_SDM
    ${Common_Worker_Components}
	${BOOST_UNIT_TEST_LIB})

target_link_libraries(Worker_Tests_DAE_IDAS 
    ${Common_Worker_Components}
	${BOOST_UNIT_TEST_LIB})
    
target_link_libraries(Worker_SSA_SDM 
    ${Common_Worker_Components}
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

target_link_libraries(Worker_DAE_IDAS 
    ${Common_Worker_Components}
	${BOOST_FILESYSTEM_LIB}
	${BOOST_SYSTEM_LIB}
)

