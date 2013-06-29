/// 
///  @file  Interface_Input.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

EIR::Interface_Input::Interface_Input() : Internal_Rep_ptr(NULL) {}

EIR::Interface_Input::Interface_Input(EPB::Quest* const Internal_Rep_ptr_vpar) :
Internal_Rep_ptr(Internal_Rep_ptr_vpar) {}

Evolvix::Action_ID EIR::Interface_Input::Get_Action_ID() {
    Internal_Rep_ptr->add_action();
    return Next_Action_ID++;
}

void EIR::Interface_Input::Add_Affected_Part(const Action_ID Action_ID_vpar, const Part_ID Part_ID_vpar) {
    
    EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Consumed_ptr
        =  
        Internal_Rep_ptr->
        mutable_action(Action_ID_vpar)->
        mutable_specific()->
        mutable_does()->
        mutable_parttransformation_exponentialwaitingtime_forward()->
        add_part_consumed();
    
    Part_Consumed_ptr->mutable_part_id()->set_final_id(Part_ID_vpar);
}