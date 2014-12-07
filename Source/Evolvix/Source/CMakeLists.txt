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

if(${CMAKE_SOURCE_DIR} EQUAL ${CMAKE_CURRENT_LIST_DIR})
    include(${CMAKE_SOURCE_DIR}/../../../CMake/Evolvix_Global_Config.cmake)
    include(Evolvix_External_Dependencies)
    include(${EVOLVIX_CMAKE_UTILITY_PATH}/Evolvix_Utilities)
    
    include_directories(${EVOLVIX_SOURCE_DIR})
    include_directories(${EVOLVIX_BUILD_DEPS_DIR}/include)
endif()

Set_Up_External_Project_boost()

project(Evolvix_Binary)

#####
#Include all the dependency packages
include_directories(${EVOLVIX_HEADER_ANTLR_DIR})

# include ANTLR output
include_directories (${EVOLVIX_BUILD_PARSER_DIR}) 


## add headers below to make CMake add headers to projects.
# define set of sources
file (GLOB Evolvix_Sources
    "${EVOLVIX_SOURCE_EVOLVIX_SOURCE_DIR}/*.cpp"
    "${EVOLVIX_HEADER_DIR}/CommandLineUI.hpp"
    "${EVOLVIX_HEADER_DIR}/CommandLineUI/*.hpp"
    "${EVOLVIX_HEADER_DIR}/SystemInitializer.hpp"
    "${EVOLVIX_HEADER_DIR}/SystemInitializer/*.hpp"
    ${EVOLVIX_VERSION_FILE}
)

set(Evolvix_Coordinator_Run_and_Plot                ${EVOLVIX_SOURCE_COORDINATOR_SOURCE_DIR}/scripts/Run_and_Plot)
set(Evolvix_Coordinator_Plotting_R_Script           ${EVOLVIX_SOURCE_COORDINATOR_SOURCE_DIR}/scripts/Plot_Time_Series_Data.R)
set(Evolvix_Coordinator_Plotting_R_Script_Config    ${EVOLVIX_SOURCE_COORDINATOR_SOURCE_DIR}/scripts/Quest.Plot.Configuration.R)
set(Evolvix_Coordinator_Source_Scripts
    ${Evolvix_Coordinator_Run_and_Plot}.sh
    ${Evolvix_Coordinator_Run_and_Plot}.bat
    ${Evolvix_Coordinator_Plotting_R_Script}
    ${Evolvix_Coordinator_Plotting_R_Script_Config}
)

set(Evolvix_Source_Demo_Quest   ${EVOLVIX_SOURCE_EXAMPLES_DIR}/Models/Demo/Default_Quest.Evolvix.txt)



########################################################
##
#   Move the scripts and demo Quest file
##

# Demo Quest File
# Build the output file path to use in the custom command OUTPUT option and the copy function
set(temp_quest_output_file ${EVOLVIX_BUILD_EVOLVIX_DIR}/${CMAKE_CFG_INTDIR}/Default_Quest.Evolvix.txt)
add_custom_command(
    OUTPUT ${temp_quest_output_file}
    COMMAND ${CMAKE_COMMAND} -E copy ${Evolvix_Source_Demo_Quest} ${temp_quest_output_file}
    DEPENDS ${Evolvix_Source_Demo_Quest}
)

# Copy the Run and Plot script that actually calls the worker and then runs R to build the plots into the build dir so running from the IDE works correctly
get_filename_component(temp_file_name ${Evolvix_Coordinator_Run_and_Plot} NAME)
set(temp_script_output_file ${EVOLVIX_BUILD_EVOLVIX_DIR}/${CMAKE_CFG_INTDIR}/Scripts/${temp_file_name})
set(Evolvix_Coordinator_Build_Scripts
	${temp_script_output_file}.sh
	${temp_script_output_file}.bat
)
add_custom_command(
    OUTPUT ${temp_script_output_file}.sh ${temp_script_output_file}.bat
    COMMAND ${CMAKE_COMMAND} -E make_directory "${EVOLVIX_BUILD_EVOLVIX_DIR}/${CMAKE_CFG_INTDIR}/Scripts"
    COMMAND ${CMAKE_COMMAND} -E copy "${Evolvix_Coordinator_Run_and_Plot}.sh" "${temp_script_output_file}.sh"
    COMMAND ${CMAKE_COMMAND} -E copy "${Evolvix_Coordinator_Run_and_Plot}.bat" "${temp_script_output_file}.bat"
    DEPENDS ${Evolvix_Coordinator_Run_and_Plot_sh}
)


# Copy the plotting script over to the build directory
get_filename_component(temp_file_name ${Evolvix_Coordinator_Plotting_R_Script} NAME)
set(temp_script_output_file ${EVOLVIX_BUILD_EVOLVIX_DIR}/${CMAKE_CFG_INTDIR}/Scripts/${temp_file_name})
set(temp_script_config_output_file ${EVOLVIX_BUILD_EVOLVIX_DIR}/${CMAKE_CFG_INTDIR}/Quest.Plot.Configuration.R)
set(Evolvix_Evolvix_Build_Scripts ${Evolvix_Coordinator_Build_Scripts} ${temp_script_output_file})
add_custom_command(
    OUTPUT ${temp_script_output_file} ${temp_script_config_output_file} 
    COMMAND ${CMAKE_COMMAND} -E copy ${Evolvix_Coordinator_Plotting_R_Script} ${temp_script_output_file}
    COMMAND ${CMAKE_COMMAND} -E copy ${Evolvix_Coordinator_Plotting_R_Script_Config} ${temp_script_config_output_file}
    DEPENDS ${Evolvix_Coordinator_Plotting_R_Script}
)


########################################################
##
#   Set the file grouping for IDE's source browser
##

source_group(Quest_Examples\\Source  FILES ${Evolvix_Coordinator_Demo_Quest})    
source_group(Quest_Examples\\Working FILES ${temp_quest_output_file})    

source_group(Scripts\\Source  FILES ${Evolvix_Coordinator_Source_Scripts})    
source_group(Scripts\\Working FILES ${Evolvix_Evolvix_Build_Scripts})    


# Construct executables
add_executable(Evolvix

    ${Evolvix_Sources}

    ${Evolvix_Source_Demo_Quest}
    ${temp_quest_output_file}
    
    ${Evolvix_Coordinator_Source_Scripts}
    ${Evolvix_Evolvix_Build_Scripts}
)

add_dependencies(Evolvix Coordinator boost Worker_SSA_SDM Worker_SSA_NRM Worker_DAE_IDAS_Dense)

# Link the Evolvix binary to its various libraries (that link to other libraries...). 
target_link_libraries (Evolvix
		Coordinator
		BOOST_FILESYSTEM_LIB
		BOOST_SYSTEM_LIB
		BOOST_LOG_LIB
        BOOST_PROGRAM_OPTIONS_LIB
)

INSTALL(
    TARGETS Evolvix
    RUNTIME DESTINATION Evolvix
)

INSTALL(
    FILES   ${Evolvix_Source_Demo_Quest}
            ${Evolvix_Coordinator_Plotting_R_Script_Config}
    DESTINATION Evolvix
)

INSTALL(
    FILES   ${Evolvix_Coordinator_Run_and_Plot}.sh
            ${Evolvix_Coordinator_Run_and_Plot}.bat
            ${Evolvix_Coordinator_Plotting_R_Script}
    DESTINATION
            Evolvix/Scripts
)


