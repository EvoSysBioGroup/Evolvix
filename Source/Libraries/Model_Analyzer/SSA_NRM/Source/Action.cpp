/// 
///  @file  Action.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding 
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

#include <Evolvix_Headers/Model_Analyzer/SSA_NRM/action.hpp>

namespace NRM = ::Evolvix::Analyzers::NRM;
namespace E   = ::Evolvix;

NRM::Action::Action() {
    throw E::Worker_Exception("Attempted to create an Action with the default constructor.");
}

NRM::Action::Action(const Evolvix::Action_ID ID_vpar) {
    id = ID_vpar;
    Propensity_Function.DefineFun("nCr", nCr, false);
    Propensity_Function.SetExpr("");
    propensity = NAN;
}

NRM::Action::~Action() {}

double NRM::Action::Propensity() const {
    return propensity;
}

Evolvix::Action_ID NRM::Action::ID() const {
    return id;
}

void NRM::Action::Add_Affected_Part(NRM::Part* affected_part_ptr, double net_change) {
    //push_back copies Affected_Part_Info_rpar into the vector, so passing by reference is ok
    Affected_Parts.push_back(std::pair<NRM::Part*, double>(affected_part_ptr, net_change));

    IDs_Of_Affected_Parts.insert(affected_part_ptr->ID());
}

std::vector<Evolvix::Part_ID> NRM::Action::Get_Affected_Parts() const {
    std::vector<Evolvix::Part_ID> IDs_Of_Affected_Parts;
    return IDs_Of_Affected_Parts;
}


void NRM::Action::Update_Propensity() {
    try {
        propensity = Propensity_Function.Eval();
    } catch(mu::Parser::exception_type &Exception) {
        std::stringstream Msg;
        Msg
        << "Could not evaluate the propensity function." << std::endl
        << Exception.GetMsg() << std::endl
        << "Action: " << ID() << std::endl
        << "Function: " << Propensity_Function.GetExpr();
        
        throw E::Worker_Exception(Msg.str());
    }

    if (propensity < 0 || std::isinf(propensity)) {
        std::stringstream Msg;
        Msg
        << "The Propensity function returned an invalid value." << std::endl
        << "Function: " << Propensity_Function.GetExpr() << std::endl
        << "Returned: " << propensity;
        
        throw E::Worker_Exception(Msg.str());
    }
}

void NRM::Action::Set_Propensity_Function(const std::string& Expression_rpar,
                                          std::vector<NRM::Part>& Parts_rpar,
                                          const std::vector<std::string>& Memo_IDs_rpar) {
    Propensity_Function.SetExpr(Expression_rpar);
    Link_Variables_To_Amounts(Parts_rpar,
                              Memo_IDs_rpar);
    Update_Propensity();
}

void NRM::Action::Link_Variables_To_Amounts(std::vector<NRM::Part>& Parts_rpar,
                                            const std::vector<
                                                std::string
                                            >& Memo_IDs_rpar) {
    ::mu::varmap_type Variables;
    
    try {
        Variables = Propensity_Function.GetUsedVar();
    } catch(const mu::Parser::exception_type& Ex_rpar) {
        std::stringstream Msg;
        Msg
        << "Could not parse the variables." << std::endl
        << Ex_rpar.GetMsg() << std::endl
        << "Function: " << Propensity_Function.GetExpr();
        
        throw Worker_Exception(Msg.str());
    }
    
    for (const auto Var_it : Variables ) {
        std::string Memo_ID = Var_it.first;
        
        //needs to be defined outside of the try-catch block
        //otherwise ID goes out out scope, and Parts_rpar[ID] doesn't work
        Part_ID ID;
        try {
            ID = Analyzers::translateMemoID(Memo_ID, Memo_IDs_rpar);
        } catch(const Worker_Exception& Ex_rpar) {
            std::stringstream Msg;
            Msg
            << Ex_rpar.what() << std::endl
            << "Function: " << Propensity_Function.GetExpr() << std::endl;
            
            throw Worker_Exception(Msg.str());
        }
        
        for (const auto part : Parts_rpar) {
            if (part.ID() == ID) {
                double* Part_Amount_ptr = Parts_rpar[part.ID()].Get_Amount_ptr();
                Propensity_Function.DefineVar(Memo_ID, Part_Amount_ptr);
            }
        }
    }
}

mu::Parser NRM::Action::Get_Propensity_Function() {
    return Propensity_Function;
}