#
#  @file  Evolvix_Version.cmake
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




#   EVOLVIX_VERSION_MAJOR   "0"     version     # Signifies incompatabilities between version   // like TT (or so we thought....) in reality more RR
#   EVOLVIX_VERSION_MINOR   "3"     release     # Signficant changes, enough for production release, but compatability is guaranteed
#   EVOLVIX_VERSION_PATCH   "1"     patch       # Bug fixes and minor modifications to existing features
#   EVOLVIX_VERSION_RELEASE "7"     # 0=DEV, 1-3=ALPHA1-3, 4-6=BETA1-3, 7=RC1, 8=RC2, 9=final production release
set(EVOLVIX_VERSION_MERGE   "1") # Every time an issue branch is merged into a dev- branch this should be incremented or set to "999" for a public release (this value can be changed below)






set(EVOLVIX_VERSION_MAJOR   "0") # Signifies incompatabilities between version
set(EVOLVIX_VERSION_MINOR   "4") # Signficant changes, enough for production release, but compatability is guaranteed
set(EVOLVIX_VERSION_PATCH   "0") # Bug fixes and minor modifications to existing features
set(EVOLVIX_VERSION_RELEASE "0") # 0=DEV, 1-3=ALPHA1-3, 4-6=BETA1-3, 7=RC1, 8=RC2, 9=final production release
set(EVOLVIX_VERSION_MERGE   "1") # Every time an issue branch is merged into a dev- branch this should be incremented or set to "999" for a public release (this value can be changed below)

set(EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE "999") # This is the value to set EVOLVIX_VERSION_MERGE to when releasing publicly

# Build the version strings
set(EVOLVIX_VERSION_PUBLIC  "${EVOLVIX_VERSION_MAJOR}.${EVOLVIX_VERSION_MINOR}.${EVOLVIX_VERSION_PATCH}")
set(EVOLVIX_VERSION_FULL    "${EVOLVIX_VERSION_PUBLIC}.${EVOLVIX_VERSION_RELEASE}.${EVOLVIX_VERSION_MERGE}")

if("${EVOLVIX_VERSION_RELEASE}" STREQUAL "9")
    set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}")
else()
    if ("${EVOLVIX_VERSION_RELEASE}" STREQUAL "0")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}_(DEV")
    elseif (${EVOLVIX_VERSION_RELEASE} LESS 4)
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}_(ALPHA${EVOLVIX_VERSION_RELEASE}")
    elseif (${EVOLVIX_VERSION_RELEASE} LESS 7)
        math(EXPR beta_version ${EVOLVIX_VERSION_RELEASE}-3)
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}_(BETA${beta_version}")
    elseif (${EVOLVIX_VERSION_RELEASE} LESS 9)
        math(EXPR rc_version ${EVOLVIX_VERSION_RELEASE}-6)
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_PUBLIC}_(RC${rc_version}")
	else()
		message(FATAL_ERROR "Version release: \"${EVOLVIX_VERSION_RELEASE}\" is not recognized.  This value must be a single, numeric digit.")
    endif()

    # Check to see if this is the final public release (999).  If not, then put the MERGE version so we know exactly which commit this came from
    if("${EVOLVIX_VERSION_MERGE}" STREQUAL "999")
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_DISPLAY})")
    else()
        set(EVOLVIX_VERSION_DISPLAY "${EVOLVIX_VERSION_DISPLAY}-${EVOLVIX_VERSION_MERGE})")
    endif()
endif()
