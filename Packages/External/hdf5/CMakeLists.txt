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

# Tell hdf5 that it's not alone
set (HDF5_EXTERNALLY_CONFIGURED ON)

# Tell hdf5 to not install anything
# Otherwise, it will end up in the cpack bundle
set(HDF5_INSTALL_NO_DEVELOPMENT ON)

# Export configuration to this export variable
set (HDF5_EXPORTED_TARGETS "evolvix-targets")

# Hide warnings so we don't need to see them usually
if(NOT EVOLVIX_SHOW_ALL_WARNINGS)
    set(HDF5_DISABLE_COMPILER_WARNINGS ON)
else()
    set(HDF5_ENABLE_ALL_WARNINGS ON)
endif()

# Tell hdf5 to use zlib and szip
set(HDF5_ENABLE_Z_LIB_SUPPORT ON)
set(HDF5_ENABLE_SZIP_SUPPORT  ON)
set(HDF5_LIB_DEPENDENCIES szip zlib)
 
# Add the HDF5 project
add_subdirectory ("${CMAKE_CURRENT_SOURCE_DIR}/hdf5-1.8.14")

set_property(TARGET hdf5
    APPEND PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${EVOLVIX_BUILD_HDF5_DIR}/hdf5-1.8.14"
)


