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

# Small Parser version history so far:
#  0.4.0    2015-07-27  Independent 2015 Parser by Laurence Loewe, 
#                       Fresh start, integrating previous experiences.
#                       Goal: write a parser that satisfies simultaneously 
#                             LL1 (ANTLR 3.4) and OperatorPriority (PAPAGENO) grammars
#                             https://github.com/PAPAGENO-devels/papageno
#
#  0.3.0    2015-05-13  Independent Parser by Kurt and Tanner 
#  0.2.0    2014-11-31  Parser adaptations by Iratxo
#  0.1.0    2013-07-30  New LL* Parser by Laurence Loewe




###############################################################################
###
#   Start Package customization area. Most of the vars here can/should be changed.
###
###############################################################################

# Wipe out version variables if necessary
cmake_policy(SET CMP0048 NEW)

# Silence quoted variable warning
cmake_policy(SET CMP0054 NEW)

# Set the package name if necessary
if(NOT package_name)
    set(package_name Generated_Parser)
endif()

# Set the package type. Must be either 'library' or 'executable'
set(package_type    library)

# Set the locations of the source files relative to this CMakeLists.txt file
set(source_dir  source)
set(include_dir include)
set(grammar_dir grammar_files)
set(test_dir    test)

set(package_bin_path            ${EVOLVIX_BIN_ROOT})
set(package_lib_path            ${EVOLVIX_LIB_ROOT})
set(package_archive_path        ${EVOLVIX_LIB_ROOT})
set(package_header_rel_path     ${EVOLVIX_HEADER_DIR_NAME}/${package_name})

# Use these to set the version. The package command will set the CMake version vars
set(package_major_version   0)
set(package_minor_version   4)
set(package_patch_version   0)
set(package_release_version 0)
set(package_merge_version   0)

# List the link libraries here so it's easier to set up a package
set(package_link_libraries
    PUBLIC ANTLR_CPP_3_4
    
    PUBLIC Evolvix_Core_Library_0_1_0   # using EEE_Text to capture output of parser
    
#?    PRIVATE Logger_Lib                # Logging in the E core library, not here...
#     PRIVATE MUPARSER_LIB
)

# Set the compatability string. This can be anything, but the full package version makes accidentally linking disimilar version impossible
# **note that this is the variable name to evaluate later, not the string itself 
set(compatible_version_var package_version_point)

###############################################################################
###
#   End Package customization area
###
###############################################################################
if(  EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME}")
    include("${CMAKE_CURRENT_SOURCE_DIR}/${EPM_PACKAGE_SPECIFIC_MACROS_FILE_NAME}")
endif()

epm_target_prep()
    
    # This macro in the special package specific macro generates the ANTLR cpp parser.
    Generate_Parser_Source()
    
    # TODO LL or Seth
    # Here should be a macro that runs the Operator Priority grammar generation 
    # Both Parser generators should print to screen and to log file
    

epm_target_add()

epm_target_configure()

# Include the libraries header files for building and for consuming packages
# 
# This is where the ANTLR headers go, as they expect to point to themselves.
# The generated cpp files need to point exactly to where they live.
#
target_include_directories(${target_name} PUBLIC
      "$<BUILD_INTERFACE:${abs_header_dir}>"
    "$<INSTALL_INTERFACE:${include_dir}/${package_header_rel_path}>"
)

epm_target_add_tests()

#################################
##
#  Handle the packaging and installation configuration
##

epm_target_install_prep()

epm_target_install()

epm_target_install_cmake_configure()

