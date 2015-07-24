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

# Add the TSO header only library
add_library(TIMESERIES_OBSERVER_0_1_0 INTERFACE IMPORTED GLOBAL)
set_target_properties(TIMESERIES_OBSERVER_0_1_0 PROPERTIES
	INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/Source/include"
)
target_link_libraries(TIMESERIES_OBSERVER_0_1_0
    INTERFACE MUPARSER_LIB
)

set(tso_include_dir ${CMAKE_CURRENT_SOURCE_DIR}/include/TimeSeries_Observer)
file(GLOB apis        "${tso_include_dir}/apis/*.hpp")
file(GLOB components  "${tso_include_dir}/components/*.hpp")
file(GLOB interpreter "${tso_include_dir}/interpreter/*.hpp")
file(GLOB operations  "${tso_include_dir}/operations/*.hpp")

source_group("observer"    FILES ${tso_include_dir}/TSVM.hpp)
source_group("apis"        FILES ${apis})
source_group("components"  FILES ${components})
source_group("interpreter" FILES ${interpreter})
source_group("operations"  FILES ${operations})

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/Source/tests")
