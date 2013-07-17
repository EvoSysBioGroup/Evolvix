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
project(Evolvix)
SET(APPLICATION_NAME ${PROJECT_NAME})

# Now bring in all the global project variables
# This needs to be set relative to the initially called listsfile since the root path isn't set yet.
# The full project root path will be handled in the following file.
INCLUDE("${CMAKE_SOURCE_DIR}/Evolvix_Global_Config.cmake")


find_package(Protobuf REQUIRED)
find_package(Boost COMPONENTS Unit_Test Filesystem System REQUIRED)
find_package(muParser REQUIRED)
find_package(IDAS REQUIRED)

# Include the most commonly used header directories
include_directories("${EVOLVIX_SOURCE_DIR}")
include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
include_directories("${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf") # ToDo : This should be removed and hidden behind the internal representation


# Add the lex cast utility
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Tool/Lex_Cast" "${EVOLVIX_BUILD_TOOL_DIR}/Lex_Cast/bin")


# The Internal Representation
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Input/Source"       "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Input")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Output/Source"      "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Output")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Interface_Transformer/Source" "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Transformer")
add_subdirectory("${EVOLVIX_SOURCE_INTREP_DIR}/Protobuf"                     "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf")


# The Parser library
add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Parser/Tests" "${EVOLVIX_BUILD_LIB_DIR}/Parser" )

add_subdirectory("${EVOLVIX_SOURCE_WORKER_DIR}/Test" "${EVOLVIX_BUILD_WORKER_DIR}")
add_subdirectory("${EVOLVIX_SOURCE_COORDINATOR_DIR}" "${EVOLVIX_BUILD_COORDINATOR_DIR}")


INCLUDE(CTest)

ADD_TEST(Internal_Rep_Tests     Internal_Rep_Tests)

ADD_TEST(Parser_Tests           Parser_Tests)

ADD_TEST(TSM_Test               TSM_Test)

ADD_TEST(SSA_SDM_Tests          SSA_SDM_Tests)
ADD_TEST(Worker_Tests_SSA_SDM   Worker_Tests_SSA_SDM)

ADD_TEST(DAE_IDAS_Dense_Tests   DAE_IDAS_Dense_Tests)
ADD_TEST(Worker_Tests_DAE_IDAS  Worker_Tests_DAE_IDAS)




