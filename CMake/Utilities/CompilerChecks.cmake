#
#  @file  Evolvix_Utilities.cmake
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 3/26/15  Authors and contributors as listed in the corresponding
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

include(CheckCXXCompilerFlag)

if(NOT DEFINED HAS_NO_SHORTEN_64_TO_32)
    check_cxx_compiler_flag(-Wno-shorten-64-to-32 HAS_NO_SHORTEN_64_TO_32)
    set(HAS_NO_SHORTEN_64_TO_32 ${HAS_NO_SHORTEN_64_TO_32} CACHE INTERNAL "")
    set(NO_SHORTEN_64_TO_32 -Wno-shorten-64-to-32 CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_UNDEF)
    check_cxx_compiler_flag(-Wno-undef HAS_NO_UNDEF)
    set(HAS_NO_UNDEF ${HAS_NO_UNDEF} CACHE INTERNAL "")
    set(NO_UNDEF -Wno-undef CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_IMPLICIT_FUNCTION_DECLARATION)
    check_cxx_compiler_flag(-Wno-implicit-function-declaration HAS_NO_IMPLICIT_FUNCTION_DECLARATION)
    set(HAS_NO_IMPLICIT_FUNCTION_DECLARATION ${HAS_NO_IMPLICIT_FUNCTION_DECLARATION} CACHE INTERNAL "")
    set(NO_IMPLICIT_FUNCTION_DECLARATION -Wno-implicit-function-declaration CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_SIGN_CONVERSION)
    check_cxx_compiler_flag(-Wno-sign-conversion HAS_NO_SIGN_CONVERSION)
    set(HAS_NO_SIGN_CONVERSION ${HAS_NO_SIGN_CONVERSION} CACHE INTERNAL "")
    set(NO_SIGN_CONVERSION -Wno-sign-conversion CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_BAD_FUNCTION_CAST)
    check_cxx_compiler_flag(-Wno-bad-function-cast HAS_NO_BAD_FUNCTION_CAST)
    set(HAS_NO_BAD_FUNCTION_CAST ${HAS_NO_BAD_FUNCTION_CAST} CACHE INTERNAL "")
    set(NO_BAD_FUNCTION_CAST -Wno-bad-function-cast CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_CAST_ALIGN)
    check_cxx_compiler_flag(-Wno-cast-align HAS_NO_CAST_ALIGN)
    set(HAS_NO_CAST_ALIGN ${HAS_NO_CAST_ALIGN} CACHE INTERNAL "")
    set(NO_CAST_ALIGN -Wno-cast-align CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_BITWISE_OP_PARENTHESES)
    check_cxx_compiler_flag(-Wno-bitwise-op-parentheses HAS_NO_BITWISE_OP_PARENTHESES)
    set(HAS_NO_BITWISE_OP_PARENTHESES ${HAS_NO_BITWISE_OP_PARENTHESES} CACHE INTERNAL "")
    set(NO_BITWISE_OP_PARENTHESES -Wno-bitwise-op-parentheses CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_EXTERN_INITIALIZER)
    check_cxx_compiler_flag(-Wno-extern-initializer HAS_NO_EXTERN_INITIALIZER)
    set(HAS_NO_EXTERN_INITIALIZER ${HAS_NO_EXTERN_INITIALIZER} CACHE INTERNAL "")
    set(NO_EXTERN_INITIALIZER -Wno-extern-initializer CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_CONVERSION)
    check_cxx_compiler_flag(-Wno-conversion HAS_NO_CONVERSION)
    set(HAS_NO_CONVERSION ${HAS_NO_CONVERSION} CACHE INTERNAL "")
    set(NO_CONVERSION -Wno-conversion CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_EXTERN_INITIALIZER)
    check_cxx_compiler_flag(-Wno-extern-initializer HAS_NO_EXTERN_INITIALIZER)
    set(HAS_NO_EXTERN_INITIALIZER ${HAS_NO_EXTERN_INITIALIZER} CACHE INTERNAL "")
    set(NO_EXTERN_INITIALIZER -Wno-extern-initializer CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS)
    check_cxx_compiler_flag(-Wno-incompatible-pointer-types-discards-qualifiers
                            HAS_NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS)
    set(HAS_NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS
        ${HAS_NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS} CACHE INTERNAL "")
    set(NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS
        -Wno-incompatible-pointer-types-discards-qualifiers CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_UNUSED_PARAMETER)
    check_cxx_compiler_flag(-Wno-unused-parameter HAS_NO_UNUSED_PARAMETER)
    set(HAS_NO_UNUSED_PARAMETER ${HAS_NO_UNUSED_PARAMETER} CACHE INTERNAL "")
    set(NO_UNUSED_PARAMETER -Wno-unused-parameter CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_UNUSED_FUNCTION)
    check_cxx_compiler_flag(-Wno-unused-function HAS_NO_UNUSED_FUNCTION)
    set(HAS_NO_UNUSED_FUNCTION ${HAS_NO_UNUSED_FUNCTION} CACHE INTERNAL "")
    set(NO_UNUSED_FUNCTION -Wno-unused-function CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_SWITCH)
    check_cxx_compiler_flag(-Wno-switch HAS_NO_SWITCH)
    set(HAS_NO_SWITCH ${HAS_NO_SWITCH} CACHE INTERNAL "")
    set(NO_SWITCH -Wno-switch CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE)
    check_cxx_compiler_flag(-Wno-tautological-constant-out-of-range-compare
                            HAS_NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE)
    set(HAS_NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE
        ${HAS_NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE} CACHE INTERNAL "")
    set(NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE
        -Wno-tautological-constant-out-of-range-compare CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_PARENTHESES_EQUALITY)
    check_cxx_compiler_flag(-Wno-parentheses-equality HAS_NO_PARENTHESES_EQUALITY)
    set(HAS_NO_PARENTHESES_EQUALITY ${HAS_NO_PARENTHESES_EQUALITY} CACHE INTERNAL "")
    set(NO_PARENTHESES_EQUALITY -Wno-parentheses-equality CACHE INTERNAL "")
endif()

if(NOT DEFINED HAS_NO_SHADOW)
    check_cxx_compiler_flag(-Wno-shadow HAS_NO_SHADOW)
    set(HAS_NO_SWITCH ${HAS_NO_SWITCH} CACHE INTERNAL "")
    set(NO_SWITCH -Wno-shadow CACHE INTERNAL "")
endif()






