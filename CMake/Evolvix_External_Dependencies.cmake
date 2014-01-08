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
set(EVOLVIX_SOURCE_ANTLR_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR                    CACHE INTERNAL "")
set(EVOLVIX_HEADER_ANTLR_DIR ${EVOLVIX_SOURCE_ANTLR_DIR}/ANTLR_Cpp_Library/include    CACHE INTERNAL "")
set(ANTLR_JAR_FILE           ${EVOLVIX_SOURCE_ANTLR_DIR}/antlr3-latest-version.jar    CACHE INTERNAL "")

# boost
set(EVOLVIX_BOOST_MAJOR_VERSION "1"                                                     CACHE INTERNAL "")
set(EVOLVIX_BOOST_MINOR_VERSION "54"                                                    CACHE INTERNAL "")
set(EVOLVIX_BOOST_PATCH_VERSION "0"                                                     CACHE INTERNAL "")

set(EVOLVIX_SOURCE_BOOST_DIR      ${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost           CACHE INTERNAL "")
set(EVOLVIX_SOURCE_BOOST_DIR      ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MAJOR_VERSION} CACHE INTERNAL "")
set(EVOLVIX_SOURCE_BOOST_DIR      ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MINOR_VERSION} CACHE INTERNAL "")
set(EVOLVIX_SOURCE_BOOST_DIR      ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_PATCH_VERSION} CACHE INTERNAL "")
set(EVOLVIX_BUILD_BOOST_DIR       ${EVOLVIX_BUILD_DEPS_DIR}/cmake/boost                 CACHE INTERNAL "")

# muparser 
set(EVOLVIX_SOURCE_MUPARSER_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3  CACHE INTERNAL "")
set(EVOLVIX_BUILD_MUPARSER_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muparser                  CACHE INTERNAL "")

# Protocol Buffers
set(EVOLVIX_SOURCE_PROTOBUF_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/protobuf-2.5.0 CACHE INTERNAL "")
set(EVOLVIX_BUILD_PROTOBUF_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/protobuf              CACHE INTERNAL "")

# sundials
set(EVOLVIX_SOURCE_SUNDIALS_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials              CACHE INTERNAL "")
set(EVOLVIX_BUILD_SUNDIALS_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/sundials              CACHE INTERNAL "")
    # IDAS
set(EVOLVIX_SOURCE_IDAS_DIR ${EVOLVIX_SOURCE_SUNDIALS_DIR}/idas-1.1.0                 CACHE INTERNAL "")
set(EVOLVIX_BUILD_IDAS_DIR  ${EVOLVIX_BUILD_SUNDIALS_DIR}/idas                        CACHE INTERNAL "")

# gmock
set(EVOLVIX_SOURCE_GMOCK_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.7.0       CACHE INTERNAL "")
set(EVOLVIX_BUILD_GMOCK_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock                    CACHE INTERNAL "")

# gtest
set(EVOLVIX_SOURCE_GTEST_DIR ${EVOLVIX_SOURCE_GMOCK_DIR}/gtest                        CACHE INTERNAL "")
set(EVOLVIX_BUILD_GTEST_DIR  ${EVOLVIX_BUILD_GMOCK_DIR}/gtest                         CACHE INTERNAL "")


if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
	set(COMPILER "msvc")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
	set(COMPILER "gcc")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
	set(COMPILER "clang")
else()
	message(FATAL_ERROR "Unsupported compiler. Supported compilers: msvc, gcc, clang.")
endif()


function(Build_All_Evolvix_External_Dependencies)
    Set_Up_External_Project_boost()
    Set_Up_External_Project_gmock()
    Set_Up_External_Project_protocol_buffers()
    Set_Up_External_Project_muparser()
    Set_Up_External_Project_IDAS()
#    Set_Up_External_Project_graphviz()
endfunction()


function(Set_Up_External_Project_boost)
#TODO add logic for switching between debug and release versions of boost
    if(BOOST_TARGET_EXISTS)    
		return()	
    endif()
 
	set(Visual_Studio FALSE)            
    if("${COMPILER}" STREQUAL "msvc")
    	set(Visual_Studio TRUE)
        message(STATUS "boost is not current supported for msvc")
        return()
    elseif("${COMPILER}" STREQUAL "gcc")
        set(boost_Bootstrap_Cmd "${EVOLVIX_SOURCE_BOOST_DIR}/bootstrap.sh" )   
        set(boost_b2_Cmd ./b2 toolset=gcc cxxflags=-std=c++11)
    elseif("${COMPILER}" STREQUAL "clang")
        set(boost_Bootstrap_Cmd "${EVOLVIX_SOURCE_BOOST_DIR}/bootstrap.sh" )
        set(boost_b2_Cmd ./b2 toolset=clang -std=c++11\ -stdlib=libc++ linkflags=-stdlib=libc++)
		set(boost_b2_Cmd "${boost_b2_Cmd}" cxxflags=-arch\ x86_64\ -fvisibility=hidden\ -fvisibility-inlines-hidden\ -ftemplate-depth=256) 
    else()
    	message(FATAL_ERROR "Should not reach this line.")
    endif()
    
#	if (Visual_Studio)
#		add_custom_target(boost)
#		# ToDo : Put some of these here for each library (or just fix this so it works and we don't need to import libraries...):
#		#    add_library(name STATIC IMPORTED)
#		#    set_property(TARGET name PROPERTY IMPORTED_LOCATION ${path}/libname.lib)
#		#
#		set(boost_Lib_Suffix "vc110-mt-gd-${EVOLVIX_BOOST_MAJOR_VERSION}_${EVOLVIX_BOOST_MINOR_VERSION}.lib") 
#		set(BOOST_FILESYSTEM_LIB "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_filesystem-${boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_SYSTEM_LIB     "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_system-${boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_LOG_LIB        "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_log-${boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_LOG_SETUP_LIB  "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_log_setup-${boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_THREAD_LIB     "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_thread-${boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_DATE_TIME_LIB  "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_date_time-{boost_Lib_Suffix}" CACHE INTERNAL "")
#		set(BOOST_PROG_OPTS_LIB  "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_program_options-${boost_Lib_Suffix}" CACHE INTERNAL "")
#	else()
    set_directory_properties(PROPERTIES EP_PREFIX ${EVOLVIX_BUILD_BOOST_DIR})
    
    set(boost_b2_Cmd ${boost_b2_Cmd}
        architecture=x86
        address-model=64
        --prefix=${EVOLVIX_BUILD_DEPS_DIR}
        link=static
        variant=debug
        --build-dir=${EVOLVIX_BUILD_DEPS_DIR}/boost
    )
    
    ExternalProject_Add(boost
	    SOURCE_DIR ${EVOLVIX_SOURCE_BOOST_DIR}
	    CONFIGURE_COMMAND ${boost_Bootstrap_Cmd}
	    BUILD_COMMAND ${boost_b2_Cmd} #BUILD_COMMAND runs in SOURCE_DIR
        BUILD_IN_SOURCE 1
	    INSTALL_COMMAND ${boost_b2_Cmd} install
	    LOG_CONFIGURE 1
	    LOG_BUILD 1
	    LOG_INSTALL 1
    )
	
	set(boost_Lib_Prefix "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}")
	set(BOOST_FILESYSTEM_LIB  "${boost_Lib_Prefix}boost_filesystem${CMAKE_STATIC_LIBRARY_SUFFIX}"      CACHE INTERNAL "")
	set(BOOST_SYSTEM_LIB      "${boost_Lib_Prefix}boost_system${CMAKE_STATIC_LIBRARY_SUFFIX}"          CACHE INTERNAL "")
	set(BOOST_LOG_LIB         "${boost_Lib_Prefix}boost_log${CMAKE_STATIC_LIBRARY_SUFFIX}"             CACHE INTERNAL "")
	set(BOOST_THREAD_LIB      "${boost_Lib_Prefix}boost_thread${CMAKE_STATIC_LIBRARY_SUFFIX}"          CACHE INTERNAL "")
	set(BOOST_CHRONO_LIB      "${boost_Lib_Prefix}boost_chrono${CMAKE_STATIC_LIBRARY_SUFFIX}"          CACHE INTERNAL "")
	set(BOOST_DATE_TIME_LIB   "${boost_Lib_Prefix}boost_date_time${CMAKE_STATIC_LIBRARY_SUFFIX}"       CACHE INTERNAL "")
	set(BOOST_PROG_OPTS_LIB   "${boost_Lib_Prefix}boost_program_options${CMAKE_STATIC_LIBRARY_SUFFIX}" CACHE INTERNAL "")

	set(boost_Version "${EVOLVIX_BOOST_MAJOR_VERSION}_${EVOLVIX_BOOST_MINOR_VERSION}")
 	add_custom_command(
		TARGET boost
		POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_BUILD_DEPS_DIR}/include/boost-${boost_Version}/boost ${EVOLVIX_BUILD_DEPS_DIR}/include/boost
		COMMAND ${CMAKE_COMMAND} -E remove_directory ${EVOLVIX_BUILD_DEPS_DIR}/include/boost-${boost_Version}
	)
	#endif()
    
	set(BOOST_TARGET_EXISTS TRUE CACHE INTERNAL "")
endfunction()


function(Set_Up_External_Project_gmock)
    if(GMOCK_TARGET_EXISTS)
 		return()
	endif()

	if("${COMPILER}" STREQUAL "msvc")
		message(STATUS "gmock is not currently supported for MSVC")
        return()
		#add_custom_target(gmock)
	elseif("${COMPILER}" STREQUAL "gcc")
		set(COMPILER_FLAGS "-DCMAKE_CXX_FLAGS=-std=c++11")
    elseif("${COMPILER}" STREQUAL "clang")
        set(COMPILER_FLAGS "-DCMAKE_CXX_FLAGS=-std=c++11 -stdlib=libc++" "CPPFLAGS=-DGTEST_USE_OWN_TR1_TUPLE")
	else()
		message(FATAL_ERROR "Should not reach this line")
	endif()
		   
	set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_GMOCK_DIR}")
	
	externalproject_add(gmock
		SOURCE_DIR ${EVOLVIX_SOURCE_GMOCK_DIR}
		BINARY_DIR ${EVOLVIX_BUILD_GMOCK_DIR}

		# CPPFLAGS overcomes the tuple errors when building C++11 with version 1.7
		CMAKE_ARGS "${COMPILER_FLAGS}"
		LOG_BUILD 1    
		INSTALL_COMMAND ""
	)

	#Copy the libs into the dependencies lib dir
	set(Copy_Cmd_Prefix_gmock "${EVOLVIX_BUILD_GMOCK_DIR}/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}")
    set(Copy_Cmd_Prefix_gtest "${EVOLVIX_BUILD_GTEST_DIR}/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}")

	add_custom_command(
		TARGET gmock
		POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/include
		COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/lib
		
		COMMAND ${CMAKE_COMMAND} -E copy "${Copy_Cmd_Prefix_gmock}gmock${CMAKE_STATIC_LIBRARY_SUFFIX}"       ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		COMMAND ${CMAKE_COMMAND} -E copy "${Copy_Cmd_Prefix_gmock}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX}"  ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		COMMAND ${CMAKE_COMMAND} -E copy "${Copy_Cmd_Prefix_gtest}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"       ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		COMMAND ${CMAKE_COMMAND} -E copy  "${Copy_Cmd_Prefix_gtest}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" ${EVOLVIX_BUILD_DEPS_DIR}/lib/

		COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_GMOCK_DIR}/include/gmock ${EVOLVIX_BUILD_DEPS_DIR}/include/gmock
		COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest ${EVOLVIX_BUILD_DEPS_DIR}/include/gtest
	)

	# Tell the rest of the project where to find the libs
	set(GMOCK_LIB      ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gmock${CMAKE_STATIC_LIBRARY_SUFFIX}      CACHE INTERNAL "")
	set(GMOCK_MAIN_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
	set(GTEST_LIB      ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}      CACHE INTERNAL "")
	set(GTEST_MAIN_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
		
	set(GMOCK_TARGET_EXISTS TRUE CACHE INTERNAL "")
endfunction()


function(Set_Up_External_Project_protocol_buffers)
    if(PROTOBUF_TARGET_EXISTS)
        return()
    endif()

    set(protobuf_CONFIGURE_COMMAND ${EVOLVIX_SOURCE_PROTOBUF_DIR}/configure --prefix=${EVOLVIX_BUILD_DEPS_DIR} --disable-shared)

    if("${COMPILER}" STREQUAL "msvc")
		message(STATUS "protocol buffers is not currently supported for MSVC")
        return()
		#add_custom_target(protobuf)
		#set(PROTOBUF_LITE_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf-lite${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
		#set(PROTOBUF_LIB      ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf${CMAKE_STATIC_LIBRARY_SUFFIX}      CACHE INTERNAL "")
		#set(PROTOC_LIB        ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotoc${CMAKE_STATIC_LIBRARY_SUFFIX}        CACHE INTERNAL "")        
		#set(PROTOC_BIN        ${EVOLVIX_BUILD_DEPS_DIR}/bin/protoc.exe      CACHE INTERNAL "")        
	elseif("${COMPILER}" STREQUAL "gcc")
		set(protobuf_Config_Cmd ${protobuf_CONFIGURE_COMMAND} "CXX=g++" "CXXFLAGS=-std=c++11")
    elseif("${COMPILER}" STREQUAL "clang")
        set(protobuf_Config_Cmd ${protobuf_CONFIGURE_COMMAND} "CXX=clang++" "CXXFLAGS=-std=c++11 -stdlib=libc++")
	else()
		message(FATAL_ERROR "Should not reach this line")
	endif()

	set_directory_properties(PROPERTIES EP_PREFIX ${EVOLVIX_BUILD_PROTOBUF_DIR})

	ExternalProject_Add(protobuf
		SOURCE_DIR ${EVOLVIX_SOURCE_PROTOBUF_DIR}
		BINARY_DIR ${EVOLVIX_BUILD_PROTOBUF_DIR}
		CONFIGURE_COMMAND ${protobuf_CONFIGURE_COMMAND}
	)

	set(PROTOBUF_LITE_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}protobuf-lite${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
	set(PROTOBUF_LIB      ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}protobuf${CMAKE_STATIC_LIBRARY_SUFFIX}      CACHE INTERNAL "")
	set(PROTOC_LIB        ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}protoc${CMAKE_STATIC_LIBRARY_SUFFIX}        CACHE INTERNAL "")        
	set(PROTOC_BIN        ${EVOLVIX_BUILD_DEPS_DIR}/bin/protoc      CACHE INTERNAL "")        
    set(PROTOBUF_TARGET_EXISTS TRUE CACHE INTERNAL "")
endfunction()



function(Set_Up_External_Project_muparser)
    if(MUPARSER_TARGET_EXISTS)
        return()
    endif()  
   
    set(muParser_Config_Cmd ${EVOLVIX_SOURCE_MUPARSER_DIR}/configure --enable-debug=yes --enable-shared=no --enable-samples=no)
    if("${COMPILER}" STREQUAL "msvc")
		message(STATUS "muparser is not currently supported for MSVC")
        return()     
        #add_custom_target(muparser) 
	elseif("${COMPILER}" STREQUAL "gcc")
		set(muParser_Config_Cmd ${muParser_Config_Cmd} CXX=g++ "CXXFLAGS=-std=c++11")
    elseif("${COMPILER}" STREQUAL "clang")
        set(muParser_Config_Cmd ${muParser_Config_Cmd} CXX=clang++ CXXFLAGS=-std=c++11 -stdlib=libc++)
	else()
		message(FATAL_ERROR "Should not reach this line")
	endif()
    set_directory_properties(PROPERTIES EP_PREFIX ${EVOLVIX_BUILD_MUPARSER_DIR}) 
    set(muParser_Config_Cmd ${muParser_Config_Cmd} --prefix=${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser --enable-shared=no --enable-samples=no)
	        
	ExternalProject_Add(muparser
		SOURCE_DIR ${EVOLVIX_SOURCE_MUPARSER_DIR}
		BINARY_DIR ${EVOLVIX_BUILD_MUPARSER_DIR}
		CONFIGURE_COMMAND ${muParser_Config_Cmd}
	)

	set(MUPARSER_LIB_NAME ${CMAKE_STATIC_LIBRARY_PREFIX}muparserd${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(MUPARSER_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${MUPARSER_LIB_NAME} CACHE INTERNAL "")
    set(MUPARSER_TARGET_EXISTS TRUE CACHE INTERNAL "")
			
	# Copy the libs into the dependencies lib dir
	ADD_CUSTOM_COMMAND(
		TARGET muparser
		POST_BUILD

		COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/include
		COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/lib

		COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser/include ${EVOLVIX_BUILD_DEPS_DIR}/include/muParser
		COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser/lib/${MUPARSER_LIB_NAME} ${EVOLVIX_BUILD_DEPS_DIR}/lib
	)	
endfunction()


function(Set_Up_External_Project_IDAS)
    if(IDAS_TARGET_EXISTS)
        return()
    endif()

    if("${COMPILER}" STREQUAL "msvc")
		message(STATUS "idas is not currently supported for MSVC")
        return()     
    endif()
        
    set_directory_properties(PROPERTIES EP_PREFIX ${EVOLVIX_BUILD_IDAS_DIR})
        
    ExternalProject_Add(sundials_IDAS
        SOURCE_DIR ${EVOLVIX_SOURCE_IDAS_DIR}
        BINARY_DIR ${EVOLVIX_BUILD_IDAS_DIR}
        LOG_BUILD 1    
        INSTALL_COMMAND ""
    )
    
    # Copy the libs into the dependencies lib dir
    ADD_CUSTOM_COMMAND(
        TARGET sundials_IDAS
        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/include
        COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/lib

        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/idas      ${EVOLVIX_BUILD_DEPS_DIR}/include/idas
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/nvector   ${EVOLVIX_BUILD_DEPS_DIR}/include/nvector
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/sundials  ${EVOLVIX_BUILD_DEPS_DIR}/include/sundials

        COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/src/idas/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}           ${EVOLVIX_BUILD_DEPS_DIR}/lib/
        COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/src/nvec_ser/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX} ${EVOLVIX_BUILD_DEPS_DIR}/lib/
        COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/include/sundials/sundials_config.h ${EVOLVIX_BUILD_DEPS_DIR}/include/sundials/
    )

    # Tell the rest of the project where to find the libs
    set(SUNDIALS_IDAS_LIB    ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}       CACHE INTERNAL "")
    set(SUNDIALS_NVECSER_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
    set(IDAS_TARGET_EXISTS TRUE CACHE INTERNAL "")        
endfunction()


#function(Set_Up_External_Project_graphviz)

#    if(NOT GRAPHVIZ_TARGET_EXISTS)    
#    
#        message("External Dependency install code for Graphviz is not ready for use.")
#                        
#    endif()

#endfunction()
