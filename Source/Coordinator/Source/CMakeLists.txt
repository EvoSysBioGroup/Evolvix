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
    include(${CMAKE_SOURCE_DIR}/../../../CMake/Evolvix_Global_Config.cmake)
    include(Evolvix_External_Dependencies)
    include(${EVOLVIX_CMAKE_UTILITY_PATH}/Evolvix_Utilities)
    
    include_directories(${EVOLVIX_SOURCE_DIR})
    include_directories(${EVOLVIX_BUILD_DEPS_DIR}/include)
endif()

Set_Up_External_Project_boost()

project(Coordinator)

#####
#Include all the dependency packages
include_directories(${EVOLVIX_HEADER_ANTLR_DIR})

# include ANTLR output
include_directories (${EVOLVIX_BUILD_PARSER_DIR}) 

## add headers below to make CMake add headers to projects.
# define set of sources
file(GLOB Evolvix_Coordinator_Sources
    "${EVOLVIX_SOURCE_COORDINATOR_SOURCE_DIR}/*.cpp"
)
file(GLOB Evolvix_Coordinator_Headers
    "${EVOLVIX_HEADER_DIR}/Coordinator.hpp"
    "${EVOLVIX_HEADER_DIR}/Coordinator/*.hpp"
)

# Construct library
add_library(Coordinator STATIC 
    ${Evolvix_Coordinator_Sources}
    ${Evolvix_Coordinator_Headers}
)

# Link the Coordinator to its various libraries (that link to other libraries...). 
target_link_libraries (Coordinator

#   Last working version was 0_2_0  (as of 2016-10-11)
#    Evolvix_Parser_0_2_0
#    Evolvix_IntRep_0_2_0

#   The latest parser (as of 2016-10-11)
    Evolvix_Parser_0_6_0
    Evolvix_IntRep_0_6_0
    Logger_Lib
    Lex_Cast_Lib
    BOOST_FILESYSTEM_LIB
    BOOST_SYSTEM_LIB
    BOOST_LOG_LIB
)

# Copy over the files necessary for testing after the test binary is built
add_custom_command(
        TARGET Coordinator
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/scripts"
            "$<TARGET_FILE_DIR:Coordinator>/Scripts"
)

install(TARGETS Coordinator EXPORT ${EXPORT_NAME}
  LIBRARY DESTINATION "${PACKAGE_LIB_DIR}"
  ARCHIVE DESTINATION "${PACKAGE_LIB_DIR}"
  RUNTIME DESTINATION "${PACKAGE_BIN_DIR}"
  INCLUDES DESTINATION "${PACKAGE_INCLUDE_DIR}"
  COMPONENT             ${COMPONENT_NAME}
  OPTIONAL
)




