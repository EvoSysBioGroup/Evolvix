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

#include <Evolvix_Headers/Model_Analyzer/SSA_SDM/Action.hpp>

namespace EMA = ::Evolvix::Model_Analyzer;
namespace E   = ::Evolvix;

EMA::Action::Action() {
    throw E::Worker_Exception("Attempted to create an Action with the default constructor.");
}

EMA::Action::Action(const E::Action_ID ID_vpar) {
    ID = ID_vpar;
    Propensity_Function.DefineFun("nCr", nCr, false);
    Propensity_Function.SetExpr("");
    Propensity = NAN;
}

EMA::Action::~Action() {}

double EMA::Action::Get_Propensity() const {
    return Propensity;
}

E::Action_ID EMA::Action::Get_ID() const {
    return ID;
}

void EMA::Action::Execute() {
    std::vector<std::pair<Part*, double>>::iterator Pair_it = Affected_Parts.begin();
    for(; Pair_it != Affected_Parts.end(); ++Pair_it) {
        Part* Part_ptr = Pair_it->first;
        double Net_Change = Pair_it->second;
        Part_ptr->Change_Amount(Net_Change);
    }
}

void EMA::Action::Update_Propensity() {
    
//////// This is how we can make all this faster....  for simple products... Brackets need a Tree
//    Propensity = Rate;
//    for(const auto& Pair : Affected_Parts) {
//        if(Pair.second < 0) Propensity *= nCr(Pair.first->Get_Amount(), -1*Pair.second);
//    }
    
    
    // Try finding a way without the "try" may speed up  (no local context needed!)
    // We could pre-test all expressions before actually using them.
    try {
        Propensity = Propensity_Function.Eval();
    } catch(mu::Parser::exception_type &Exception) {
        std::stringstream Msg;
        Msg
        << "Could not evaluate the propensity function." << std::endl
        << Exception.GetMsg() << std::endl
        << "Action: " << Get_ID() << std::endl
        << "Function: " << Propensity_Function.GetExpr();
        
        throw E::Worker_Exception(Msg.str());
    }

    if(Propensity < 0 || !boost::math::isfinite(Propensity)) {
        std::stringstream Msg;
        Msg
        << "The Propensity function returned an invalid value." << std::endl
        << "Function: " << Propensity_Function.GetExpr() << std::endl
        << "Returned: " << Propensity;
        
        throw E::Worker_Exception(Msg.str());
    }
}

void EMA::Action::Update_Previous_Time_Step_Part_Amounts() {
    std::vector<std::pair<Part*, double>>::iterator Pair_it = Affected_Parts.begin();
    for(; Pair_it != Affected_Parts.end(); ++Pair_it) {
        Pair_it->first->Update_Previous_Amount();
    }
}

void EMA::Action::Add_Affected_Part(const std::pair<Part*, double>&  Affected_Part_Info_rpar) {
    //push_back copies Affected_Part_Info_rpar into the vector, so passing by reference is ok
    Affected_Parts.push_back(Affected_Part_Info_rpar);
}

std::vector<std::pair<EMA::Part*, double>>& EMA::Action::Get_Affected_Parts() {
    return Affected_Parts;
}

void EMA::Action::Set_Propensity_Function(const std::string& Expression_rpar,
                                          std::vector<Part>& Parts_rpar,
                                          const std::vector<std::string>& Memo_IDs_rpar) {
    Propensity_Function.SetExpr(Expression_rpar);
    Link_Variables_To_Amounts(Parts_rpar,
                              Memo_IDs_rpar);
    Update_Propensity();
}

void EMA::Action::Link_Variables_To_Amounts(std::vector<Part>& Parts_rpar,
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
    
    ::mu::varmap_type::const_iterator Var_it = Variables.begin();
    for(; Var_it != Variables.end(); ++Var_it) {
        std::string Memo_ID = Var_it->first;
        
        //needs to be defined outside of the try-catch block
        //otherwise ID goes out out scope, and Parts_rpar[ID] doesn't work
        Part_ID ID;
        try {
            ID = EMA::Translate_Memo_ID(Memo_ID, Memo_IDs_rpar);
        } catch(const Worker_Exception& Ex_rpar) {
            std::stringstream Msg;
            Msg
            << Ex_rpar.what() << std::endl
            << "Function: " << Propensity_Function.GetExpr() << std::endl;
            
            throw Worker_Exception(Msg.str());
        }
        
        double* Part_Amount_ptr = Parts_rpar[ID].Get_Amount_ptr();
        Propensity_Function.DefineVar(Memo_ID, Part_Amount_ptr);
    }
}

mu::Parser EMA::Action::Get_Propensity_Function() {
    return Propensity_Function;
}

void EMA::Action::Set_Rate(double Rate_vpar) {
    Rate = Rate_vpar;
}