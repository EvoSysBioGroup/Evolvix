#
#  @file  README.txt
#
#  Licensing of this file is governed by the Evolvix Contributors License Agreement
#  as described at http://evolvix.org/intro/legal
#
#  The license chosen for this file is the BSD-3-Clause
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#
#  Copyright (c) 2/18/14  Authors and contributors as listed in the corresponding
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


Using Cmake Scripts to Build Dependencies
=========================================

The cmake.in files in this folder are used to build the external dependencies during build time.
We chose not to build them during cmake meta-build time.

You can use the other *.cmake.in files here are a reference if you need to add a non-cmake
external dependency to the project.  You will also need to add a function to the Cmake/Evolvix_External_Dependencies.cmake
file in order for this to work.

The general idea is that the external dependency file:
1) sets up the external project target for the Evolvix project.  In addition to declaring the target, this include the name and locations of the output files from the external dependency, usually lib files.
2) Then it generates a *.cmake script (in Build dir) from a *.cmake.in file (this dir) for use in this environment during build time.  These *.cmake.in scripts contain @variables@ that Cmake can set in an output cmake script based on variables from the meta-build.  This is necessary since these scripts files do not have any access to the cmake cache when they are called during build time and must be hard coded during meta-build time.
3) Finally, during built time, the cmake scripts are run and build the external dependency.

The general sequence of the cmake build scripts is:

1) Determine if this is being run as debug or release, and 32 or 64 bit
2) Look for the libraries and headers files in case they already exist, in which case exit
3) Set up to build the external dependency.  This will be unique for each target, but make sure folders exist and build parameters are set
4) Build the external dependency
5) Move or copy headers or libs into the appropriate Build/Dependencies/ directories
6) Clean up

Use the other build scripts for reference, since they are all generally similar and will most likely have all the commands and variables you will need.

