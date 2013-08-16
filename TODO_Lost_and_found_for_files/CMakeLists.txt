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
    include("${CMAKE_SOURCE_DIR}/../../../../CMake/Evolvix_Global_Config.cmake")
    include(Evolvix_External_Dependencies)
    include(Evolvix_Utilities)
    
    include_directories("${EVOLVIX_SOURCE_DIR}")
    include_directories("${EVOLVIX_BUILD_DEPS_DIR}/include")
endif()


#######
#include all of the headers
# include the main include files as well
include_directories ("${ROOT_DIR}/Source/")

# Make sure the compiler can find include files from the Protocol Buffers library    
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/ProtocolBuffers/protobuf-2.4.1/include/") 

# include Protocol Buffers output
include_directories ("${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/automatic_output/") 

# Make sure the compiler can find include files from our Boost library. 
include_directories ("${ROOT_DIR}/Source/Dependencies/Free/boost/boost_1_51_0/")



########
#gather all the source code for the library
set (Evolvix_InternalFormat_Library_Sources 
		
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.cpp"

# Wrapper Classes that hide the ProtocolBuffer classes
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.h"

"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Action.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Part.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Law.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Query_TimeSeriesCount.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Data_Variable.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__Task.cpp"
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.h"
"${ROOT_DIR}/Source/Libraries/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat__Table__WorkUnit.cpp"

# One manual header that includes all automatically generated header files
"${ROOT_DIR}/Source/Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Proto.h"


# The Automatically generated ProtocolBuffer classes
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Part.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Part.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Law.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Law.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Link_Action_To_Part.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Link_Action_To_Part.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Action.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Model_Action.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Query.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Query.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Query_TimeSeriesCount.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Query_TimeSeriesCount.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Data_Variable.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Data_Variable.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Task.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__Task.pb.cc"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__WorkUnit.pb.h"
"${ROOT_DIR}/Build/Autogenerated_Code/Evolvix_ProtocolBuffers/Evolvix_Proto__WorkUnit.pb.cc"
)

#Construct the library
add_library(Evolvix_InternalFormat_Library ${Evolvix_InternalFormat_Library_Sources} )