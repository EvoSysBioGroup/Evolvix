#
#  @file  Package_Specific_Macros.cmake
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


# This is all a bit fragile, what with the hardcoded names and all. This should
# be done properly through the interface, but that's for another day.

macro(Import_Supporting_Files)
    # Copy over the files from the coordinator
    add_custom_command(
        TARGET ${target_name}
        DEPENDS Coordinator

        # Copy the support files from the coordinator
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "$<TARGET_FILE_DIR:Coordinator>/Scripts"
            "$<TARGET_FILE_DIR:${target_name}>/Scripts"
        COMMAND ${CMAKE_COMMAND} -E rename
            "$<TARGET_FILE_DIR:${target_name}>/Scripts/Quest.Plot.Configuration.R"
            "$<TARGET_FILE_DIR:${target_name}>/Quest.Plot.Configuration.R"        
    )
    
    # Copy over the files from the coordinator
    add_custom_command(
        TARGET ${target_name}
        DEPENDS Worker_MultiWorker

        # Copy the support files from the coordinator
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${target_name}>/Workers"
        COMMAND ${CMAKE_COMMAND} -E copy
            "$<TARGET_FILE:Worker_MultiWorker>"
            "$<TARGET_FILE_DIR:${target_name}>/Workers"
    )

    # Grab a default quest file
    # This should be parser specific, but this works for now.... sort of
    add_custom_command(
        TARGET ${target_name}
    
        COMMAND ${CMAKE_COMMAND} -E copy
            "${CMAKE_SOURCE_DIR}/../Examples/Models/Demo/Default_Quest.Evolvix.txt"
            "$<TARGET_FILE_DIR:${target_name}>/Default_Quest.Evolvix.txt"
    )
endmacro()


macro(Install_Supporting_Files)    
    # At the time of writing this, CMake does not support generator expressions
    # in install(DIRECTORY) commands, or regex in install(FILES | PROGRAMS) so
    # each file needs to be specified explicitly. This is pretty fragile and
    # definitely kludgy.
    
    install(
        FILES
            "$<TARGET_FILE_DIR:${target_name}>/Default_Quest.Evolvix.txt"
            "$<TARGET_FILE_DIR:${target_name}>/Quest.Plot.Configuration.R"
        DESTINATION
            "${package_bin_path}"
        COMPONENT ${COMPONENT_NAME}
    )
    
    install(
        PROGRAMS
        "$<TARGET_FILE_DIR:${target_name}>/Scripts/Run_and_Plot.sh"
        "$<TARGET_FILE_DIR:${target_name}>/Scripts/Run_and_Plot.bat"
        "$<TARGET_FILE_DIR:${target_name}>/Scripts/Plot_Time_Series_Data.R"
        DESTINATION
            "${package_bin_path}/Scripts"
        COMPONENT ${COMPONENT_NAME}
    )
    
    
endmacro()