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

set(Evolvix_Build_Scripts_Path      ${EVOLVIX_BUILD_DEPS_DIR}/Build_Scripts)

set(EVOLVIX_SOURCE_ANTLR_DIR            ${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR)
set(EVOLVIX_HEADER_ANTLR_DIR            ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/ANTLR)
set(ANTLR_JAR_FILE                      ${EVOLVIX_SOURCE_ANTLR_DIR}/antlr3-latest-version.jar)
set(Evolvix_Build_ANTLR_In_Script       ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_ANTLR.cmake.in)
set(Evolvix_Build_ANTLR_Out_Script      ${Evolvix_Build_Scripts_Path}/Build_ANTLR.cmake)

# boost
set(EVOLVIX_BOOST_MAJOR_VERSION "1")
set(EVOLVIX_BOOST_MINOR_VERSION "55")
set(EVOLVIX_BOOST_PATCH_VERSION "0")

set(EVOLVIX_SOURCE_BOOST_DIR            ${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost/boost)
set(EVOLVIX_SOURCE_BOOST_DIR            ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MAJOR_VERSION})
set(EVOLVIX_SOURCE_BOOST_DIR            ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_MINOR_VERSION})
set(EVOLVIX_SOURCE_BOOST_DIR            ${EVOLVIX_SOURCE_BOOST_DIR}_${EVOLVIX_BOOST_PATCH_VERSION})
set(Evolvix_Build_boost_In_Script       ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_Boost.cmake.in)
set(Evolvix_Build_boost_Out_Script      ${Evolvix_Build_Scripts_Path}/Build_Boost.cmake)
set(EVOLVIX_BUILD_BOOST_DIR             ${EVOLVIX_BUILD_DEPS_BUILD_DIR})

# muparser 
set(EVOLVIX_SOURCE_MUPARSER_DIR         ${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser/muparser_v2_2_3)
set(EVOLVIX_SOURCE_MUPARSER_MSVC_DIR    ${EVOLVIX_SOURCE_MUPARSER_DIR}/build/msvc2010)
set(EVOLVIX_BUILD_MUPARSER_SCRIPT       ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/Build_muParser.cmake)
set(EVOLVIX_BUILD_MUPARSER_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/muparser)
set(Evolvix_Build_muParser_In_Script    ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_muParser.cmake.in)
set(Evolvix_Build_muParser_Out_Script   ${Evolvix_Build_Scripts_Path}/Build_muParser.cmake)

# Protocol Buffers
set(EVOLVIX_SOURCE_PROTOBUF_DIR         ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/protobuf-2.5.0)
set(EVOLVIX_SOURCE_PROTOBUF_MSVC_DIR    ${EVOLVIX_SOURCE_PROTOBUF_DIR}/vsprojects)
set(EVOLVIX_BUILD_PROTOBUF_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/protobuf)
set(Evolvix_Build_Protobuf_In_Script    ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_Protobuf.cmake.in)
set(Evolvix_Build_Protobuf_Out_Script   ${Evolvix_Build_Scripts_Path}/Build_Protobuf.cmake)

# sundials
set(EVOLVIX_SOURCE_SUNDIALS_DIR         ${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials)
set(EVOLVIX_BUILD_SUNDIALS_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/sundials)
set(EVOLVIX_SOURCE_SUNDIALS_MSVC_DIR    ${EVOLVIX_BUILD_SUNDIALS_DIR}/idas)
set(EVOLVIX_SOURCE_IDAS_MSVC_DIR        ${EVOLVIX_SOURCE_SUNDIALS_MSVC_DIR}/src/idas)
set(EVOLVIX_SOURCE_NVEC_SER_MSVC_DIR    ${EVOLVIX_SOURCE_SUNDIALS_MSVC_DIR}/src/nvec_ser)

# IDAS
set(EVOLVIX_SOURCE_IDAS_DIR             ${EVOLVIX_SOURCE_SUNDIALS_DIR}/idas-1.1.0)
set(EVOLVIX_BUILD_IDAS_DIR              ${EVOLVIX_BUILD_SUNDIALS_DIR}/idas)

# gmock
set(EVOLVIX_SOURCE_GMOCK_DIR            ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.7.0)
set(EVOLVIX_BUILD_GMOCK_DIR             ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/gmock)
set(Evolvix_Build_Gmock_In_Script       ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_Gmock.cmake.in)
set(Evolvix_Build_Gmock_Out_Script      ${Evolvix_Build_Scripts_Path}/Build_Gmock.cmake)
set(EVOLVIX_SOURCE_GMOCK_MSVC_DIR       ${EVOLVIX_SOURCE_GMOCK_DIR}/msvc/2010)

# gtest
set(EVOLVIX_SOURCE_GTEST_DIR            ${EVOLVIX_SOURCE_GMOCK_DIR}/gtest)
set(EVOLVIX_BUILD_GTEST_DIR             ${EVOLVIX_BUILD_GMOCK_DIR}/gtest)
set(EVOLVIX_SOURCE_GTEST_MSVC_DIR       ${EVOLVIX_SOURCE_GTEST_DIR}/msvc)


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
    if(BOOST_TARGET_EXISTS)    
		return()	
    endif()
 
	set(Visual_Studio FALSE)
    # ToDo: Change boost lib names so 32 and 64 it lib names don't conflict
    
    set(Evolvix_boost_libs
        atomic
        chrono
        context
        date_time
        exception
        filesystem
        locale
        log
        log_setup
        prg_exec_monitor
        program_options
        regex
        system
        test_exec_monitor
        thread
        unit_test_framework
    )

    set(boost_Version "${EVOLVIX_BOOST_MAJOR_VERSION}_${EVOLVIX_BOOST_MINOR_VERSION}")

    if(${EVOLVIX_COMPILER} STREQUAL msvc)
	    set(boost_Lib_Prefix    lib)

        if(MSVC10)
            set(boost_msvc_version vc100)
        elseif(MSVC11)
            set(boost_msvc_version vc110)
        elseif(MSVC12)
            set(boost_msvc_version vc120)
        endif()
		set(boost_Lib_Suffix    ${boost_Version}${CMAKE_STATIC_LIBRARY_SUFFIX}) 
		set(boost_D_Lib_Suffix  -${boost_msvc_version}-mt-sgd-${boost_Lib_Suffix}) 
		set(boost_Lib_Suffix    -${boost_msvc_version}-mt-s-${boost_Lib_Suffix})

    else()
	    set(boost_Lib_Prefix    ${CMAKE_STATIC_LIBRARY_PREFIX})
		set(boost_D_Lib_Suffix  ${CMAKE_STATIC_LIBRARY_SUFFIX})
		set(boost_Lib_Suffix    ${CMAKE_STATIC_LIBRARY_SUFFIX})

    endif()

    set(BOOST_DEBUG_LIBS)
    set(BOOST_RELEASE_LIBS)

    foreach(boost_lib ${Evolvix_boost_libs})
        set(Boost_D_Lib_Name ${boost_Lib_Prefix}boost_${boost_lib}${boost_D_Lib_Suffix})
        set(Boost_Lib_Name   ${boost_Lib_Prefix}boost_${boost_lib}${boost_Lib_Suffix})

        list(APPEND BOOST_DEBUG_LIBS   ${Boost_D_Lib_Name})
        list(APPEND BOOST_RELEASE_LIBS ${Boost_Lib_Name})

        set(BOOST_VAR BOOST_${boost_lib}_LIB)
        string(TOUPPER ${BOOST_VAR} BOOST_VAR)

        set(${BOOST_VAR}_D ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Boost_D_Lib_Name}   CACHE INTERNAL "")
        set(${BOOST_VAR}   ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Boost_Lib_Name}       CACHE INTERNAL "")

    endforeach()

    configure_file(
        ${Evolvix_Build_boost_In_Script}
        ${Evolvix_Build_boost_Out_Script}
        @ONLY
    )
    
    add_custom_target(boost
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_boost_Out_Script}"
    )

	set(BOOST_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()


function(Set_Up_External_Project_gmock)
    if(GMOCK_TARGET_EXISTS)
 		return()
	endif()

	# Tell the rest of the project where to find the libs
	set(Gmock_Lib_Name          ${CMAKE_STATIC_LIBRARY_PREFIX}gmock${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(Gmock_Main_Lib_Name     ${CMAKE_STATIC_LIBRARY_PREFIX}gmock_main${CMAKE_STATIC_LIBRARY_SUFFIX})

	set(Gtest_D_Lib_Name        ${CMAKE_STATIC_LIBRARY_PREFIX}gtestd${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(Gtest_Lib_Name          ${CMAKE_STATIC_LIBRARY_PREFIX}gtest${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(Gtest_Main_D_Lib_Name   ${CMAKE_STATIC_LIBRARY_PREFIX}gtest_maind${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(Gtest_Main_Lib_Name     ${CMAKE_STATIC_LIBRARY_PREFIX}gtest_main${CMAKE_STATIC_LIBRARY_SUFFIX})

	set(GMOCK_D_LIB         ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Gmock_Lib_Name}        CACHE INTERNAL "")
	set(GMOCK_LIB           ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Gmock_Lib_Name}          CACHE INTERNAL "")
	set(GMOCK_MAIN_D_LIB    ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Gmock_Main_Lib_Name}   CACHE INTERNAL "")
	set(GMOCK_MAIN_LIB      ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Gmock_Main_Lib_Name}     CACHE INTERNAL "")

	set(GTEST_D_LIB         ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Gtest_D_Lib_Name}      CACHE INTERNAL "")
	set(GTEST_LIB           ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Gtest_Lib_Name}          CACHE INTERNAL "")
	set(GTEST_MAIN_D_LIB    ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Gtest_Main_D_Lib_Name} CACHE INTERNAL "")
	set(GTEST_MAIN_LIB      ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Gtest_Main_Lib_Name}     CACHE INTERNAL "")
		
    configure_file(
        ${Evolvix_Build_Gmock_In_Script}
        ${Evolvix_Build_Gmock_Out_Script}
        @ONLY
    )
    
    add_custom_target(gmock
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING=${CMAKE_CFG_INTDIR} -DBUILD_TYPE:STRING=${CMAKE_BUILD_TYPE} -P "${Evolvix_Build_Gmock_Out_Script}"
    )

	set(GMOCK_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()


function(Set_Up_External_Project_protocol_buffers)
    if(PROTOBUF_TARGET_EXISTS)
        return()
    endif()

    if(${EVOLVIX_COMPILER} STREQUAL     "msvc")
        set(Protobuf_Lib_Prefix         lib)
        set(Protobuf_protoc_Binary_Extension ".exe")
    else()
        set(Protobuf_Lib_Prefix         ${CMAKE_STATIC_LIBRARY_PREFIX})
        set(Protobuf_protoc_Binary_Extension)
    endif()

	set(PROTOBUF_LITE_LIB_NAME  ${Protobuf_Lib_Prefix}protobuf-lite${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(PROTOBUF_LIB_NAME       ${Protobuf_Lib_Prefix}protobuf${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(PROTOC_LIB_NAME         ${Protobuf_Lib_Prefix}protoc${CMAKE_STATIC_LIBRARY_SUFFIX})        

	set(PROTOBUF_LITE_D_LIB     ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOBUF_LITE_LIB_NAME}      CACHE INTERNAL "")
	set(PROTOBUF_LITE_LIB       ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOBUF_LITE_LIB_NAME}        CACHE INTERNAL "")

	set(PROTOBUF_D_LIB          ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOBUF_LIB_NAME}           CACHE INTERNAL "")
	set(PROTOBUF_LIB            ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOBUF_LIB_NAME}             CACHE INTERNAL "")

	set(PROTOC_D_LIB            ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOC_LIB_NAME}             CACHE INTERNAL "")        
	set(PROTOC_LIB              ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOC_LIB_NAME}               CACHE INTERNAL "")        

	set(PROTOC_BIN   ${EVOLVIX_BUILD_DEPS_DIR}/bin/protoc${Protobuf_protoc_Binary_Extension}   CACHE INTERNAL "")        

    configure_file(
        ${Evolvix_Build_Protobuf_In_Script}
        ${Evolvix_Build_Protobuf_Out_Script}
        @ONLY
    )
    
    add_custom_target(protobuf
        COMMAND ${CMAKE_COMMAND} -DBUILD_TYPE:STRING=${CMAKE_CFG_INTDIR} -P "${Evolvix_Build_Protobuf_Out_Script}"
    )

    set(PROTOBUF_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()



function(Set_Up_External_Project_muparser)
    if(MUPARSER_TARGET_EXISTS)
        return()
    endif()  
   
    set(MUPARSER_D_LIB_NAME ${CMAKE_STATIC_LIBRARY_PREFIX}muparserd${CMAKE_STATIC_LIBRARY_SUFFIX})
    set(MUPARSER_LIB_NAME   ${CMAKE_STATIC_LIBRARY_PREFIX}muparser${CMAKE_STATIC_LIBRARY_SUFFIX})

    set(MUPARSER_D_LIB      ${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${MUPARSER_D_LIB_NAME}  CACHE INTERNAL "")
    set(MUPARSER_LIB        ${EVOLVIX_BUILD_DEPS_LIB_DIR}/${MUPARSER_LIB_NAME}      CACHE INTERNAL "")

    configure_file(
        ${Evolvix_Build_muParser_In_Script}
        ${Evolvix_Build_muParser_Out_Script}
        @ONLY
    )
    
    add_custom_target(muparser
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_muParser_Out_Script}"
    )

    set(MUPARSER_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()


function(Set_Up_External_Project_IDAS)
    if(IDAS_TARGET_EXISTS)
        return()
    endif()

    add_subdirectory(${EVOLVIX_SOURCE_IDAS_DIR} ${EVOLVIX_BUILD_IDAS_DIR})
    
#    if(${EVOLVIX_COMPILER} STREQUAL msvc)
#        set_target_properties(sundials_idas_static PROPERTIES COMPILE_FLAGS "/MT")
#        set_target_properties(sundials_nvecserial_static PROPERTIES COMPILE_FLAGS "/MT")
#    endif()

    # Copy the libs into the dependencies lib dir
    execute_process(

        COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_HEADER_DIR}

        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/idas      ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/idas
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/nvector   ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/nvector
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/sundials  ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/sundials

        COMMAND ${CMAKE_COMMAND} -E copy ${EVOLVIX_BUILD_IDAS_DIR}/include/sundials/sundials_config.h ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/sundials/

    )

    # Use sundials_idas_static sundials_nvecserial_static targets

    set(IDAS_TARGET_EXISTS TRUE CACHE INTERNAL "")

endfunction()

