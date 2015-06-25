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

if(WIN32)
    message(WARNING "The Evolvix ABCToolbox wrapper is not supported on Windows.")
	return()
endif()

set(package_name Evolvix_ABCToolbox_Wrapper)
set(${package_name}_git_repo https://github.com/sakeel/Evolvix_ABCToolbox_Wrapper.git)


# A guard to make sure we're using the right version
# Version 0.1.0 only works with individual workers
if (TARGET Worker_SSA_SDM)

    if (NOT TARGET Worker_MultiWorker)
        # Let this version know it's current (i.e. make aliases)
        set(${package_name}_Current TRUE)
    endif()
    
    #/////////////////////////////////////////////////////////////////////////////
    ##
    #   Add Version 0.1.0
    ##
    #/////////////////////////////////////////////////////////////////////////////

    set(package_version 0.1.0)
    set(package_branch ${package_version})

    Populate_Evolvix_Package_Source(${package_name} ${package_version} ${package_name}_Current GIT ${${package_name}_git_repo} ${package_branch})

    set(package_source_path ${${package_name}_Package_Path})
    set(package_build_path  ${CMAKE_CURRENT_BINARY_DIR}/${package_version})

    # Here is where we're going to hack something together for now.
    # This should eventually be part of the cmake lists file in the repo itself
    if (${package_name}_Current)
        set(target_name ${package_name})
    else()
        set(target_name ${package_name}_0_1_0)
    endif()

    if(IS_DIRECTORY "${package_source_path}")
        add_custom_target(${target_name}
    
            # Make sure the dependencies build first
            DEPENDS ABCestimator ABCsampler Evolvix Worker_SSA_SDM Worker_DAE_IDAS_Dense

            # Copy the main dir with the scripts and move the demo quests file up a level
            COMMAND "${CMAKE_COMMAND}" -E copy_directory    "${package_source_path}" "${package_build_path}"
            COMMAND "${CMAKE_COMMAND}" -E copy_directory    "${package_build_path}/demo_quests" "${package_build_path}/../quests"

            # Copy the ABCToolbox binaries and plotting script over
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:ABCestimator>" "${package_build_path}/ABCestimator"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE_DIR:ABCestimator>/plotPosteriorsGLM.r" "${package_build_path}/plotPosteriorsGLM.r"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:ABCsampler>" "${package_build_path}/ABCsampler"

            # Lastly, copy over the Evolvix main and worker binaries
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Evolvix>" "${package_build_path}/Evolvix"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Worker_SSA_SDM>" "${package_build_path}/Worker_SSA_SDM"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Worker_DAE_IDAS_Dense>" "${package_build_path}/Worker_DAE_IDAS_Dense"
        )
    else()
        message(WARNING "The Evolvix ABCToolbox wrapper repo does not appear to have been downloaded correctly.")
        message(WARNING "The Evolvix ABCToolbox wrapper will not be available during this build.")
    endif()
    
    # Turn off the current flag so any following version don't try to create aliases
    set(${package_name}_Current FALSE)

endif()

#################################################################################

# A guard make sure we're using the right version
# Version 0.2.0 only works with the Worker_MultiWorker
if((TARGET Worker_MultiWorker))

    #/////////////////////////////////////////////////////////////////////////////
    ##
    #   Add Version 0.2.0
    ##
    #/////////////////////////////////////////////////////////////////////////////

    set(package_version 0.2.0)
    set(package_branch ${package_version})

    # Let this version know it's current (i.e. make aliases)
    set(${package_name}_Current TRUE)

    Populate_Evolvix_Package_Source(${package_name} ${package_version} ${package_name}_Current GIT ${${package_name}_git_repo} ${package_branch})

    set(package_source_path ${${package_name}_Package_Path})
    set(package_build_path  ${CMAKE_CURRENT_BINARY_DIR}/${package_version})

    # Here is where we're going to hack something together for now.
    # This should eventually be part of the cmake lists file in the repo itself

    if (${package_name}_Current)
        set(target_name ${package_name})
    else()
        set(target_name ${package_name}_0_2_0)
    endif()

    if(IS_DIRECTORY "${package_source_path}")
        add_custom_target(${target_name}
    
            # Make sure the dependencies build first
            DEPENDS ABCestimator ABCsampler Evolvix Worker_MultiWorker

            # Copy the main dir with the scripts and move the demo quests file up a level
            COMMAND "${CMAKE_COMMAND}" -E copy_directory    "${package_source_path}" "${package_build_path}"
            COMMAND "${CMAKE_COMMAND}" -E copy_directory    "${package_build_path}/demo_quests" "${package_build_path}/../quests"

            # Copy the ABCToolbox binaries and plotting script over
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:ABCestimator>" "${package_build_path}/ABCestimator"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE_DIR:ABCestimator>/plotPosteriorsGLM.r" "${package_build_path}/plotPosteriorsGLM.r"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:ABCsampler>" "${package_build_path}/ABCsampler"

            # Lastly, copy over the Evolvix main and worker binaries
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Evolvix_0_1_0>" "${package_build_path}/Evolvix"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:Worker_MultiWorker>" "${package_build_path}/Worker_MultiWorker"
        )
    else()
        message(WARNING "The Evolvix ABCToolbox wrapper repo does not appear to have been downloaded correctly.")
        message(WARNING "The Evolvix ABCToolbox wrapper will not be available during this build.")
    endif()
    
    # Turn off the current flag so any following version don't try to create aliases
    set(${package_name}_Current FALSE)
endif()
    
#################################################################################


