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

set(Evolvix_Build_Scripts_Path      ${EVOLVIX_BUILD_DEPS_DIR}/cmake/Build_Scripts)

#########
#########
#
# Dependencies paths
#
#########

# ANTLR (ToDo : At some point the files here should get copied into Build/Dependencies/include
set(Evolvix_Source_ANTLR_Dir        ${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR)
set(Evolvix_Header_ANTLR_Dir        ${Evolvix_Source_ANTLR_Dir}/ANTLR_Cpp_Library/include)
set(ANTLR_Jar_File                  ${Evolvix_Source_ANTLR_Dir}/antlr3-latest-version.jar)
set(Evolvix_Build_ANTLR_In_Script   ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_ANTLR.cmake.in)
set(Evolvix_Build_ANTLR_Out_Script  ${Evolvix_Build_Scripts_Path}/Build_ANTLR.cmake)

# boost
set(EVOLVIX_BOOST_MAJOR_VERSION "1")
set(EVOLVIX_BOOST_MINOR_VERSION "55")
set(EVOLVIX_BOOST_PATCH_VERSION "0")

set(EVOLVIX_SOURCE_BOOST_DIR        ${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost)
set(EVOLVIX_SOURCE_BOOST_DIR        ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MAJOR_VERSION})
set(EVOLVIX_SOURCE_BOOST_DIR        ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MINOR_VERSION})
set(EVOLVIX_SOURCE_BOOST_DIR        ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_PATCH_VERSION})
set(Evolvix_Build_boost_In_Script   ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_Boost.cmake.in)
set(Evolvix_Build_boost_Out_Script  ${Evolvix_Build_Scripts_Path}/Build_Boost.cmake)
set(EVOLVIX_BUILD_BOOST_DIR         ${EVOLVIX_BUILD_DEPS_BUILD_DIR})

# muparser 
set(EVOLVIX_SOURCE_MUPARSER_DIR     ${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3)
set(EVOLVIX_BUILD_MUPARSER_SCRIPT   ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/Build_muParser.cmake)
set(EVOLVIX_BUILD_MUPARSER_DIR      ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muparser)

# Protocol Buffers
set(EVOLVIX_SOURCE_PROTOBUF_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/protobuf-2.5.0)
set(EVOLVIX_BUILD_PROTOBUF_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/protobuf)

# sundials
set(EVOLVIX_SOURCE_SUNDIALS_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials)
set(EVOLVIX_BUILD_SUNDIALS_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/sundials)
    # IDAS
set(EVOLVIX_SOURCE_IDAS_DIR ${EVOLVIX_SOURCE_SUNDIALS_DIR}/idas-1.1.0)
set(EVOLVIX_BUILD_IDAS_DIR  ${EVOLVIX_BUILD_SUNDIALS_DIR}/idas)

# gmock
set(EVOLVIX_SOURCE_GMOCK_DIR ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.7.0)
set(EVOLVIX_BUILD_GMOCK_DIR  ${EVOLVIX_BUILD_DEPS_DIR}/cmake/gmock)

# gtest
set(EVOLVIX_SOURCE_GTEST_DIR ${EVOLVIX_SOURCE_GMOCK_DIR}/gtest)
set(EVOLVIX_BUILD_GTEST_DIR  ${EVOLVIX_BUILD_GMOCK_DIR}/gtest)


function(Build_All_Evolvix_External_Dependencies)
    Set_Up_External_Project_ANTLR()
    Set_Up_External_Project_boost()
    Set_Up_External_Project_gmock()
    Set_Up_External_Project_protocol_buffers()
    Set_Up_External_Project_muparser()
    Set_Up_External_Project_IDAS()
#    Set_Up_External_Project_graphviz()
endfunction()


function(Set_Up_External_Project_ANTLR)

    if(ANTLR_TARGET_EXISTS)    
		return()	
    endif()

    configure_file(
        ${Evolvix_Build_ANTLR_In_Script}
        ${Evolvix_Build_ANTLR_Out_Script}
        @ONLY
    )
    
    add_custom_target(ANTLR
        COMMAND ${CMAKE_COMMAND} -P "${Evolvix_Build_ANTLR_Out_Script}"
    )

	set(ANTLR_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()

function(Set_Up_External_Project_boost)
#TODO add logic for switching between debug and release versions of boost
    if(BOOST_TARGET_EXISTS)    
		return()	
    endif()
 
	set(Visual_Studio FALSE)
    # ToDo: Change boost lib names so 32 and 64 it lib names don't conflict
    
    set(Evolvix_boost_libs
        filesystem
        system
        log
        log_setup
        thread
        chrono
        date_time
        program_options
        regex
    )

    set(boost_Version "${EVOLVIX_BOOST_MAJOR_VERSION}_${EVOLVIX_BOOST_MINOR_VERSION}")

    if(${EVOLVIX_COMPILER} STREQUAL msvc)
	    set(boost_Lib_Prefix    "${EVOLVIX_BUILD_DEPS_DIR}/lib/lib")

        if(MSVC10)
            set(boost_msvc_version vc100)
        elseif(MSVC11)
            set(boost_msvc_version vc110)
        elseif(MSVC12)
            set(boost_msvc_version vc120)
        endif()
		set(boost_Lib_Suffix    ${boost_Version}${CMAKE_STATIC_LIBRARY_SUFFIX}) 
		set(boost_Lib_Suffix_D  -${boost_msvc_version}-mt-sgd-${boost_Lib_Suffix}) 
		set(boost_Lib_Suffix    -${boost_msvc_version}-mt-s-${boost_Lib_Suffix}) 
    else()
	    set(boost_Lib_Prefix    "${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}")
		set(boost_Lib_Suffix_D  ${CMAKE_STATIC_LIBRARY_SUFFIX})
		set(boost_Lib_Suffix    ${CMAKE_STATIC_LIBRARY_SUFFIX})
    endif()

    set(BOOST_DEBUG_LIBS)
    set(BOOST_RELEASE_LIBS)

    foreach(boost_lib ${Evolvix_boost_libs})
        set(BOOST_VAR BOOST_${boost_lib}_LIB)
        string(TOUPPER ${BOOST_VAR} BOOST_VAR)

        set(${BOOST_VAR}_D "${boost_Lib_Prefix}boost_${boost_lib}${boost_Lib_Suffix_D}"     CACHE INTERNAL "")
        set(${BOOST_VAR}   "${boost_Lib_Prefix}boost_${boost_lib}${boost_Lib_Suffix}"       CACHE INTERNAL "")

        list(APPEND BOOST_DEBUG_LIBS   ${${BOOST_VAR}_D})
        list(APPEND BOOST_RELEASE_LIBS ${${BOOST_VAR}})
    endforeach()

    configure_file(
        ${Evolvix_Build_boost_In_Script}
        ${Evolvix_Build_boost_Out_Script}
        @ONLY
    )
    
    add_custom_target(boost
        COMMAND ${CMAKE_COMMAND} -DBUILD_TYPE:STRING=${CMAKE_CFG_INTDIR} -P "${Evolvix_Build_boost_Out_Script}"
    )

	set(BOOST_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()


function(Set_Up_External_Project_gmock)
    if(GMOCK_TARGET_EXISTS)
 		return()
	endif()

	if(${EVOLVIX_COMPILER} STREQUAL msvc)
    	set(Visual_Studio TRUE)
		message(STATUS "Building gmock and gtest from source is not currently supported for MSVC")
		message(STATUS "Put the gmock and gtest libs and header files into Evolvix/Build/Dependencies prior to building the project. Contact the Evolvix team for support if necessary.")
		add_custom_target(gmock)
	elseif(${EVOLVIX_COMPILER} STREQUAL gcc)
		set(Gmock_Compiler_Flags "-DCMAKE_CXX_FLAGS=-std=c++11")
    elseif(${EVOLVIX_COMPILER} STREQUAL clang)
        set(Gmock_Compiler_Flags "-DCMAKE_CXX_FLAGS=-std=c++11 -stdlib=libc++" "CPPFLAGS=-DGTEST_USE_OWN_TR1_TUPLE")
	else()
        message(FATAL_ERROR "Add a new elseif block for your compiler in the Cmake/Evolvix_External_Dependencies.cmake script so that gmock builds correctly using your build tool of choice.")
	endif()
	
    if(NOT Visual_Studio)
	    set_directory_properties(PROPERTIES EP_PREFIX "${EVOLVIX_BUILD_GMOCK_DIR}")
	
	    externalproject_add(gmock
		    SOURCE_DIR ${EVOLVIX_SOURCE_GMOCK_DIR}
		    BINARY_DIR ${EVOLVIX_BUILD_GMOCK_DIR}

		    # CPPFLAGS overcomes the tuple errors when building C++11 with version 1.7
		    CMAKE_ARGS "${Gmock_Compiler_Flags}"
		    LOG_BUILD 1    
		    INSTALL_COMMAND ""
	    )

	    #Copy the libs into the dependencies lib dir
	    set(Gmock_Copy_Cmd_Prefix "${EVOLVIX_BUILD_GMOCK_DIR}/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}")
        set(Gtest_Copy_Cmd_Prefix "${EVOLVIX_BUILD_GTEST_DIR}/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}")

	    add_custom_command(
		    TARGET gmock
		    POST_BUILD
		    COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/include
		    COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/lib
		
		    COMMAND ${CMAKE_COMMAND} -E copy "${Gmock_Copy_Cmd_Prefix}gmock${CMAKE_STATIC_LIBRARY_SUFFIX}"       ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		    COMMAND ${CMAKE_COMMAND} -E copy "${Gmock_Copy_Cmd_Prefix}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX}"  ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		    COMMAND ${CMAKE_COMMAND} -E copy "${Gtest_Copy_Cmd_Prefix}gtest${CMAKE_STATIC_LIBRARY_SUFFIX}"       ${EVOLVIX_BUILD_DEPS_DIR}/lib/
		    COMMAND ${CMAKE_COMMAND} -E copy "${Gtest_Copy_Cmd_Prefix}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX}" ${EVOLVIX_BUILD_DEPS_DIR}/lib/

		    COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_GMOCK_DIR}/include/gmock ${EVOLVIX_BUILD_DEPS_DIR}/include/gmock
		    COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest ${EVOLVIX_BUILD_DEPS_DIR}/include/gtest
	    )
    else()
        # If building using include_external_msproject
        # VC++ Project Type GUID: {8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}
        # Example Project GUID:   {34681F0D-CE45-415D-B5F2-5C662DFE3BD5} (gmock)
        # Example PLATFORM strings: "Debug|Win32", "Debug|x64", "Release|Win32", "Release|x64"
        #
        #

        # If writing batch file of custom script
        # msbuild myproject.sln /p:Configuration=Debug;RuntimeLibrary=MultiThreadedDebugDLL

    endif()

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

    if(${EVOLVIX_COMPILER} STREQUAL "msvc")
		message(STATUS "Building protocol buffers from source is not currently supported for MSVC")
		message(STATUS "Put the protocol buffers protoc.exe, libs, and header files into Evolvix/Build/Dependencies prior to building the project. Contact the Evolvix team for support if necessary.")

    	set(Visual_Studio TRUE)
		set(PROTOBUF_LITE_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf-lite${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
		set(PROTOBUF_LIB      ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf${CMAKE_STATIC_LIBRARY_SUFFIX}      CACHE INTERNAL "")
		set(PROTOC_LIB        ${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotoc${CMAKE_STATIC_LIBRARY_SUFFIX}        CACHE INTERNAL "")        
		set(PROTOC_BIN        ${EVOLVIX_BUILD_DEPS_DIR}/bin/protoc.exe                                     CACHE INTERNAL "")        
		add_custom_target(protobuf)
	elseif(${EVOLVIX_COMPILER} STREQUAL "gcc")
		set(protobuf_Config_Cmd ${protobuf_CONFIGURE_COMMAND} "CXX=g++" "CXXFLAGS=-std=c++11")
    elseif(${EVOLVIX_COMPILER} STREQUAL "clang")
        set(protobuf_Config_Cmd ${protobuf_CONFIGURE_COMMAND} "CXX=clang++" "CXXFLAGS=-std=c++11 -stdlib=libc++")
	else()
        message(FATAL_ERROR "Add a new elseif block for your compiler in the Cmake/Evolvix_External_Dependencies.cmake script so that protocol buffers builds correctly using your build tool of choice.")
	endif()

    if(NOT Visual_Studio)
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
    endif()

    set(PROTOBUF_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()



function(Set_Up_External_Project_muparser)
    if(MUPARSER_TARGET_EXISTS)
        return()
    endif()  
   
    set(muParser_Config_Cmd ${EVOLVIX_SOURCE_MUPARSER_DIR}/configure --enable-debug=no --enable-shared=no --enable-samples=no)
    if(${EVOLVIX_COMPILER} STREQUAL "msvc")
		message(STATUS "Building muparser from source is not currently supported for MSVC")
		message(STATUS "Put the muparser libs and header files into Evolvix/Build/Dependencies prior to building the project. Contact the Evolvix team for support if necessary.")

    	set(Visual_Studio TRUE)
        add_custom_target(muparser) 
	elseif(${EVOLVIX_COMPILER} STREQUAL "gcc")
		set(muParser_Config_Cmd ${muParser_Config_Cmd} CXX=g++ "CXXFLAGS=-std=c++11")
    elseif(${EVOLVIX_COMPILER} STREQUAL "clang")
        set(muParser_Config_Cmd ${muParser_Config_Cmd} CXX=clang++ "CXXFLAGS=-std=c++11 -stdlib=libc++")
	else()
        message(FATAL_ERROR "Add a new elseif block for your compiler in the Cmake/Evolvix_External_Dependencies.cmake script so that muparser builds correctly using your build tool of choice.")
	endif()

	set(MUPARSER_LIB_NAME ${CMAKE_STATIC_LIBRARY_PREFIX}muparser${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(MUPARSER_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${MUPARSER_LIB_NAME} CACHE INTERNAL "")
    set(MUPARSER_TARGET_EXISTS TRUE CACHE INTERNAL "")

    if(NOT Visual_Studio)
        set_directory_properties(PROPERTIES EP_PREFIX ${EVOLVIX_BUILD_MUPARSER_DIR}) 
        set(muParser_Config_Cmd ${muParser_Config_Cmd} --prefix=${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser --enable-shared=no --enable-samples=no)
	        
	    ExternalProject_Add(muparser
		    SOURCE_DIR ${EVOLVIX_SOURCE_MUPARSER_DIR}
		    BINARY_DIR ${EVOLVIX_BUILD_MUPARSER_DIR}
		    CONFIGURE_COMMAND ${muParser_Config_Cmd}
	    )
			
	    # Copy the libs into the dependencies lib dir
	    ADD_CUSTOM_COMMAND(
		    TARGET muparser
		    POST_BUILD

		    COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/include
		    COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_DIR}/lib

		    COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser/include ${EVOLVIX_BUILD_DEPS_DIR}/include/muParser
		    COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_DEPS_DIR}/cmake/muParser/lib/${MUPARSER_LIB_NAME} ${EVOLVIX_BUILD_DEPS_DIR}/lib
	    )	
    endif()

endfunction()


function(Set_Up_External_Project_IDAS)
    if(IDAS_TARGET_EXISTS)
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

        #COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/src/idas/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}           ${EVOLVIX_BUILD_DEPS_DIR}/lib/
        #COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/src/nvec_ser/${CMAKE_CFG_INTDIR}/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX} ${EVOLVIX_BUILD_DEPS_DIR}/lib/
        COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/include/sundials/sundials_config.h ${EVOLVIX_BUILD_DEPS_DIR}/include/sundials/
    )

    # Tell the rest of the project where to find the libs
    set(SUNDIALS_IDAS_LIB    ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX}       CACHE INTERNAL "")
    set(SUNDIALS_NVECSER_LIB ${EVOLVIX_BUILD_DEPS_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX} CACHE INTERNAL "")
    set(IDAS_TARGET_EXISTS TRUE CACHE INTERNAL "")
endfunction()

