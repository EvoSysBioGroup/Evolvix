/// 
///  @file  Mock_Interface_Output.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 7/19/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////

#ifndef Evolvix_Mock_Interface_Output_hpp
#define Evolvix_Mock_Interface_Output_hpp

#include "gmock/gmock.h"
#include "Evolvix_Headers/Internal_Rep.hpp"


#include <Evolvix_Headers/Logger.hpp>
//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG(Severity) << "Severity_Log Call_from_FunctionNameID: Logged_Message_saying";
//  with these Severity level-macro's for messages: 
//      DEBUG or INFO or WARNING or ERROR or CRITICAL 
//
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.



namespace Evolvix {
namespace Internal_Rep {
    class Mock_Interface_Output : public Evolvix::Internal_Rep::Interface_Output {
    public:
        //get time info
        MOCK_CONST_METHOD0(Get_EIR__Time__Simulation_Start, double());
        MOCK_CONST_METHOD0(Get_EIR__Time__Simulation_Stop, double());
        
        //get part info
        MOCK_CONST_METHOD0(Get_EIR__Part__ID_Maximal, Evolvix::Part_ID());
        MOCK_CONST_METHOD1(Get_EIR__Part__Amount_Initial, double(const Evolvix::Part_ID));
        
        //get action info
        MOCK_CONST_METHOD0(Get_EIR__Action__ID_Maximal, Evolvix::Action_ID());
        MOCK_CONST_METHOD1(Get_EIR__Action__AffectedBy_Part__ID, std::vector<Part_ID>(Evolvix::Action_ID));
        MOCK_CONST_METHOD2(Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction, double(Evolvix::Action_ID, Evolvix::Part_ID));
        MOCK_CONST_METHOD0(Get_EIR__Part_Memo_IDs, std::vector<std::string>());
        MOCK_CONST_METHOD1(Get_EIR__Action__PropensityFunction_MuParserString, std::string(Evolvix::Action_ID));
        
        //get info for propensity dependencies
    };
}
}

#endif
