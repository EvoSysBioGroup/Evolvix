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

Set_Up_External_Project_boost()

# Set the project name
project(Workers)

#Construct the library
add_library(Worker_Lib STATIC
    "${EVOLVIX_VERSION_FILE}" 
	"${EVOLVIX_HEADER_DIR}/Workers/Worker.hpp"
	"${EVOLVIX_HEADER_DIR}/Workers/Worker_Exception.hpp"
	"${EVOLVIX_HEADER_DIR}/Workers/Model_Change.hpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/Worker.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/Model_Change.cpp"
)
	
add_dependencies(Worker_Lib
	boost
	Internal_Rep_Lib
	EVOLVIX_VERSION_HEADER
)

target_link_libraries(Worker_Lib
                      Internal_Rep_Lib
                      Logger_Lib
                      debug ${BOOST_FILESYSTEM_LIB_D}
                      debug ${BOOST_SYSTEM_LIB_D}
                      debug ${BOOST_LOG_LIB_D}
                      debug ${BOOST_THREAD_LIB_D}
                      debug ${BOOST_LOG_SETUP_LIB_D}
                      debug ${BOOST_CHRONO_LIB_D}
                      debug ${BOOST_DATE_TIME_LIB_D}
                      debug ${BOOST_PROGRAM_OPTIONS_LIB_D}
                      optimized ${BOOST_FILESYSTEM_LIB}
                      optimized ${BOOST_SYSTEM_LIB}
                      optimized ${BOOST_LOG_LIB}
                      optimized ${BOOST_THREAD_LIB}
                      optimized ${BOOST_LOG_SETUP_LIB}
                      optimized ${BOOST_CHRONO_LIB}
                      optimized ${BOOST_DATE_TIME_LIB}
                      optimized ${BOOST_PROGRAM_OPTIONS_LIB}
)

if(UNIX AND NOT APPLE) #if Linux
   target_link_libraries(Worker_Lib rt) #already checked that rt exists
endif()
        
#######################
##
#  TSM
##
add_subdirectory(	"${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Source"
					"${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager/lib"
)

#######################
##
#  DAE_IDAS
##
project(Worker_DAE_IDAS_Dense)

add_subdirectory(	"${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Source"              
					"${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/lib"
)

add_executable(Worker_DAE_IDAS_Dense 
    "${EVOLVIX_HEADER_DIR}/Workers/Worker_DAE_IDAS_Dense.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Worker_DAE_IDAS_Dense.cpp"
)

target_link_libraries(Worker_DAE_IDAS_Dense
	Worker_Lib
	DAE_IDAS_Dense_Lib
)

#######################
##
#  SSA_SDM
##

project(Worker_SSA_SDM)

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Source"
                 "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM/lib"
)

add_executable(Worker_SSA_SDM
    "${EVOLVIX_HEADER_DIR}/Workers/Worker_SSA_SDM.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Worker_SSA_SDM.cpp"
)

target_link_libraries(Worker_SSA_SDM
    Worker_Lib
    SSA_SDM_Lib
)

#######################
##
#  SSA_NRM
##

project(Worker_SSA_NRM)

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_NRM/Source"
                 "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_NRM/lib"
)

add_executable(Worker_SSA_NRM
    "${EVOLVIX_HEADER_DIR}/Workers/Worker_SSA_NRM.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Worker_SSA_NRM.cpp"
)

target_link_libraries(Worker_SSA_NRM
    Worker_Lib
    SSA_NRM_Lib
)

#######################
##
#  CFD
##

project(Worker_CFD)

add_subdirectory("${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/CFD/Source"
                 "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/CFD/lib"
)

add_executable(Worker_CFD
    "${EVOLVIX_HEADER_DIR}/Workers/Worker_CFD.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Worker_CFD.cpp"
)

target_link_libraries(Worker_CFD
    Worker_Lib
    TSM_Lib
    CFD_Lib
)




