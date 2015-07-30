#
#  @file  CMakeLists.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 2015-07-27  Authors and contributors as listed in the corresponding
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

set(test_target_name ${target_name}_Tests)
project(${test_target_name})

file(GLOB source_files "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(${test_target_name}
    ${source_files}
)

target_link_libraries(${test_target_name}
    ${EVOLVIX_TEST_STANDARD_LINK_LIBS}
    BOOST_FILESYSTEM_LIB
    BOOST_SYSTEM_LIB
    BOOST_REGEX_LIB
)

add_test(${test_target_name}
    ${test_target_name}
)


### can use Evolvix target as a reference......
###  this is not needed for just local code
###  if I need to just import files, then use code like the one below 

### # Copy over the files necessary for testing after the test binary is built
### add_custom_command(
###    TARGET  ${test_target_name}
###    DEPENDS      ${target_name}
###
###    # Copy the Evolvix binary itself and it's support files
###    COMMAND ${CMAKE_COMMAND} -E copy
###        "$<TARGET_FILE:${target_name}>"
###        "$<TARGET_FILE_DIR:${test_target_name}>"
###    COMMAND ${CMAKE_COMMAND} -E copy_directory
###        "$<TARGET_FILE_DIR:${target_name}>/Scripts"
###        "$<TARGET_FILE_DIR:${test_target_name}>/Scripts"
###    COMMAND ${CMAKE_COMMAND} -E copy_directory
###        "$<TARGET_FILE_DIR:${target_name}>/Workers"
###        "$<TARGET_FILE_DIR:${test_target_name}>/Workers"
###    COMMAND ${CMAKE_COMMAND} -E copy
###        "$<TARGET_FILE_DIR:${target_name}>/Quest.Plot.Configuration.R"
###        "$<TARGET_FILE_DIR:${test_target_name}>/Quest.Plot.Configuration.R"
###        
###    # Copy the Quest files specific for testing
###    COMMAND ${CMAKE_COMMAND} -E copy_directory
###        "${CMAKE_CURRENT_SOURCE_DIR}/Quest_Files"
###        "$<TARGET_FILE_DIR:${test_target_name}>/Quest_Files"        
###    COMMAND ${CMAKE_COMMAND} -E copy
###        "$<TARGET_FILE_DIR:${target_name}>/Default_Quest.Evolvix.txt"
###        "$<TARGET_FILE_DIR:${test_target_name}>/Quest_Files/Default_Quest.Evolvix.txt"
###)
