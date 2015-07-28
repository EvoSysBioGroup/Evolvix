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

cmake_minimum_required(VERSION 3.0)

if(WIN32 AND NOT UNIX)
    message(WARNING "Using time_series_storage on Windows with redis will probably cause you much grief. Good luck.")
    message(WARNING "I would recommend replacing redis with something else.")
    return()
endif()
    
file(GLOB header_files "${CMAKE_CURRENT_SOURCE_DIR}/include/time_series_storage/*.hpp")
file(GLOB source_files "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB test_files "${CMAKE_CURRENT_SOURCE_DIR}/src/tests/*.cpp")

Set_Up_External_Project_gmock()


include_directories("${CMAKE_CURRENT_SOURCE_DIR}/include")
add_library(time_series_storage_lib EXCLUDE_FROM_ALL
    ${header_files}
    ${source_files}
)

hunter_add_package(Boost COMPONENTS log log_setup system filesystem thread date_time)
find_package(Boost CONFIG REQUIRED  log log_setup system filesystem thread date_time)
target_link_libraries(time_series_storage_lib
    PRIVATE
        redis_lib
        Boost::log
        Boost::log_setup
        Boost::system
        Boost::filesystem
        Boost::thread
        Boost::date_time
)
    
add_executable(time_series_storage_tests EXCLUDE_FROM_ALL
    ${test_files}
)
target_link_libraries(time_series_storage_tests
    PRIVATE
        time_series_storage_lib
        gmock_main
        gmock
        gtest
)

# If you want to use this package, you should re-enable this. Use at your own risk.
#add_test(NAME time_series_storage_tests COMMAND time_series_storage_tests $<TARGET_FILE:redis_server>)
