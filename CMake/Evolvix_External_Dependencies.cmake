#
#  @file  Evolvix_External_Dependencies.cmake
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
set(EVOLVIX_HEADER_ANTLR_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/ANTLR_Cpp_Library/include")

# boost 
set(EVOLVIX_SOURCE_BOOST_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost_1_52_0")

# muparser 
set(EVOLVIX_SOURCE_MUPARSER_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3")

# Protocol Buffers
set(EVOLVIX_SOURCE_PROTOBUF_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/ProtocolBuffers")

# sundials
set(EVOLVIX_SOURCE_SUNDIALS_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials")
set(EVOLVIX_BUILD_SUNDIALS_DIR "${EVOLVIX_BUILD_DEPS_DIR}/cmake/sundials")
    # IDAS
set(EVOLVIX_SOURCE_IDAS_DIR "${EVOLVIX_SOURCE_SUNDIALS_DIR}/idas-1.1.0")
set(EVOLVIX_BUILD_IDAS_DIR "${EVOLVIX_BUILD_SUNDIALS_DIR}/idas")

# gmock
set(EVOLVIX_SOURCE_GMOCK_DIR "${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.6.0")
set(EVOLVIX_BUILD_GMOCK_DIR "${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock")

# gtest
set(EVOLVIX_SOURCE_GTEST_DIR "${EVOLVIX_SOURCE_GMOCK_DIR}/gtest")
set(EVOLVIX_BUILD_GTEST_DIR "${EVOLVIX_BUILD_GMOCK_DIR}/gtest")


function(Build_boost)

endfunction()



function(Set_Up_External_Project_gmock)

    file(COPY "${EVOLVIX_SOURCE_GMOCK_DIR}/include/gmock" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")
    file(COPY "${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")

    set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_GMOCK_DIR}")
    
    ExternalProject_Add(gmock
        SOURCE_DIR "${EVOLVIX_SOURCE_GMOCK_DIR}"
        BINARY_DIR "${EVOLVIX_BUILD_GMOCK_DIR}"
        CMAKE_ARGS -DCMAKE_LIBRARY_OUTPUT_DIRECTORY:PATH="${EVOLVIX_BUILD_DEPS_DIR}/lib"
        INSTALL_COMMAND ""
    )
    
    # Tell the rest of the project where to find the libs
    set(GMOCK_LIB      "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gmock${CMAKE_STATIC_LIBRARY_SUFFIX}"      CACHE INTERNAL "")
    set(GMOCK_MAIN_LIB "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX}" CACHE INTERNAL "")
    set(GTEST_LIB      "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"      CACHE INTERNAL "")
    set(GTEST_MAIN_LIB "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" CACHE INTERNAL "")
        
    # Copy the libs into the dependencies lib dir
    ADD_CUSTOM_COMMAND(
        TARGET gmock
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GMOCK_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gmock${CMAKE_STATIC_LIBRARY_SUFFIX}"      "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GMOCK_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX}" "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GTEST_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"      "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GTEST_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
    )

endfunction()


function(Set_Up_External_Project_gtest)

    FILE(COPY "${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include/google")

    set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_GTEST_DIR}")
    
    ExternalProject_Add(gtest
        SOURCE_DIR "${EVOLVIX_SOURCE_GTEST_DIR}"
        BINARY_DIR "${EVOLVIX_BUILD_GTEST_DIR}"
        CMAKE_ARGS -DCMAKE_LIBRARY_OUTPUT_DIRECTORY:PATH="${EVOLVIX_BUILD_DEPS_DIR}/lib"
        INSTALL_COMMAND ""
    )
    
    # ToDo : Do this in a more cross-platform way
    set(GTEST_LIB      "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"      CACHE INTERNAL "")
    set(GTEST_MAIN_LIB "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" CACHE INTERNAL "")

    # Copy the libs into the dependencies lib dir
    ADD_CUSTOM_COMMAND(
        TARGET gtest
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GTEST_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"      "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_GTEST_DIR}/Debug/${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
    )

endfunction()



function(Install_protocol_buffers)

endfunction()



function(Install_muparser)

endfunction()



function(Set_Up_External_Project_IDAS)

    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/idas"     DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/nvector"  DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    FILE(COPY "${EVOLVIX_SOURCE_IDAS_DIR}/include/sundials" DESTINATION "${EVOLVIX_BUILD_DEPS_DIR}/include")
    
    set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_IDAS_DIR}")
        
    ExternalProject_Add(sundials_IDAS
        SOURCE_DIR "${EVOLVIX_SOURCE_IDAS_DIR}"
        BINARY_DIR "${EVOLVIX_BUILD_IDAS_DIR}"
        INSTALL_COMMAND ""
    )
    
    # ToDo : Do this in a more cross-platform way
    set(SUNDIALS_IDAS_LIB    "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}"       CACHE INTERNAL "")
    set(SUNDIALS_NVECSER_LIB "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX}" CACHE INTERNAL "")
    
    # Copy the libs into the dependencies lib dir
    ADD_CUSTOM_COMMAND(
        TARGET sundials_IDAS
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_IDAS_DIR}/src/idas/Debug/${CMAKE_FIND_LIBRARY_PREFIXES}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}"           "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_IDAS_DIR}/src/nvec_ser/Debug/${CMAKE_FIND_LIBRARY_PREFIXES}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX}" "${EVOLVIX_BUILD_DEPS_DIR}/lib/"
        COMMAND ${CMAKE_COMMAND} -E copy ARGS "${EVOLVIX_BUILD_IDAS_DIR}/include/sundials/sundials_config.h" "${EVOLVIX_BUILD_DEPS_DIR}/include/sundials/"
    )
    
endfunction()



function(Install_graphviz)

endfunction()


