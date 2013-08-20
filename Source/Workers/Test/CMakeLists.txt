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
    include("${CMAKE_SOURCE_DIR}/../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()

Set_Up_External_Project_gmock()
Set_Up_External_Project_gtest()

set(Common_Worker_Test_Libs
    ${BOOST_FILESYSTEM_LIB}
    ${BOOST_SYSTEM_LIB}
    ${GMOCK_LIB}
    ${GTEST_MAIN_LIB}
    ${GTEST_LIB}
)

#######################
##
#  SSA_SDM
##

add_executable(Worker_SSA_SDM_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Worker_SSA_SDM_Tests.cpp")

target_link_libraries(Worker_SSA_SDM_Tests ${Common_Worker_Test_Libs})

add_dependencies(Worker_SSA_SDM_Tests gmock Worker_SSA_SDM)
add_test(Worker_SSA_SDM_Tests Worker_SSA_SDM_Tests)

add_custom_command(
        TARGET Worker_SSA_SDM_Tests
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/SSA_SDM_Quest_Files"
            "${EVOLVIX_BUILD_WORKERS_DIR}/Test/${CMAKE_CFG_INTDIR}/SSA_SDM_Quest_Files"
)

add_custom_command(
        TARGET Worker_SSA_SDM_Tests
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy
            "${EVOLVIX_BUILD_WORKERS_DIR}/${CMAKE_CFG_INTDIR}/Worker_SSA_SDM"
            "${EVOLVIX_BUILD_WORKERS_DIR}/Test/${CMAKE_CFG_INTDIR}/Worker_SSA_SDM"
)

#######################
##
#  DAE_IDAS
##
add_executable(Worker_DAE_IDAS_Tests "${CMAKE_CURRENT_SOURCE_DIR}/Worker_DAE_IDAS_Dense_Tests.cpp")
add_dependencies(Worker_DAE_IDAS_Tests gmock Worker_Lib DAE_IDAS_Dense_Lib)
add_test(Worker_DAE_IDAS_Tests Worker_DAE_IDAS_Tests)
target_link_libraries(Worker_DAE_IDAS_Tests
                      ${Common_Worker_Test_Libs}
                      DAE_IDAS_Dense_Lib)

