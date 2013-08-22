/// 
///  @file  SSA_SDM.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/19/13  Authors and contributors as listed in the corresponding 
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

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM.hpp"

namespace EMA = ::Evolvix::Model_Analyzer;

EMA::SSA_SDM::SSA_SDM() {
    RNG = Random_Number_Generator();
}

EMA::SSA_SDM::~SSA_SDM() {}

void EMA::SSA_SDM::Initialize(const Internal_Rep::Interface_Output& Interface_rpar) {
    /// \todo Set the RNG from outside the SSA_SDM simulator
    RNG = Random_Number_Generator();
    std::ifstream Dev_Random("/dev/urandom", std::ios::in|std::ios::binary);
    
    //read a 32 byte block
    int Block;
    Dev_Random.read((char*)&Block, sizeof(int));
    RNG.Seed(Block);
    
    Time_Current = Interface_rpar.Get_EIR__Time__Simulation_Start();
    Time_Stop = Interface_rpar.Get_EIR__Time__Simulation_Stop();
    
    Initialize_Parts(Interface_rpar);
    Initialize_Actions(Interface_rpar);
    Initialize_Propensity_Dependencies(Interface_rpar.Get_EIR__Part_Memo_IDs());
}

void EMA::SSA_SDM::Initialize_Parts(const Internal_Rep::Interface_Output& Interface_rpar) {
    for(Part_ID ID = 0; ID < Interface_rpar.Get_EIR__Part__ID_Maximal(); ++ID) {
        Parts.push_back(Part(ID));
        
        //check that the part amount exists in the internal representation
        Parts.back().Change_Amount(Interface_rpar.Get_EIR__Part__Amount_Initial(ID));
        Parts.back().Update_Previous_Amount();
    }
    
    if(Parts.size() == 0) {
        throw Worker_Exception("Zero parts in the Evolvix internal representation");
    }
    //assert(Parts.size() > 0)
}

void EMA::SSA_SDM::Initialize_Actions(const Internal_Rep::Interface_Output& Interface_rpar) {
    for(Action_ID ID = 0; ID < Interface_rpar.Get_EIR__Action__ID_Maximal(); ++ID) {
        Actions.push_back(Action(ID));
    }
    
    if(Actions.size() == 0) {
        throw Worker_Exception("Zero actions in the Evolvix internal representation.");
    }
    //assert(Actions.size() > 0)
    
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        Sorted_Actions.push_back(&(*Action_it));
    }
    Initialize_Affected_Parts(Interface_rpar);
    Initialize_Propensities(Interface_rpar);
}

void EMA::SSA_SDM::Initialize_Affected_Parts(const Internal_Rep::Interface_Output& Interface_rpar) {
    for(std::vector<Action>::iterator Action_it = Actions.begin(); Action_it != Actions.end(); ++Action_it) {
        std::vector<Part_ID> Affected_Parts_Internal_Rep = Interface_rpar.Get_EIR__Action__AffectedBy_Part__ID(Action_it->Get_ID());
        std::vector<Part_ID> Current_Parts_Added;
        
        std::vector<Part_ID>::const_iterator Part_ID_it = Affected_Parts_Internal_Rep.begin();
        for(; Part_ID_it != Affected_Parts_Internal_Rep.end(); ++Part_ID_it) {
            //Check if the Part was already added to Affected_Parts
            if(std::find(Current_Parts_Added.begin(), Current_Parts_Added.end(), *Part_ID_it) == Current_Parts_Added.end()) {
                Current_Parts_Added.push_back(*Part_ID_it);
                Part* Affected_Part_ptr = &Parts[*Part_ID_it];
                double Net_Change = Interface_rpar.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(Action_it->Get_ID(), *Part_ID_it);
                if(Net_Change != 0) Action_it->Add_Affected_Part(std::pair<Part*, double>(Affected_Part_ptr, Net_Change));
            }
        }
    }
}

void EMA::SSA_SDM::Initialize_Propensities(const Internal_Rep::Interface_Output& Interface_rpar) {
    //the index of the Memo_ID strings corresponds to a Part_ID
    const std::vector<std::string> Memo_IDs = Interface_rpar.Get_EIR__Part_Memo_IDs();
    Total_Propensity = 0;
    
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        //create the Propensity Function and set its expression
        std::string Propensity_Expression = Interface_rpar.Get_EIR__Action__PropensityFunction_MuParserString(Action_it->Get_ID());
        mu::Parser Propensity_Function;
        
        try {
            Propensity_Function.DefineFun("nCr", nCr);
            Propensity_Function.SetExpr(Propensity_Expression);
            Link_Variables_To_Amounts(Propensity_Function, Memo_IDs);
            Action_it->Set_Propensity_Function(Propensity_Function);
            Action_it->Update_Propensity();
        } catch(const mu::Parser::exception_type& Ex_rpar) {
            std::stringstream Msg;
            Msg
            << "Could not evaluate the propensity function of Action "
            << Action_it->Get_ID() << std::endl
            << "Function: " << Propensity_Function.GetExpr() << std::endl
            << Ex_rpar.GetMsg() << std::endl;
            
            throw Evolvix::Worker_Exception(Msg.str());
        }
            
        Update_Total_Propensity(Action_it->Get_Propensity(), 0);
    }
}

void EMA::SSA_SDM::Link_Variables_To_Amounts(mu::Parser& Propensity_Function_rpar, const std::vector<std::string>& Memo_IDs_rpar) {
    mu::varmap_type Variables = Propensity_Function_rpar.GetUsedVar();
    mu::varmap_type::const_iterator Var_it = Variables.begin();
    for(; Var_it != Variables.end(); ++Var_it) {
        std::string Memo_ID = Var_it->first;
        Part_ID ID = Translate_Memo_ID(Memo_ID, Memo_IDs_rpar);
        double* Part_Amount_ptr = Parts[ID].Get_Amount_ptr();
        Propensity_Function_rpar.DefineVar(Memo_ID, Part_Amount_ptr);
    }
}

Evolvix::Part_ID EMA::SSA_SDM::Translate_Memo_ID(const std::string& Memo_ID_rpar, const std::vector<std::string>& Memo_IDs_rpar) const {
    std::vector<std::string>::const_iterator Memo_ID_it = std::find(Memo_IDs_rpar.begin(), Memo_IDs_rpar.end(), Memo_ID_rpar);
    
    if(Memo_ID_it == Memo_IDs_rpar.end()) {
        std::stringstream Msg;
        Msg
        << "Could not find the Memo_ID " << Memo_ID_rpar
        << " in the Evolvix internal representation.";
        
        /// \todo print internal rep state
        
        ELOG(ERROR, Msg.str());
    }
    return Memo_ID_it - Memo_IDs_rpar.begin();
}

void EMA::SSA_SDM::Initialize_Propensity_Dependencies(const std::vector<std::string>& Memo_IDs_rpar) {
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        std::vector<Action*> Dependent_Propensities = Get_Dependent_Propensities(Action_it->Get_ID(), Memo_IDs_rpar);
        Propensity_Dependencies[Action_it->Get_ID()] = Dependent_Propensities;
    }
}

std::vector<EMA::Action*> EMA::SSA_SDM::Get_Dependent_Propensities(const Action_ID ID_vpar, const std::vector<std::string>& Memo_IDs_rpar) {
    std::vector<Action*> Dependent_Propensities;
    const std::vector<Part_ID> Parts_Affected = Actions[ID_vpar].Get_Affected_Parts();
    
    //for each action, look to see if its propensity function uses any of the parts affected
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        mu::Parser Propensity_Function = Action_it->Get_Propensity_Function();
        mu::varmap_type Variables = Propensity_Function.GetUsedVar();
        if(Check_For_Shared_Part_ID(Parts_Affected, Variables, Memo_IDs_rpar)) {
            Dependent_Propensities.push_back(&(*Action_it));
        }
    }
    return Dependent_Propensities;
}

bool EMA::SSA_SDM::Check_For_Shared_Part_ID(const std::vector<Part_ID>& Parts_rpar,
                                            const mu::varmap_type& Variables_rpar,
                                            const std::vector<std::string>& Memo_IDs_rpar) const {
    mu::varmap_type::const_iterator Var_it = Variables_rpar.begin();
    for(; Var_it != Variables_rpar.end(); ++Var_it) {
        std::string Memo_ID = Var_it->first;
        Part_ID ID = Translate_Memo_ID(Memo_ID, Memo_IDs_rpar);
        std::vector<Part_ID>::const_iterator Part_ID_it = std::find(Parts_rpar.begin(), Parts_rpar.end(), ID);
        if(Part_ID_it != Parts_rpar.end()) {
            return true;
        }
    }
    return false;
}

void EMA::SSA_SDM::Start(Query::TimeSeries_Amounts_Manager& TSM_rpar) {
    TSM_rpar.Model_ref = this;
    
    while(true) {
        Step_Forward_In_Time();
        if(Time_Current > Time_Stop) {
            Time_Current = Time_Stop;
            TSM_rpar.Report_Requested_Amounts(Time_Current);
            break;
        }
        
        Action_ID Next_Action = Get_Next_Action();
        Actions[Next_Action].Execute();
        Update_Propensities(Next_Action);
        TSM_rpar.Report_Requested_Amounts(Time_Current);
        Actions[Next_Action].Update_Previous_Time_Step_Part_Amounts();
        
        if(Total_Propensity == 0) {
            Time_Current = Time_Stop;
            TSM_rpar.Report_Requested_Amounts(Time_Current);
            break;
        }
    }
}

void EMA::SSA_SDM::Step_Forward_In_Time() {
    boost::random::exponential_distribution<> Exp_Dist;
    Exp_Dist.param(Total_Propensity);
    Time_Current += Exp_Dist(RNG);
}

Evolvix::Action_ID EMA::SSA_SDM::Get_Next_Action() {
    boost::random::uniform_real_distribution<> U01_Dist;
    double Random_Num = Total_Propensity * U01_Dist(RNG);
    double Partial_Sum = 0;
    
    //When we exit the loop, Action_it tells us the next Action
    std::vector<Action*>::iterator Action_it = Sorted_Actions.begin();
    for(; Action_it != Sorted_Actions.end(); ++Action_it) {
        Partial_Sum += (*Action_it)->Get_Propensity();
        if(Partial_Sum > Random_Num) break;
    }
    Action_ID Next_Action = (*Action_it)->Get_ID();
    Move_Action_Forward(Action_it);
    return Next_Action;
}

void EMA::SSA_SDM::Move_Action_Forward(const std::vector<Action*>::iterator Action_it_vpar) {
    if(*Action_it_vpar != Sorted_Actions.front()) {
        std::swap(*Action_it_vpar, *(Action_it_vpar - 1));
    }
}

void EMA::SSA_SDM::Update_Propensities(const Action_ID ID_vpar) {
    bool Propensity_Went_To_Zero = false;
    
    std::vector<Action*>::const_iterator Action_it = Propensity_Dependencies[ID_vpar].begin();
    for(; Action_it != Propensity_Dependencies[ID_vpar].end(); ++Action_it) {
        Action* Action_ptr = *Action_it;
        double Old_Propensity = Action_ptr->Get_Propensity();
        Action_ptr->Update_Propensity();
        double New_Propensity = Action_ptr->Get_Propensity();

        Update_Total_Propensity(New_Propensity, Old_Propensity);
        
        //check if the an action's propensity dropped to zero
        if(New_Propensity == 0 && Old_Propensity > 0) {
            Propensity_Went_To_Zero = true;
        }
    }
    
    //make sure there's at least one nonzero propensity
    if(Propensity_Went_To_Zero) {
        std::vector<Action>::const_iterator it = std::find_if(Actions.begin(), Actions.end(), boost::bind(&Action::Get_Propensity, _1) > 0);
        if(it == Actions.end()) Total_Propensity = 0;
    }
}

void EMA::SSA_SDM::Update_Total_Propensity(const double& add_vpar, const double& sub_vpar) {
    //this function assumes that AbsErrUpperBound is accurate, but it may not
    //matter, because it seems to drastically overestimates the actual error
    //nevertheless, it would be good to double-check that with some analysis
    static double AbsErrUpperBound = 0;
    
    //evaluates to 2^-32 for a 32 bit random number generator
    const static double MaxRelErr = pow(2, -1 * (double)sizeof(RNG.max()) * CHAR_BIT);
    
    //see "Errors in Summation" in
    //"What Every Computer Scientist Should Know About Floating-Point Arithmetic"
    //there are three terms, so the error is 3*epsilon
    //note that std lib's epsilon is twice the epsilon the article refers to
    //see "Variant definitions" in the Wikipedia page on machine epsilon
    AbsErrUpperBound += (Total_Propensity + add_vpar - sub_vpar) * 1.5 * std::numeric_limits<double>::epsilon();
    
    //might have smaller floating errors if the propensities are subtracted
    //and added to the Total_Propensity instead of adding the net change
    //I don't know how to force the compiler to actually do it
    Total_Propensity += add_vpar;
    Total_Propensity -= sub_vpar;
    
    if(AbsErrUpperBound > MaxRelErr * Total_Propensity) {
        //recalculate total_propensity
        Total_Propensity = 0;
        std::vector<Action>::const_iterator Action_it = Actions.begin();
        for(; Action_it != Actions.end(); ++Action_it) {
            Total_Propensity += Action_it->Get_Propensity();
        }
        
        AbsErrUpperBound = Actions.size() * std::numeric_limits<double>::epsilon();
    }
}

void EMA::SSA_SDM::Set_Random_Number_Generator(Random_Number_Generator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_SDM::Get_Time_Current() const {
    return Time_Current;
}

double EMA::SSA_SDM::Get_Part_Amount(const Part_ID ID_vpar) const {
    return Parts[ID_vpar].Get_Amount();
}

double EMA::SSA_SDM::Get_Part_Amount_PreviousTimeStep(const Part_ID ID_vpar) const {
    return Parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_SDM::Get_Interpolated_Amount(const Part_ID ID_vpar, const double Time_vpar) const {
    return Parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_SDM::Get_Interpolated_Time(const Part_ID ID_vpar, const double Amount_vpar) const {
    return Time_Current;
}