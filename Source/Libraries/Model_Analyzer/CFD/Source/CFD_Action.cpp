/// 
///  @file  CFD_Action.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 9/23/13  Authors and contributors as listed in the corresponding 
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

#include <Evolvix_Headers/Model_Analyzer/CFD/CFD_Action.hpp>

namespace EMA = ::Evolvix::Model_Analyzer;
namespace E   = ::Evolvix;

EMA::CFD_Action::CFD_Action() {
    throw E::Worker_Exception("Attempted to create a CFD_Action with the default constructor.");
}

EMA::CFD_Action::CFD_Action(const Evolvix::Action_ID ID_vpar,
                            boost::shared_ptr<E::Random_Number_Generator> RNG_ptr_vpar)
: ID(ID_vpar),
  Poisson_Processes(std::make_tuple<>(Poisson_Process(RNG_ptr_vpar),
                                      Poisson_Process(RNG_ptr_vpar),
                                      Poisson_Process(RNG_ptr_vpar))) {
    Propensity_Functions.first.DefineFun("nCr", nCr, false);
    Propensity_Functions.first.SetExpr("");
    
    Propensity_Functions.second.DefineFun("nCr", nCr, false);
    Propensity_Functions.second.SetExpr("");
}

EMA::CFD_Action::~CFD_Action() {}

void EMA::CFD_Action::Reset(double Current_Time_vpar) {
    std::get<0>(Poisson_Processes).Reset();
    std::get<1>(Poisson_Processes).Reset();
    std::get<2>(Poisson_Processes).Reset();
    Update_Event_Times(Current_Time_vpar);
}

double EMA::CFD_Action::Get_Next_Event_Time() const {
    double Min_Time = 0;
    Min_Time = std::min(std::get<0>(Poisson_Processes).Get_Next_Event_Time(),
                        std::get<1>(Poisson_Processes).Get_Next_Event_Time());
    
    Min_Time = std::min(Min_Time,
                        std::get<2>(Poisson_Processes).Get_Next_Event_Time());
    return Min_Time;
}

Evolvix::Action_ID EMA::CFD_Action::Get_ID() const {
    return ID;
}

void EMA::CFD_Action::Execute() {
    size_t Index_Min_Po_Proc = 0;
    Poisson_Process* Min_Po_Proc_ptr = &std::get<0>(Poisson_Processes);
    double Min_Time = Min_Po_Proc_ptr->Get_Next_Event_Time();
    
    if(std::get<1>(Poisson_Processes).Get_Next_Event_Time() < Min_Time) {
        Index_Min_Po_Proc = 1;
        Min_Po_Proc_ptr = &std::get<1>(Poisson_Processes);
        Min_Time = Min_Po_Proc_ptr->Get_Next_Event_Time();
    }
    if(std::get<2>(Poisson_Processes).Get_Next_Event_Time() < Min_Time) {
        Index_Min_Po_Proc = 2;
        Min_Po_Proc_ptr = &std::get<2>(Poisson_Processes);
        Min_Time = Min_Po_Proc_ptr->Get_Next_Event_Time();
    }
    
    Min_Po_Proc_ptr->Go_To_Next_Event();
    std::vector<E::uint32> Which_Parts;    
    switch(Index_Min_Po_Proc) {
        case 0:
			Which_Parts.push_back(1);
			Which_Parts.push_back(2);
            Update_Amounts_Of_Parts(Which_Parts);
            break;
        case 1:
			Which_Parts.push_back(1);
            Update_Amounts_Of_Parts(Which_Parts);
            break;
        case 2:
			Which_Parts.push_back(2);
            Update_Amounts_Of_Parts(Which_Parts);
            break;
        default: //should not reach the default case
            assert(false);
    }
}

void EMA::CFD_Action::Update_Amounts_Of_Parts(const std::vector<E::uint32>& Which_Parts_rpar) {
    for(auto Parts_And_Stoich : Affected_Parts) {
        for(auto Index : Which_Parts_rpar) {
            CFD_Part* Part_ptr = nullptr;
            double Net_Change = std::get<2>(Parts_And_Stoich);
            
            switch (Index) {
                case 1:
                    Part_ptr = std::get<0>(Parts_And_Stoich);
                    break;
                case 2:
                    Part_ptr = std::get<1>(Parts_And_Stoich);
                    break;
                default: //should never reach the default case
                    assert(false);
            }
            Part_ptr->Change_Amount(Net_Change);
            assert(Part_ptr->Get_Amount() >= 0);
        }
    }
}

void EMA::CFD_Action::Add_Affected_Part(CFD_Part* const Part_1_ptr_vpar,
                                        CFD_Part* const Part_2_ptr_vpar,
                                        const double Stoich_vpar) {
    
    assert(Part_1_ptr_vpar->Get_ID() == Part_2_ptr_vpar->Get_ID());
    assert(Part_1_ptr_vpar != Part_2_ptr_vpar);

    Affected_Parts.push_back(std::make_tuple(Part_1_ptr_vpar,
                                             Part_2_ptr_vpar,
                                             Stoich_vpar));
}

std::vector<Evolvix::Part_ID> EMA::CFD_Action::Get_Affected_Parts() const {
    std::vector<Evolvix::Part_ID> IDs_Of_Affected_Parts;
    
    //Get the PartIDs from Affected_Parts; only uses the 1st part in the tuples.
    auto Pair_it = Affected_Parts.begin();
    for(; Pair_it != Affected_Parts.end(); ++Pair_it) {
        IDs_Of_Affected_Parts.push_back(std::get<0>(*Pair_it)->Get_ID());
    }
    return IDs_Of_Affected_Parts;
}

const std::pair<::mu::Parser, ::mu::Parser> EMA::CFD_Action::Get_Propensity_Functions() const {
    return Propensity_Functions;
}

void EMA::CFD_Action::Set_Propensity_Functions(const std::string Func_1_rpar,
                                               const std::string Func_2_rpar,
                                               
                                               std::vector<
                                                 std::pair<CFD_Part, CFD_Part>
                                                    >& Parts_rpar,
                                              
                                               const std::vector<
                                                    std::string
                                                    >& Memo_IDs_rpar) {
    Propensity_Functions.first.SetExpr(Func_1_rpar);
    Propensity_Functions.second.SetExpr(Func_2_rpar);
    Link_Variables_To_Amounts(Parts_rpar, Memo_IDs_rpar);
}

void EMA::CFD_Action::Link_Variables_To_Amounts(std::vector<
                                        std::pair<CFD_Part, CFD_Part>>
                                    & Parts_rpar,
                                    
                                    const std::vector<
                                        std::string
                                    >& Memo_IDs_rpar) {    
    ::mu::varmap_type Variables_1;
    ::mu::varmap_type Variables_2;
    
    try {
        //doesn't matter if we use 1st or 2nd Propensity_Function
        Variables_1 = Propensity_Functions.first.GetUsedVar();
        Variables_2 = Propensity_Functions.second.GetUsedVar();
        
        //check that the two propensity functions use the same variables
        ::mu::varmap_type::const_iterator Var1_it = Variables_1.begin();
        ::mu::varmap_type::const_iterator Var2_it = Variables_2.begin();
        
        assert(Variables_1.size() == Variables_2.size());
        for(; Var1_it != Variables_1.end(); ++Var1_it, ++Var2_it) {
            assert(std::string(Var1_it->first) ==
                   std::string(Var2_it->first));
        }
        
    } catch(const ::mu::Parser::exception_type& Ex_rpar) {
        std::stringstream Msg;
        Msg
        << "Could not parse the variables." << std::endl
        << Ex_rpar.GetMsg() << std::endl
        << "Function: " << Propensity_Functions.first.GetExpr();
        
        throw Worker_Exception(Msg.str());
    }
    
    ::mu::varmap_type::const_iterator Var_it = Variables_1.begin();
    for(; Var_it != Variables_1.end(); ++Var_it) {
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
            << "Function: " << Propensity_Functions.first.GetExpr() << std::endl;
            
            throw Worker_Exception(Msg.str());
        }
        
        double* Part_1_Amount_ptr = Parts_rpar[ID].first.Get_Amount_ptr();
        double* Part_2_Amount_ptr = Parts_rpar[ID].second.Get_Amount_ptr();
        
        Propensity_Functions.first.DefineVar(Memo_ID, Part_1_Amount_ptr);
        Propensity_Functions.second.DefineVar(Memo_ID, Part_2_Amount_ptr);
    }
}

void EMA::CFD_Action::Update_Event_Times(double Current_Global_Time_vpar) {
    double First_Prop  = Evaluate_Propensity(Propensity_Functions.first);
    double Second_Prop = Evaluate_Propensity(Propensity_Functions.second);
    
    if(First_Prop < Second_Prop) {
        std::get<0>(Poisson_Processes).
        Update_Next_Event_Time(First_Prop,
                               Current_Global_Time_vpar);
        
        std::get<1>(Poisson_Processes).
        Update_Next_Event_Time(0,
                               Current_Global_Time_vpar);
        
        std::get<2>(Poisson_Processes).
        Update_Next_Event_Time(Second_Prop - First_Prop,
                               Current_Global_Time_vpar);
    } else if(Second_Prop < First_Prop) {
        std::get<0>(Poisson_Processes).
        Update_Next_Event_Time(Second_Prop,
                               Current_Global_Time_vpar);
        
        std::get<1>(Poisson_Processes).
        Update_Next_Event_Time(First_Prop - Second_Prop,
                               Current_Global_Time_vpar);
        
        std::get<2>(Poisson_Processes).
        Update_Next_Event_Time(0,
                               Current_Global_Time_vpar);
    } else { //First_Prop and Second_Prop are equal
        std::get<0>(Poisson_Processes).
        Update_Next_Event_Time(First_Prop,
                               Current_Global_Time_vpar);
        
        std::get<1>(Poisson_Processes).
        Update_Next_Event_Time(0,
                               Current_Global_Time_vpar);
        
        std::get<2>(Poisson_Processes).
        Update_Next_Event_Time(0,
                               Current_Global_Time_vpar);
    }
}

double EMA::CFD_Action::Evaluate_Propensity(::mu::Parser& Propensity_Func_rpar) const {
    double Propensity = std::numeric_limits<double>::signaling_NaN();
    
    try {
        Propensity  = Propensity_Func_rpar.Eval();
    } catch(mu::Parser::exception_type& Exc_rpar) {
        std::stringstream Msg;
        Msg
        << "Could not evaluate the propensity function." << std::endl
        << Exc_rpar.GetMsg() << std::endl
        << "Action: " << Get_ID() << std::endl
        << "Function: " << Propensity_Func_rpar.GetExpr();
        
        throw E::Worker_Exception(Msg.str());
    }
    
    if(Propensity < 0 || !boost::math::isfinite(Propensity)) {
        std::stringstream Msg;
        Msg
        << "Propensity function returned an invalid value." << std::endl
        << "Function: " << Propensity_Func_rpar.GetExpr() << std::endl
        << "Returned: " << Propensity;
        
        throw E::Worker_Exception(Msg.str());
    }
    
    return Propensity;
}

