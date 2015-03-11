#
#  @file  Evolvix_CPack_Config.cmake
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 12/03/14  Authors and contributors as listed in the corresponding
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

INCLUDE(InstallRequiredSystemLibraries)

if(WIN32)
    set(CPACK_GENERATOR ZIP)
else()
    set(CPACK_GENERATOR TGZ)
endif()

set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Evolvix Modeling Workbench")
set(CPACK_PACKAGE_VENDOR "Evolutionary Systems Biology Group")
set(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_SOURCE_DIR}/../Documentation/index.html")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_SOURCE_DIR}/../Documentation/index.html")

set(CPACK_PACKAGE_VERSION_MAJOR "${EVOLVIX_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${EVOLVIX_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${EVOLVIX_VERSION_PATCH}")

set(CPACK_PACKAGE_INSTALL_DIRECTORY "Evolvix_${EVOLVIX_VERSION_DISPLAY}")

if(APPLE)
    message(STATUS "Trying to determine OS X version using uname")
    execute_process(COMMAND uname -r OUTPUT_VARIABLE darwin_version)
    string(REGEX MATCH "[0-9]+" major_darwin_version ${darwin_version})
    if(major_darwin_version GREATER 4)
        math(EXPR os_x_version "${major_darwin_version} - 4")
        set(platform_name_and_version OSX_${os_x_version})
        message(STATUS "OS X version successfully determined")
    else()
        set(platform_name_and_version Unable_To_Determin_Platform_Apple_Version_${darwin_version})
        message(STATUS "Unsuccessful in determining OS X version")
    endif()
elseif(UNIX AND NOT WIN32)
    message(STATUS "Trying to call lsb_release to determine linux distro")
    execute_process(COMMAND lsb_release -a OUTPUT_VARIABLE lsb_all RESULT_VARIABLE lsb_fails)
    if(NOT lsb_fails)
        message(STATUS "lsb_release call successful. Output to lsb_release -a as follows:")
        message(STATUS "${lsb_all}")
        execute_process(COMMAND lsb_release -d OUTPUT_VARIABLE lsb_description)
        string(REGEX REPLACE "Description:" "" platform_description "${lsb_description}") 
        string(REGEX REPLACE "Red Hat Enterprise Linux Server" "RHEL" platform_description "${platform_description}") 
        string(REGEX REPLACE "Scientific Linux" "SL" platform_description "${platform_description}") 
        string(REGEX REPLACE "release" "" platform_description "${platform_description}") 
        string(REGEX REPLACE "\\([A-Za-z0-9 ]+\\)" "" platform_description "${platform_description}") 
        string(REGEX MATCH "[0-9._-]+" full_version ${lsb_description})
        string(REGEX MATCH "[0-9]+" major_version ${full_version})
        string(REGEX REPLACE "\\." "\\\\." full_version ${full_version})
        string(REGEX REPLACE "${full_version}" "${major_version}" platform_description "${platform_description}") 
        string(STRIP "${platform_description}" platform_description)
        string(REGEX REPLACE "[ ]+" "_" platform_description "${platform_description}") 
        set(platform_name_and_version ${platform_description})
    else()
        message(STATUS "lsb_release call failed")
    endif()

    if(NOT platform_name_and_version)
        message(STATUS "Trying to use /etc/issue* to determine distro")
        if(EXISTS /etc/issue.net)
            execute_process(COMMAND cat /etc/issue.net OUTPUT_VARIABLE dist_issue)
            message(STATUS "cat /etc/issue.net output as follows:")
        elseif(EXISTS /etc/issue)
            execute_process(COMMAND cat /etc/issue OUTPUT_VARIABLE dist_issue)
            message(STATUS "cat /etc/issue output as follows:")
        else()
            message(STATUS "Checking /etc/issue* failed")
        endif()
        if(dist_issue)
            message(STATUS "${dist_issue}")
            string(REGEX MATCH "Scientific Linux" sci_lin "${dist_issue}")
            string(REGEX MATCH "Ubuntu" ubuntu "${dist_issue}")
            if(sci_lin)
                string(REGEX MATCH "[0-9.]+" sl_version "${dist_issue}")
                set(platform_name_and_version SL_${sl_version})
            endif()
        endif()
    endif()
    
    if(NOT platform_name_and_version)
        message(STATUS "Trying to use uname to determine distro")
        execute_process(COMMAND uname -a  OUTPUT_VARIABLE uname_out RESULT_VARIABLE uname_fail)
        if(NOT uname_fail)
            message(STATUS "uname output as follows:")
            message(STATUS "${uname_out}")
        else()
            message(STATUS "Checking uname failed")
        endif()
    endif()

    if(NOT platform_name_and_version)
        message(STATUS "All other methods of determining linux distro failed. Using CMake default")
        set(platform_name_and_version "${CMAKE_SYSTEM_NAME}_${CMAKE_SYSTEM_VERSION}")
    endif()

elseif(WIN32 AND NOT UNIX)
    message(STATUS "Windows operating system detected. Determining version")
    if("${CMAKE_SYSTEM_VERSION}" EQUAL "6.1")
        message(STATUS "Version 7 detected")
        set(platform_name_and_version Windows_7)
    elseif("${CMAKE_SYSTEM_VERSION}" EQUAL "6.2")
        message(STATUS "Version 8 detected")
        set(platform_name_and_version Windows_8)
    else()
        message(STATUS "Unrecognized Windows version. Using CMake default")
        set(platform_name_and_version Windows_${CMAKE_SYSTEM_VERSION})
    endif()
endif()

message(STATUS "Platform and version string: ${platform_name_and_version}")

set(CPACK_PACKAGE_FILE_NAME Evolvix_CL_${EVOLVIX_VERSION_DISPLAY}_x${EVOLVIX_TARGET_ADDRESS_MODEL}_${platform_name_and_version})

if(WIN32 AND NOT UNIX)
  # There is a bug in NSI that does not handle full unix paths properly. Make
  # sure there is at least one set of four (4) backlasshes.
  set(CPACK_PACKAGE_ICON "${CMake_SOURCE_DIR}/Utilities/Release\\\\InstallIcon.bmp")
  set(CPACK_NSIS_INSTALLED_ICON_NAME "bin\\\\Evolvix.exe")
  set(CPACK_NSIS_DISPLAY_NAME "${CPACK_PACKAGE_INSTALL_DIRECTORY}")
  set(CPACK_NSIS_HELP_LINK "http:\\\\\\\\evolvix.org")
  set(CPACK_NSIS_URL_INFO_ABOUT "http:\\\\\\\\evolvix.org")
  set(CPACK_NSIS_CONTACT "loewe@wisc.edu")
  set(CPACK_NSIS_MODIFY_PATH ON)
else()
  set(CPACK_STRIP_FILES "")
  set(CPACK_SOURCE_STRIP_FILES "")
endif()
set(CPACK_PACKAGE_EXECUTABLES "Evolvix" "Evolvix")

set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL_IN_ONE_PACKAGE 1)
set(CPACK_COMPONENTS_ALL Evolvix)
include(CPack)
