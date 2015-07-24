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

function(CheckAndSetCompilerFlags _FLAG_NAME _FLAGS)
    if(NOT DEFINED HAS_${_FLAG_NAME})
        string(REPLACE " " ";" FLAG_LIST ${_FLAGS})
        foreach(flag ${FLAG_LIST})
            if("${flag}" STREQUAL "")
                continue()
            endif()
            check_cxx_compiler_flag(${flag} HAS_${_FLAG_NAME})
            if(HAS_${_FLAG_NAME})
                set(HAS_${_FLAG_NAME} ${HAS_${_FLAG_NAME}} CACHE INTERNAL "")
                set(${_FLAG_NAME} ${flag} CACHE INTERNAL "")
                break()
            endif()
        endforeach()
    endif()
endfunction()

CheckAndSetCompilerFlags(DISABLE_ALL_WARNINGS         "-w /w")

CheckAndSetCompilerFlags(MULTIPROCESSOR_COMPILATION   /MP)

CheckAndSetCompilerFlags(NO_SHORTEN_64_TO_32_FLAGS    -Wno-shorten-64-to-32)
CheckAndSetCompilerFlags(NO_UNDEF                     -Wno-undef)
CheckAndSetCompilerFlags(NO_IMPLICIT_FUNCTION_DECLARATION -Wno-implicit-function-declaration)
CheckAndSetCompilerFlags(NO_SIGN_CONVERSION           -Wno-sign-conversion)
CheckAndSetCompilerFlags(NO_BAD_FUNCTION_CAST         -Wno-bad-function-cast)
CheckAndSetCompilerFlags(NO_CAST_ALIGN                -Wno-cast-align)
CheckAndSetCompilerFlags(NO_BITWISE_OP_PARENTHESES    -Wno-bitwise-op-parentheses)
CheckAndSetCompilerFlags(NO_EXTERN_INITIALIZER        -Wno-extern-initializer)
CheckAndSetCompilerFlags(NO_CONVERSION                -Wno-conversion)
CheckAndSetCompilerFlags(NO_EXTERN_INITIALIZER        -Wno-extern-initializer)
CheckAndSetCompilerFlags(NO_INCOMPATIBLE_POINTER_TYPES_DISCARDS_QUALIFIERS
                -Wno-incompatible-pointer-types-discards-qualifiers)
CheckAndSetCompilerFlags(NO_UNUSED_PARAMETER          -Wno-unused-parameter)
CheckAndSetCompilerFlags(NO_UNUSED_FUNCTION           -Wno-unused-function)
CheckAndSetCompilerFlags(NO_SWITCH                    -Wno-switch)
CheckAndSetCompilerFlags(NO_TAUTOLOGICAL_CONSTANT_OUT_OF_RANGE_COMPARE
                -Wno-tautological-constant-out-of-range-compare)
CheckAndSetCompilerFlags(NO_PARENTHESES_EQUALITY      -Wno-parentheses-equality)
CheckAndSetCompilerFlags(NO_SWITCH                    -Wno-shadow)
