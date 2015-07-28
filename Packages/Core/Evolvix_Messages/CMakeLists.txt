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


### History of Evolvix_Messages
#   These Messages are essentially the ProtocolBuffer data structures in Evolvix 
#   that carry the parsed and transformed content of models to the workers.
#   They were called by many different names, including   
#       QuestProto, EIR, Evolvix_Internal_Representation, Evolvix_IntRep, etc. 
#
#   In the 2015 redesign the Evolvix_Messages   became synonymous with 
#   those ProtocolBuffer Messages that were easier to hard-code as part of 
#   the Evolvix_Core_Library to make parsing etc easier, than to build them up  
#   from the HDF5 basics that are used otherwise. 
#
#   The following earlier representations are kept in the Package purely for reference.
# 
#    0.1.0   Laurence Loewe 2013 hasty prototypic Evolvix_IntRep (functional version now in QuestProto)
#    0.2.0   Iratxo Flores-Lorca 2014 improved generalized prototypic Evolvix_IntRep (see QuestProto)
#    0.3.0   Evolvix_Messages, 2015 by Laurence Loewe, complete re-write based on previous experiences.



set(package_name Evolvix_Messages)

# Set this value to whatever version string you want to be the default version for this package
set(package_default_version 0.3.0)

Detect_Versions("${CMAKE_CURRENT_SOURCE_DIR}" Detected_Versions)

Add_Versions(Detected_Versions)
