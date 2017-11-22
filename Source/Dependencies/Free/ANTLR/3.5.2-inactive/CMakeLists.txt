#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 4/14/15  Authors and contributors as listed in the corresponding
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

# Add the ANTLR CPP header file only code to an interface target
add_library(ANTLR_CPP_3_5_2 INTERFACE IMPORTED GLOBAL)
set_target_properties(ANTLR_CPP_3_5_2 PROPERTIES
	INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# This should be moved to a place in the build system where we test for environment configuration
find_package(Java)

set(java_found FALSE)

if(Java_JAVA_EXECUTABLE)
    execute_process(
        COMMAND ${Java_JAVA_EXECUTABLE} -version
        RESULT_VARIABLE java_not_found
        ERROR_QUIET
    )
    if(NOT java_not_found)
        set(java_found TRUE)
    endif()
endif()
set(EVOLVIX_JAVA_FOUND ${java_found} CACHE INTERNAL "")

# Generate the template file for consumers
set(grammar_processor ${CMAKE_CURRENT_SOURCE_DIR}/ANTLR_3_5_2_Grammar_Processor.cmake)
set(processor_input_file ${CMAKE_CURRENT_SOURCE_DIR}/ANTLR_Grammar_Processor.cmake.in)
set(ANTLR_JAR_FILE ${CMAKE_CURRENT_SOURCE_DIR}/antlr-3.5.2-complete.jar)
configure_file(
    "${processor_input_file}"
    "${grammar_processor}"
    @ONLY
)

add_executable(ANTLR_3_5_2_GRAMMAR_PROCESSOR IMPORTED GLOBAL)
set_target_properties(ANTLR_3_5_2_GRAMMAR_PROCESSOR PROPERTIES
    IMPORTED_LOCATION "${grammar_processor}"
)
