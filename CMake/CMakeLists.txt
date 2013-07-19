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
# This should be set prior to including the evolvix_config_file
PROJECT(Evolvix)
SET(APPLICATION_NAME ${PROJECT_NAME})

INCLUDE(CTest)
#INCLUDE(CMakeParseArguments)

# Now bring in all the global project variables
# This needs to be set relative to the initially called listsfile since the root path isn't set yet.
# The full project root path will be handled in the following file.
INCLUDE("${CMAKE_SOURCE_DIR}/Evolvix_Global_Config.cmake")


FIND_PACKAGE(Protobuf REQUIRED)
FIND_PACKAGE(Boost COMPONENTS Unit_Test Filesystem System REQUIRED)
FIND_PACKAGE(muParser REQUIRED)
FIND_PACKAGE(IDAS REQUIRED)
FIND_PACKAGE(gmock_and_gtest REQUIRED)

# Include the most commonly used header directories
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include/google")
include_directories("${EVOLVIX_BUILD_INTREP_DIR}/Protobuf") # ToDo : This should be removed and hidden behind the internal representation


#######################
##
#  Add shared libraries
##

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Tool/Lex_Cast" "${EVOLVIX_BUILD_TOOL_DIR}/Lex_Cast")
add_subdirectory("${EVOLVIX_SOURCE_PARSER_DIR}/Source"     "${EVOLVIX_BUILD_PARSER_DIR}/lib")

add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Input/Source"       "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Input")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Output/Source"      "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Output")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Transformer/Source" "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Transformer")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Protobuf"                     "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Source" "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/lib")

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/lib")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Source" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/lib")


#######################
##
#  Add Executables
##

add_subdirectory("${EVOLVIX_SOURCE_WORKER_DIR}/Source" "${EVOLVIX_BUILD_WORKER_DIR}")

add_subdirectory("${EVOLVIX_SOURCE_COORDINATOR_DIR}/Source" "${EVOLVIX_BUILD_COORDINATOR_DIR}")


#######################
##
#  Add test executables
##

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Parser/Test"       "${EVOLVIX_BUILD_LIB_DIR}/Parser" )
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep/Test" "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep" )

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Test" "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Test")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test")
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Test" "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/Test")

add_subdirectory("${EVOLVIX_SOURCE_WORKER_DIR}/Test" "${EVOLVIX_BUILD_WORKER_DIR}/Test")












