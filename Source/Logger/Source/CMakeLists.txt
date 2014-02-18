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

add_library(Logger_Lib
                "${CMAKE_CURRENT_SOURCE_DIR}/Logger.cpp"
                "${CMAKE_CURRENT_SOURCE_DIR}/Record.cpp"
                "${EVOLVIX_HEADER_DIR}/Logger.hpp"
                "${EVOLVIX_HEADER_DIR}/Record.hpp"
)

add_dependencies(Logger_Lib boost)

target_link_libraries(Logger_Lib
                        debug ${BOOST_SYSTEM_LIB_D}
                        debug ${BOOST_LOG_LIB_D}
                        debug ${BOOST_FILESYSTEM_LIB_D} #need to go after BOOST_LOG_LIB
                        debug ${BOOST_THREAD_LIB_D} #need to go after BOOST_LOG_LIB
                        debug ${BOOST_DATE_TIME_LIB_D}
                        debug ${BOOST_LOG_SETUP_LIB_D}
                        optimized ${BOOST_SYSTEM_LIB}
                        optimized ${BOOST_LOG_LIB}
                        optimized ${BOOST_FILESYSTEM_LIB} #need to go after BOOST_LOG_LIB
                        optimized ${BOOST_THREAD_LIB} #need to go after BOOST_LOG_LIB
                        optimized ${BOOST_DATE_TIME_LIB}
                        optimized ${BOOST_LOG_SETUP_LIB}
)

if(UNIX AND NOT APPLE) #if Linux
    target_link_libraries(Logger_Lib ${CMAKE_THREAD_LIBS_INIT} rt)
endif()


