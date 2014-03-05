# 
#  @file  Version.vars
#  
#  Licensing of this file is governed by the Evolvix Contributors License Agreement 
#  as described at http://evolvix.org/intro/legal
# 
#  The license chosen for this file is the BSD-3-Clause 
#  ( http://opensource.org/licenses/BSD-3-Clause ):
#  
#  Copyright (c) 12/17/2013  Authors and contributors as listed in the corresponding 
#                code repository of this file and associated organizations if applicable.
#                All rights reserved.
#////////////////////////////////////////////////////////////////////////////////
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
#////////////////////////////////////////////////////////////////////////////////
#  @todo      none
#  @bug       none
#////////////////////////////////////////////////////////////////////////////////
#  @brief     none
#  @details   none
#////////////////////////////////////////////////////////////////////////////////


#!!!! These should only be changed in Version.cmake.in
#!!!! If you change them in Version.cmake, they will not be committed
set(EVOLVIX_VERSION_MAJOR   "0") # Signifies incompatabilities between version
set(EVOLVIX_VERSION_MINOR   "2") # Signficant changes, enough for production release, but compatability is guaranteed
set(EVOLVIX_VERSION_PATCH   "0") # Bug fixes and minor modifications to existing features
set(EVOLVIX_VERSION_RELEASE "2") # 0=DEV, 1=ALPHA, 2=BETA, 3=RC1, 4=RC2, ... , 8=RC6, 9=final production release
set(EVOLVIX_VERSION_MERGE   "0") # Every time an issue branch is merged into a dev- branch this should be incremented or set to "999" for a public release (this value can be changed below)


set(EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE "999") # This is the value to set EVOLVIX_VERSION_MERGE to when releasing publicly

# Build the version strings
set(EVOLVIX_VERSION_PUBLIC  "${EVOLVIX_VERSION_MAJOR}.${EVOLVIX_VERSION_MINOR}.${EVOLVIX_VERSION_PATCH}")
set(EVOLVIX_VERSION_FULL    "${EVOLVIX_VERSION_PUBLIC}.${EVOLVIX_VERSION_RELEASE}.${EVOLVIX_VERSION_MERGE}")

if("${EVOLVIX_VERSION_RELEASE}" STREQUAL "9")
    set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}")
else()
    if ("${EVOLVIX_VERSION_RELEASE}" STREQUAL "0")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC} (DEV")
    elseif ("${EVOLVIX_VERSION_RELEASE}" STREQUAL "1")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC} (ALPHA")
    elseif ("${EVOLVIX_VERSION_RELEASE}" STREQUAL "2")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC} (BETA")
    else ()
        math(EXPR rc_version ${EVOLVIX_VERSION_RELEASE}-2)
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC} (RC${rc_version}")
    endif()

    # Check to see if this is the final public release (999).  If not, then put the MERGE version so we know exactly which commit this came from
    if("${EVOLVIX_VERSION_MERGE}" STREQUAL "999")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_DISPLAY})")
    else()
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_DISPLAY}-${EVOLVIX_VERSION_MERGE})")
    endif()
endif()

set(EVOLVIX_VERSION_HEADER_TEMPLATE "/Users/kurt/repos/Evolvix/Cmake/../Source/Evolvix_Headers/Version.hpp.in")
set(EVOLVIX_VERSION_HEADER          "/Users/kurt/repos/Evolvix/Cmake/../Source/Evolvix_Headers/Version.hpp")


