#
#  @file  Evolvix_Dependencies.cmake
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

include(ExternalProject)


#########
#########
#
# Dependencies paths
#
#########

# ANTLR (ToDo : At some point the files here should get copied into Build/Dependencies/include
SET(EVOLVIX_HEADER_ANTLR_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/ANTLR_Cpp_Library/include")

# boost 
SET(EVOLVIX_SOURCE_BOOST_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost_1_52_0")

# muparser 
SET(EVOLVIX_SOURCE_MUPARSER_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3")

# Protocol Buffers
SET(EVOLVIX_SOURCE_PROTOBUF_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ProtocolBuffers")

# sundials IDAS
SET(EVOLVIX_SOURCE_IDAS_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials/idas-1.1.0")

# gtest
SET(EVOLVIX_SOURCE_GTEST_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gtest-1.6.0")

# gmock
SET(EVOLVIX_SOURCE_GMOCK_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.6.0")



function(Build_boost)

endfunction()



function(Add_gmock)

    file(COPY "${EVOLVIX_SOURCE_GMOCK_DIR}/include/gmock"       DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")
    file(COPY "${EVOLVIX_SOURCE_GMOCK_DIR}/gtest/include/gtest" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")

    set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_DEPS_DIR}/cmake")
    
    set(LIBRARY_OUTPUT_DIRECTORY "${EVOLVIX_BUILD_DEPS_DIR}/lib")
    
    ExternalProject_Add(gmock
        SOURCE_DIR "${EVOLVIX_SOURCE_GMOCK_DIR}"
        BINARY_DIR "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock"
#        CMAKE_ARGS  -DCMAKE_ARCHIVE_OUTPUT_DIRECTORY:PATH="${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock"
#                    -DCMAKE_INSTALL_PREFIX:PATH="${EVOLVIX_BUILD_DEPS_DIR}"

        INSTALL_COMMAND ""
    )
    
    set(GMOCK_LIB      "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock/Debug/libgmock.a"            CACHE INTERNAL "")
    set(GMOCK_MAIN_LIB "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock/Debug/libgmock.a"            CACHE INTERNAL "")
    set(GTEST_LIB      "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock/gtest/Debug/libgtest.a"      CACHE INTERNAL "")
    set(GTEST_MAIN_LIB "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock/gtest/Debug/libgtest_main.a" CACHE INTERNAL "")

endfunction()


function(Install_gtest)
    FILE(COPY "${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")
    add_subdirectory("${EVOLVIX_SOURCE_GTEST_DIR}" "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gtest")
endfunction()



function(Install_protocol_buffers)

endfunction()



function(Install_muparser)

endfunction()



function(Install_IDAS)
    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/idas"     DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/nvector"  DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/sundials" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    add_subdirectory("${EVOLVIX_SOURCE_IDAS_DIR}" "${EVOLVIX_BUILD_DEPS_DIR}/cmake/idas")
    FILE(COPY "${EVOLVIX_BUILD_DEPS_DIR}/cmake/idas/include/sundials/sundials_config.h" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/sundials")
endfunction()



function(Install_graphviz)

endfunction()


