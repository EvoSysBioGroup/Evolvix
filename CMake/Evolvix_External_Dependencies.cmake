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

# This file is used to setup the external dependencies of the Evolvix project that are
# included within our code repository.  Each dependencies gets at least one target,
# sometimes more.  Projects that use Cmake are relatively easy to set up.  There are some
# caveats, but usually it's seamless.  Otherwise, scripts are used to build the dependencies
# during build time, which can be more involved, depending on the project.  Look at the other
# existing dependencies for reference.


# Suppress the use location target property message for now.
if(${CMAKE_MAJOR_VERSION} GREATER 2)
  CMAKE_POLICY(SET CMP0026 OLD)
endif()

#########
#########
#
# Dependencies paths
#
#########

set(Evolvix_Build_Scripts_Path      ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/Build_Scripts)

#ANTLR
set(Evolvix_Build_ANTLR_In_Script       ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_ANTLR.cmake.in)
set(Evolvix_Build_ANTLR_Out_Script      ${Evolvix_Build_Scripts_Path}/Build_ANTLR.cmake)

# llvm
set(EVOLVIX_SOURCE_LLVM_DIR             ${EVOLVIX_SOURCE_PACKAGES_DIR}/External/llvm/llvm-3.6.2)
set(EVOLVIX_BUILD_LLVM_DIR              ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/llvm)
set(Evolvix_Build_LLVM_In_Script        ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_LLVM.cmake.in)
set(Evolvix_Build_LLVM_Out_Script       ${Evolvix_Build_Scripts_Path}/Build_LLVM.cmake)

# boost
set(EVOLVIX_BOOST_MAJOR_VERSION "1")
set(EVOLVIX_BOOST_MINOR_VERSION "58")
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
set(EVOLVIX_BUILD_MUPARSER_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/muparser)
set(Evolvix_Build_muParser_In_Script    ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_muParser.cmake.in)
set(Evolvix_Build_muParser_Out_Script   ${Evolvix_Build_Scripts_Path}/Build_muParser.cmake)

# ncurses
set(EVOLVIX_SOURCE_NCURSES_DIR          ${EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR}/ncurses/ncurses-5.9)
set(EVOLVIX_BUILD_NCURSES_SCRIPT        ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/Build_muParser.cmake)
set(EVOLVIX_BUILD_NCURSES_DIR           ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/ncurses)
set(Evolvix_Build_ncurses_In_Script     ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_ncurses.cmake.in)
set(Evolvix_Build_ncurses_Out_Script    ${Evolvix_Build_Scripts_Path}/Build_ncurses.cmake)

# ZeroMQ
set(EVOLVIX_SOURCE_ZEROMQ_DIR           ${EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR}/zeromq/4.0.4)
set(EVOLVIX_SOURCE_ZEROMQ_MSVC_DIR      ${EVOLVIX_SOURCE_ZEROMQ_DIR}/builds/msvc)
set(EVOLVIX_BUILD_ZEROMQ_DIR            ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/zeromq)
set(Evolvix_Build_zeromq_In_Script      ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_zeromq.cmake.in)
set(Evolvix_Build_zeromq_Out_Script     ${Evolvix_Build_Scripts_Path}/Build_zeromq.cmake)

# Protocol Buffers
set(EVOLVIX_SOURCE_PROTOBUF_DIR         ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/protobuf-2.6.1)
set(EVOLVIX_SOURCE_PROTOBUF_MSVC_DIR    ${EVOLVIX_SOURCE_PROTOBUF_DIR}/vsprojects)
set(EVOLVIX_BUILD_PROTOBUF_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/protobuf)
set(Evolvix_Build_Protobuf_In_Script    ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_protobuf.cmake.in)
set(Evolvix_Build_Protobuf_Out_Script   ${Evolvix_Build_Scripts_Path}/Build_Protobuf.cmake)

# sundials
set(EVOLVIX_SOURCE_SUNDIALS_DIR         ${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials)
set(EVOLVIX_BUILD_SUNDIALS_DIR          ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/sundials)

# IDAS
set(EVOLVIX_SOURCE_IDAS_DIR             ${EVOLVIX_SOURCE_SUNDIALS_DIR}/idas-1.1.0)
set(EVOLVIX_BUILD_IDAS_DIR              ${EVOLVIX_BUILD_SUNDIALS_DIR}/idas)
set(Evolvix_Build_IDAS_In_Script        ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_IDAS.cmake.in)
set(Evolvix_Build_IDAS_Out_Script       ${Evolvix_Build_Scripts_Path}/Build_IDAS.cmake)

# gmock
set(EVOLVIX_SOURCE_GMOCK_DIR            ${EVOLVIX_SOURCE_DEPS_DIR}/Free/google/gmock-1.7.0)
set(EVOLVIX_BUILD_GMOCK_DIR             ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/gmock)

# gtest
set(EVOLVIX_SOURCE_GTEST_DIR            ${EVOLVIX_SOURCE_GMOCK_DIR}/gtest)
set(EVOLVIX_BUILD_GTEST_DIR             ${EVOLVIX_BUILD_GMOCK_DIR}/gtest)

# HDF5
set(EVOLVIX_SOURCE_HDF5_DIR             ${EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR}/hdf5)
set(EVOLVIX_BUILD_HDF5_DIR              ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/hdf5)
set(Evolvix_Build_HDF5_In_Script        ${EVOLVIX_SOURCE_DEPS_BUILD_SCRIPTS_DIR}/Build_hdf5.cmake.in)
set(Evolvix_Build_HDF5_Out_Script       ${Evolvix_Build_Scripts_Path}/Build_hdf5.cmake)

# Szip
set(EVOLVIX_SOURCE_SZIP_DIR             ${EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR}/szip/szip_2_1)
set(EVOLVIX_BUILD_SZIP_DIR              ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/szip)

# zlib
set(EVOLVIX_SOURCE_ZLIB_DIR             ${EVOLVIX_SOURCE_PACKAGES_EXTERNAL_DIR}/zlib/zlib_1_2_8)
set(EVOLVIX_BUILD_ZLIB_DIR              ${EVOLVIX_BUILD_DEPS_BUILD_DIR}/zlib)


function(Build_All_Evolvix_External_Dependencies)
    Set_Up_External_Project_LLVM()
    Set_Up_External_Project_boost()
    Set_Up_External_Project_gmock()
    Set_Up_External_Project_protocol_buffers()
    Set_Up_External_Project_muparser()
    Set_Up_External_Project_zeromq()
    Set_Up_External_Project_IDAS()
    Set_Up_External_Project_HDF5()
    Set_Up_External_Project_szip()
    Set_Up_External_Project_zlib()
    Set_Up_External_Project_ncurses()
    Set_Up_External_Project_zeromq()
endfunction()


# Build llvm using CMake
function(Set_Up_External_Project_LLVM)

    if(TARGET LLVM OR WIN32)
 		return()
	endif()
	
    Set_Up_External_Project_ncurses()
    
    configure_file(
        ${Evolvix_Build_LLVM_In_Script}
        ${Evolvix_Build_LLVM_Out_Script}
        @ONLY
    )
    
    # A bit of a hack, but we want LLVM to be built at cmake meta-build time
    execute_process(
        COMMAND ${CMAKE_COMMAND}
            -DLLVM_BUILD_ONLY_TARGETS:STRING=llvm-config
            -DBUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}
            -P "${Evolvix_Build_LLVM_Out_Script}" 
    )
    
	set(llvm_config_tool "${EVOLVIX_BUILD_LLVM_DIR}/${CMAKE_BUILD_TYPE}/bin/llvm-config")
	if(NOT EXISTS ${llvm_config_tool})
	    message(FATAL_ERROR "LLVM does not appear to have built correctly.  Unable to find the config tool in CMake/Evolvix_External_Dependencies.cmake. Exiting.")
	endif()

    # Use the LLVM configuration binary to get lib names
    execute_process(
        COMMAND "${llvm_config_tool}" --libs
        OUTPUT_VARIABLE configured_llvm_libs
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    string(REGEX REPLACE "-l" "" configured_llvm_libs ${configured_llvm_libs})
    string(REGEX REPLACE " " ";" configured_llvm_libs ${configured_llvm_libs})
    
    add_custom_target(llvm
        COMMAND ${CMAKE_COMMAND}
            -DLLVM_BUILD_ONLY_TARGETS:STRING="${configured_llvm_libs};install"
            -DCFG_INTDIR:STRING=${CMAKE_CFG_INTDIR}
            -DBUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}
            -P "${Evolvix_Build_LLVM_Out_Script}"
    )
    
    add_dependencies(llvm ncurses)
        
    foreach(llvm_lib ${configured_llvm_libs})
    
        set(llvm_var LLVM_${llvm_lib}_LIB)
        string(TOUPPER ${llvm_var} llvm_var)
        set(llvm_lib_name ${CMAKE_STATIC_LIBRARY_PREFIX}${llvm_lib}${CMAKE_STATIC_LIBRARY_SUFFIX})

        add_library( ${llvm_var} STATIC IMPORTED GLOBAL)
        add_dependencies(${llvm_var} llvm)

        set_property(TARGET ${llvm_var}
            APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
        )

        set_target_properties( ${llvm_var} PROPERTIES
            IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${llvm_lib_name}"
            IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${llvm_lib_name}"
        )
        list(APPEND EVOLVIX_LLVM_LIBRARIES ${llvm_var})
    endforeach()
    
    # Use the LLVM configuration binary to get LLVM configuration details
    execute_process(
        COMMAND "${llvm_config_tool}" --cxxflags
        OUTPUT_VARIABLE EVOLVIX_LLVM_COMPILE_FLAGS
          OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    execute_process(
        COMMAND "${llvm_config_tool}" --ldflags
        OUTPUT_VARIABLE EVOLVIX_LLVM_LINKER_FLAGS
          OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    execute_process(
        COMMAND "${llvm_config_tool}" --cppflags
        OUTPUT_VARIABLE EVOLVIX_LLVM_PREPROCESSOR_FLAGS
          OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    string(REGEX REPLACE " " ";" EVOLVIX_LLVM_PREPROCESSOR_FLAGS ${EVOLVIX_LLVM_PREPROCESSOR_FLAGS})

    set(EVOLVIX_LLVM_COMPILE_FLAGS      "${EVOLVIX_LLVM_COMPILE_FLAGS}"         CACHE INTERNAL "")
    set(EVOLVIX_LLVM_LINKER_FLAGS       "${EVOLVIX_LLVM_LINKER_FLAGS}"          CACHE INTERNAL "")
    set(EVOLVIX_LLVM_PREPROCESSOR_FLAGS "${EVOLVIX_LLVM_PREPROCESSOR_FLAGS}"    CACHE INTERNAL "")
    set(EVOLVIX_LLVM_LIBRARIES          "${EVOLVIX_LLVM_LIBRARIES}"             CACHE INTERNAL "")
    set(EVOLVIX_LLVM_LINK_LIBRARIES     "${EVOLVIX_LLVM_LINK_LIBRARIES}"        CACHE INTERNAL "")
    set(EVOLVIX_LLVM_D_LINK_LIBRARIES   "${EVOLVIX_LLVM_D_LINK_LIBRARIES}"      CACHE INTERNAL "")
    
endfunction()



#
# If you need to add a boost library, you need to add it to the source folder and then add the name below to the list of lib names
#
# Details on how to add a lib to the source can be found here:
# https://evosysbio.atlassian.net/wiki/display/EDOCS/Including+Boost+Libraries
#
function(Set_Up_External_Project_boost)
    if(TARGET boost)    
		return()	
    endif()
 
    add_custom_target(boost
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_boost_Out_Script}"
    )

	set(Visual_Studio FALSE)
    # ToDo: Change boost lib names so 32 and 64 bit lib names don't conflict
    #       Build paths do not currently include 64/32 bit info  ==> upgrading that needs done (may be only be 2-3 lines in cmake)
    
    
    ####   This list is saying at metabuild time that these libs will exist so 
    ####   CMake does not have to build all of boost before showing an XCode project file etc. 
    
    # This is the boost 1_58 (we hope... worked for 1_56) list of ALL libraries that are compiled 
    # (and not header only and NOT USED BY US) 
    #
    set(Evolvix_boost_libs___Deactivated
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
    

    # This is the boost 1_58 list of ALL libraries that are compiled 
    # (and not header only ) 
    #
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

        # NOT USED BY US for now 2015-07
        container
        coroutine
        graph
        iostreams
        math_c99
        math_c99f
        math_c99l
        math_tr1
        math_tr1f
        math_tr1l
        python
        random
        serialization
        signals
        timer
        wave
        wserialization
    )


            
            # This is the full boost 1_58 list of ALL libraries including the "header only libs"
            set(Evolvix_boost_libs___Deactivated
                accumulators
                algorithm
                align
                any
                array
                asio
                assert
                assign
                atomic
                bimap
                bind
                chrono
                circular_buffer
                compatibility
                concept_check
                config
                container
                context
                conversion
                core
                coroutine
                crc
                date_time
                detail
                disjoint_sets
                dynamic_bitset
                endian
                exception
                filesystem
                flyweight
                foreach
                format
                function
                function_types
                functional
                fusion
                geometry
                gil
                graph
                graph_parallel
                heap
                icl
                integer
                interprocess
                intrusive
                io
                iostreams
                iterator
                lambda
                lexical_cast
                local_function
                locale
                lockfree
                log
                logic
                math
                move
                mpi
                mpl
                msm
                multi_array
                multi_index
                multiprecision
                numeric
                optional
                parameter
                phoenix
                polygon
                pool
                predef
                preprocessor
                program_options
                property_map
                property_tree
                proto
                ptr_container
                python
                random
                range
                ratio
                rational
                regex
                scope_exit
                serialization
                signals
                signals2
                smart_ptr
                sort
                spirit
                statechart
                static_assert
                system
                test
                thread
                throw_exception
                timer
                tokenizer
                tr1
                tti
                tuple
                type_erasure
                type_index
                type_traits
                typeof
                units
                unordered
                utility
                uuid
                variant
                wave
                winapi
                xpressive
            )

    set(boost_Version "${EVOLVIX_BOOST_MAJOR_VERSION}_${EVOLVIX_BOOST_MINOR_VERSION}")

    if("${EVOLVIX_COMPILER}" STREQUAL "msvc")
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

        add_library( ${BOOST_VAR} STATIC IMPORTED GLOBAL )
        add_dependencies(${BOOST_VAR} boost)
        
        set_target_properties( ${BOOST_VAR} PROPERTIES
            IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${Boost_D_Lib_Name}"
            IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${Boost_Lib_Name}"
        )
        set_property(TARGET ${BOOST_VAR}
            APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
        )
    endforeach()

    configure_file(
        ${Evolvix_Build_boost_In_Script}
        ${Evolvix_Build_boost_Out_Script}
        @ONLY
    )
    
endfunction()


# This builds both gmock and gtest using their project cmake configuration, but added as a sub-directory, as though it was part of our project
# I did this because it only build as debug when it was added as an external project.  Maybe that was my fault or not, but this was an easy fix.
function(Set_Up_External_Project_gmock)
    if(TARGET gmock AND TARGET gtest)
 		return()
	endif()
    
    add_subdirectory("${EVOLVIX_SOURCE_GMOCK_DIR}" "${EVOLVIX_BUILD_GMOCK_DIR}")

	execute_process(
		COMMAND ${CMAKE_COMMAND} -E copy_directory "${EVOLVIX_SOURCE_GMOCK_DIR}/include/gmock" "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/gmock"
		COMMAND ${CMAKE_COMMAND} -E copy_directory "${EVOLVIX_SOURCE_GTEST_DIR}/include/gtest" "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/gtest"
	)
endfunction()



# Built using a script
function(Set_Up_External_Project_protocol_buffers)
    if(TARGET protobuf)
        return()
    endif()

    if("${EVOLVIX_COMPILER}" STREQUAL "msvc")
        set(Protobuf_Lib_Prefix         lib)
        set(Protobuf_protoc_Binary_Extension ".exe")
    else()
        set(Protobuf_Lib_Prefix         ${CMAKE_STATIC_LIBRARY_PREFIX})
        set(Protobuf_protoc_Binary_Extension)
    endif()


	set(PROTOC_BIN   ${EVOLVIX_BUILD_DEPS_DIR}/bin/protoc${Protobuf_protoc_Binary_Extension}   CACHE INTERNAL "")        

	set(PROTOBUF_LITE_LIB_NAME  ${Protobuf_Lib_Prefix}protobuf-lite${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(PROTOBUF_LIB_NAME       ${Protobuf_Lib_Prefix}protobuf${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(PROTOC_LIB_NAME         ${Protobuf_Lib_Prefix}protoc${CMAKE_STATIC_LIBRARY_SUFFIX})        
	
    configure_file(
        ${Evolvix_Build_Protobuf_In_Script}
        ${Evolvix_Build_Protobuf_Out_Script}
        @ONLY
    )
    
    add_custom_target(protobuf
        COMMAND ${CMAKE_COMMAND} -DBUILD_TYPE:STRING=${CMAKE_CFG_INTDIR} -DCFG_INTDIR:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_Protobuf_Out_Script}"
    )
    
    add_library( PROTOBUF_LITE_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( PROTOBUF_LITE_LIB protobuf )
    
    set_target_properties( PROTOBUF_LITE_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOBUF_LITE_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOBUF_LITE_LIB_NAME}"
    )

    add_library( PROTOBUF_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( PROTOBUF_LIB protobuf )
    
    set_target_properties( PROTOBUF_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOBUF_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOBUF_LIB_NAME}"
    )

    add_library( PROTOC_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( PROTOC_LIB protobuf )
    
    set_target_properties( PROTOC_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${PROTOC_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${PROTOC_LIB_NAME}"
    )
    set_property(TARGET PROTOC_LIB PROTOBUF_LIB PROTOBUF_LITE_LIB
        APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
    )

endfunction()




# Built using a script
function(Set_Up_External_Project_muparser)
    if(TARGET muparser)
        return()
    endif()  
   
    set(MUPARSER_D_LIB_NAME ${CMAKE_STATIC_LIBRARY_PREFIX}muparserd${CMAKE_STATIC_LIBRARY_SUFFIX})
    set(MUPARSER_LIB_NAME   ${CMAKE_STATIC_LIBRARY_PREFIX}muparser${CMAKE_STATIC_LIBRARY_SUFFIX})

    configure_file(
        ${Evolvix_Build_muParser_In_Script}
        ${Evolvix_Build_muParser_Out_Script}
        @ONLY
    )
    
    add_custom_target(muparser
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_muParser_Out_Script}"
    )

    add_library( MUPARSER_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( MUPARSER_LIB muparser )
    
    set_target_properties( MUPARSER_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${MUPARSER_D_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${MUPARSER_LIB_NAME}"
    )
    set_property(TARGET MUPARSER_LIB
        APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
    )

endfunction()



# Built using a script
function(Set_Up_External_Project_zeromq)
    if(TARGET zeromq)
        return()
    endif()  
   
    set(ZEROMQ_D_LIB_NAME ${CMAKE_STATIC_LIBRARY_PREFIX}zmq${CMAKE_STATIC_LIBRARY_SUFFIX})
    set(ZEROMQ_LIB_NAME   ${CMAKE_STATIC_LIBRARY_PREFIX}zmq${CMAKE_STATIC_LIBRARY_SUFFIX})

    if("${EVOLVIX_COMPILER}" STREQUAL "msvc")
		set(ZEROMQ_D_LIB_NAME lib${ZEROMQ_D_LIB_NAME})
		set(ZEROMQ_LIB_NAME   lib${ZEROMQ_LIB_NAME})
	endif()

    configure_file(
        ${Evolvix_Build_zeromq_In_Script}
        ${Evolvix_Build_zeromq_Out_Script}
        @ONLY
    )
    
    add_custom_target(zeromq ALL
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_zeromq_Out_Script}"
    )
    add_library( libzmq STATIC IMPORTED GLOBAL )
    set_target_properties(libzmq
        PROPERTIES
            IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${ZEROMQ_D_LIB_NAME}"
            IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${ZEROMQ_LIB_NAME}"
    )
    set_property(TARGET libzmq
        APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
    )
    add_dependencies( libzmq zeromq )

endfunction()


# IDAS is an interesting dependency.  It comes with it's own cmake setup, but it wouldn't take the settings to statically link to
# to the C++ runtime libs on Windows.  It also would build every time, regardless of changes or not.  Pretty annoying since it triggered
# a cascade of rebuilding. It had been included as a sub-directory, but I decided to script it instead.  Seems better this way, especially since
# the config header wasn't always copied correctly.  This way it's always configured correctly and installed where it should be.

function(Set_Up_External_Project_IDAS)
    if(TARGET idas)
        return()
    endif()

	set(SUNDIALS_IDAS_LIB_NAME      ${CMAKE_STATIC_LIBRARY_PREFIX}sundials_idas${CMAKE_STATIC_LIBRARY_SUFFIX})
	set(SUNDIALS_NVECSER_LIB_NAME   ${CMAKE_STATIC_LIBRARY_PREFIX}sundials_nvecserial${CMAKE_STATIC_LIBRARY_SUFFIX})
    set(IDAS_LIB_NAMES ${SUNDIALS_IDAS_LIB_NAME} ${SUNDIALS_NVECSER_LIB_NAME})

    # The following if statement is a hack to get this to build on Windows until I can get the building in the script sorted.
    if("${EVOLVIX_COMPILER}" STREQUAL "msvc")

        add_subdirectory(${EVOLVIX_SOURCE_IDAS_DIR} ${EVOLVIX_BUILD_IDAS_DIR})
    
        execute_process(

            COMMAND ${CMAKE_COMMAND} -E make_directory ${EVOLVIX_BUILD_DEPS_HEADER_DIR}

            COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/idas      ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/idas
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/nvector   ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/nvector
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${EVOLVIX_SOURCE_IDAS_DIR}/include/sundials  ${EVOLVIX_BUILD_DEPS_HEADER_DIR}/sundials
        )

    endif()

    configure_file(
        ${Evolvix_Build_IDAS_In_Script}
        ${Evolvix_Build_IDAS_Out_Script}
        @ONLY
    )
     
    # The following if statement is a hack to get this to build on Windows until I can get the building in the script sorted.
    if("${EVOLVIX_COMPILER}" STREQUAL "msvc")

        add_custom_target(idas
            COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_IDAS_Out_Script}"
            DEPENDS sundials_idas_static sundials_nvecserial_static
        )

    else()

        add_custom_target(idas
            COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_IDAS_Out_Script}"
        )

    endif()
    
    add_library( SUNDIALS_IDAS_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( SUNDIALS_IDAS_LIB idas )
    
    set_target_properties( SUNDIALS_IDAS_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${SUNDIALS_IDAS_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${SUNDIALS_IDAS_LIB_NAME}"
    )

    add_library( SUNDIALS_NVECSER_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( SUNDIALS_NVECSER_LIB idas )
    
    set_target_properties( SUNDIALS_NVECSER_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${SUNDIALS_NVECSER_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${SUNDIALS_NVECSER_LIB_NAME}"
    )
    set_property(TARGET SUNDIALS_IDAS_LIB SUNDIALS_NVECSER_LIB
        APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
    )

endfunction()



# Build HDF5 using a script.  HDF5 has a really nice CMake setup, and it seems easier to configure it externally to Evolvix.
# HDF5 also doesn't seem to play nice with Xcode, so building it using make seems to be more straightforward.
function(Set_Up_External_Project_HDF5)
    if(TARGET hdf5)
 		return()
	endif()
	
    Set_Up_External_Project_szip()
    Set_Up_External_Project_zlib()
    
    add_subdirectory("${EVOLVIX_SOURCE_HDF5_DIR}" "${EVOLVIX_BUILD_HDF5_DIR}")
    
endfunction()




# Build szip using CMake
function(Set_Up_External_Project_szip)
    if(TARGET szip)
 		return()
	endif()
    
    set(SZIP_EXTERNALLY_CONFIGURED 1)
    set(SZIP_ENABLE_ENCODING 1)
    
    set(CMAKE_C_FLAGS)
    
    add_subdirectory("${EVOLVIX_SOURCE_SZIP_DIR}" "${EVOLVIX_BUILD_SZIP_DIR}")
    set(SZIP_DIR "${EVOLVIX_BUILD_SZIP_DIR}" CACHE INTERNAL "")

    if(NOT EVOLVIX_ENABLE_DEPENDENCY_WARNINGS)
        if(HAS_DISABLE_ALL_WARNINGS)
            set(szip_compile_flags PRIVATE ${DISABLE_ALL_WARNINGS})
        else()
            if(HAS_NO_BITWISE_OP_PARENTHESES)
                set(szip_compile_flags PRIVATE ${NO_BITWISE_OP_PARENTHESES})
            endif()
            if(HAS_NO_EXTERN_INITIALIZER)
                list(APPEND szip_compile_flags PRIVATE ${NO_EXTERN_INITIALIZER})
            endif()
        endif()
    endif()

    if(HAS_MULTIPROCESSOR_COMPILATION)
        list(APPEND szip_compile_flags PRIVATE ${MULTIPROCESSOR_COMPILATION})
    endif()
        
    if(DEFINED szip_compile_flags)
        target_compile_options(szip         ${szip_compile_flags})
        target_compile_options(szip_example ${szip_compile_flags})
    endif()

endfunction()


# Build zlib using CMake
function(Set_Up_External_Project_zlib)

    if(TARGET zlib)
 		return()
	endif()
        
    set(ZLIB_EXTERNALLY_CONFIGURED 1)

    add_subdirectory("${EVOLVIX_SOURCE_ZLIB_DIR}" "${EVOLVIX_BUILD_ZLIB_DIR}")
    set(ZLIB_DIR "${EVOLVIX_BUILD_ZLIB_DIR}" CACHE INTERNAL "")

    if(NOT EXISTS "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/zlib")
        execute_process(
            COMMAND ${CMAKE_COMMAND} -E make_directory "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/zlib"
        )
    endif()
    
    if(NOT EXISTS "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/zlib/zlib.h")
        execute_process(
            COMMAND ${CMAKE_COMMAND} -E copy "${EVOLVIX_SOURCE_ZLIB_DIR}/zlib.h" "${EVOLVIX_BUILD_DEPS_HEADER_DIR}/zlib"
        )
    endif()

    if(NOT EVOLVIX_ENABLE_DEPENDENCY_WARNINGS)
        if(HAS_DISABLE_ALL_WARNINGS)
            set(zlib_compile_flags PRIVATE ${DISABLE_ALL_WARNINGS})
        endif()
    endif()

    if(HAS_MULTIPROCESSOR_COMPILATION)
        list(APPEND zlib_compile_flags PRIVATE ${MULTIPROCESSOR_COMPILATION})
    endif()
        
    if(DEFINED zlib_compile_flags)
        target_compile_options(zlib         ${zlib_compile_flags})
        target_compile_options(zlib_example ${zlib_compile_flags})
    endif()

endfunction()


# Built using a script
function(Set_Up_External_Project_ncurses)
    if(TARGET ncurses)
        return()
    endif()  
   
    set(NCURSES_LIB_NAME  ${CMAKE_STATIC_LIBRARY_PREFIX}ncursesw${CMAKE_STATIC_LIBRARY_SUFFIX})

    configure_file(
        ${Evolvix_Build_ncurses_In_Script}
        ${Evolvix_Build_ncurses_Out_Script}
        @ONLY
    )
    
    add_custom_target(ncurses
        COMMAND ${CMAKE_COMMAND} -DCFG_INTDIR:STRING="${CMAKE_CFG_INTDIR}" -DBUILD_TYPE:STRING="${CMAKE_BUILD_TYPE}" -P "${Evolvix_Build_ncurses_Out_Script}"
    )
    
    add_library( NCURSES_LIB STATIC IMPORTED GLOBAL )
    add_dependencies( NCURSES_LIB ncurses )
    
    set_target_properties( NCURSES_LIB PROPERTIES
        IMPORTED_LOCATION_DEBUG   "${EVOLVIX_BUILD_DEPS_LIB_D_DIR}/${NCURSES_LIB_NAME}"
        IMPORTED_LOCATION_RELEASE "${EVOLVIX_BUILD_DEPS_LIB_DIR}/${NCURSES_LIB_NAME}"
    )
    set_property(TARGET ncurses
        APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_DEPS_HEADER_DIR}"
    )

endfunction()




