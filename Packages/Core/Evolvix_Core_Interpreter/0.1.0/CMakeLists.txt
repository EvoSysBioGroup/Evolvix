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

###############################################################################
###
#   Start Package customization area. Most of the vars here can/should be changed.
###
###############################################################################

# Wipe out version variables if necessary
cmake_policy(SET CMP0048 NEW)

# Silence quoted variable warning
cmake_policy(SET CMP0054 NEW)

# Set the package name 
# if necessary  (i.e. not already set one level up)
# Allows making it standalone if here as well.
if(NOT  package_name)
    set(package_name Evolvix_Core_Interpreter)     
endif()

# Set the package type. Must be either 'library' or 'executable'
set(package_type executable)

# Set the locations of the source files relative to this CMakeLists.txt file
set(include_dir include ) # cpp headers only
set(source_dir  source  ) # cpp sources only
set(test_dir    test    ) # cpp tests   only



# Set the install locations
set(package_bin_path        ${EVOLVIX_BIN_ROOT})
set(package_lib_path        ${EVOLVIX_LIB_ROOT})
set(package_archive_path    ${EVOLVIX_LIB_ROOT})
set(package_header_rel_path ${EVOLVIX_HEADER_DIR_NAME}/${package_name})

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version 0)
set(package_minor_version 1)
set(package_patch_version 0)
set(package_release_version 0)
set(package_merge_version 0)

# Dependencies go here:
# List the link libraries here so it's easier to set up a package
#   Private     means:  I (library) do     use this (library), and anybody using me does not need to know. 
#   Public      means:  I (library) do     use this (library), and anybody using me should link to this. (eg. pass common Type)
#   Interface   means:  I (library) do not use this (library), but anybody using me should link to this. (rare)

set(package_link_libraries
#   PRIVATE Evolvix_Core_Library_0_1_0      # This means locking in this particular version
    PRIVATE Evolvix_Core_Library            # This will link to the default version set by the Evolvix_Core_Library
    
    # Above: the system core functionality is set up. Below: useful additions.
    
    PRIVATE Logger_Lib                      # eg. Allow the Interpreter REPL loop independent logging of anything
    PRIVATE BOOST_FILESYSTEM_LIB            # eg. reading file passed on with command line 
    PRIVATE BOOST_PROGRAM_OPTIONS_LIB       # eg. parsing commandline
)


# Version collision prevention
# Do this by comparing the strings in the variable contained in "compatible_version_var". 
# 
# Set the compatability string. 
# This can be anything, but the full package version makes accidentally 
# linking disimilar version impossible.
# 
# **note that this is the variable name to evaluate later, not the string itself 
# 
# The value of package_version_point is put together in the Utilities.cmake
#
set(compatible_version_var package_version_point)

###############################################################################
###
#   End Package customization area
###
###############################################################################
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME}")
  include("${CMAKE_CURRENT_SOURCE_DIR}/${EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME}")
endif()

epm_target_prep()

epm_target_add()

epm_target_configure()

# Outcommented LL for now during initial phases of Interpreter coding 
# Import_Supporting_Files()

epm_target_add_tests()

#################################
##
#  Handle the packaging and installation configuration
##

epm_target_install_prep()

epm_target_install()

# Outcommented LL for now during initial phases of Interpreter coding 
# Install_Supporting_Files()

epm_target_install_cmake_configure()
