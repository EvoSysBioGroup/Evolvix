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

# Tell hdf5 that it's not alone
set (HDF5_EXTERNALLY_CONFIGURED ON)

# Tell hdf5 to not install anything
# Otherwise, it will end up in the cpack bundle
set(HDF5_INSTALL_NO_DEVELOPMENT ON)

# Export configuration to this export variable
set (HDF5_EXPORTED_TARGETS "evolvix-targets")

# Hide warnings so we don't need to see them usually
if(NOT EVOLVIX_SHOW_ALL_WARNINGS)
    set(HDF5_DISABLE_COMPILER_WARNINGS ON)
else()
    set(HDF5_ENABLE_ALL_WARNINGS ON)
endif()

# Tell hdf5 to use zlib and szip
set(HDF5_ENABLE_Z_LIB_SUPPORT ON)
set(HDF5_ENABLE_SZIP_SUPPORT  ON)
set(HDF5_LIB_DEPENDENCIES szip zlib)
 
# Add the HDF5 project
cmake_policy(PUSH)
cmake_policy(SET CMP0054 OLD) # use old if evaluation for version 1.8.14 (.15 patch 1 fixes this)
add_subdirectory ("${CMAKE_CURRENT_SOURCE_DIR}/hdf5-1.8.14")
cmake_policy(POP)

set(hdf5_targets
    hdf5
    H5detect
    H5make_libsettings
)

target_include_directories(hdf5 PRIVATE
    $<TARGET_PROPERTY:szip,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:zlib,INCLUDE_DIRECTORIES>
)
target_include_directories(hdf5 PUBLIC
    "$<BUILD_INTERFACE:${EVOLVIX_BUILD_HDF5_DIR}/hdf5-1.8.14>"
)

if(NOT EVOLVIX_ENABLE_DEPENDENCY_WARNINGS)
    if(HAS_DISABLE_ALL_WARNINGS)
        set(hdf5_compile_flags PRIVATE ${DISABLE_ALL_WARNINGS})
    else()
        if(HAS_NO_SHORTEN_64_TO_32)
            set(hdf5_compile_flags PRIVATE ${NO_SHORTEN_64_TO_32})
        endif()
        if(HAS_NO_UNDEF)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_UNDEF})
        endif()
        if(HAS_NO_IMPLICIT_FUNCTION_DECLARATION)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_IMPLICIT_FUNCTION_DECLARATION})
        endif()
        if(HAS_NO_SIGN_CONVERSION)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_SIGN_CONVERSION})
        endif()
        if(HAS_NO_BAD_FUNCTION_CAST)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_BAD_FUNCTION_CAST})
        endif()
        if(HAS_NO_CAST_ALIGN)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_CAST_ALIGN})
        endif()
        if(HAS_NO_CONVERSION)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_CONVERSION})
        endif()
        if(HAS_NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS})
        endif()
        if(HAS_NO_UNUSED_PARAMETER)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_UNUSED_PARAMETER})
        endif()
        if(HAS_NO_UNUSED_FUNCTION)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_UNUSED_FUNCTION})
        endif()
        if(HAS_NO_SWITCH)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_SWITCH})
        endif()
        if(HAS_NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE})
        endif()
        if(HAS_NO_PARENTHESES_EQUALITY)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_PARENTHESES_EQUALITY})
        endif()
        if(HAS_NO_SHADOW)
            list(APPEND hdf5_compile_flags PRIVATE ${NO_SHADOW})
        endif()
    endif()
endif()

if(HAS_MULTIPROCESSOR_COMPILATION)
    list(APPEND hdf5_compile_flags PRIVATE ${MULTIPROCESSOR_COMPILATION})
endif()
    
if(DEFINED hdf5_compile_flags)
    foreach(hdf5_target ${hdf5_targets})
        target_compile_options(${hdf5_target} BEFORE ${hdf5_compile_flags})
    endforeach()
endif()




