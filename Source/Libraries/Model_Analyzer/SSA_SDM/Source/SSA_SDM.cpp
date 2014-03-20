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

namespace E = ::Evolvix;
namespace EMA = ::Evolvix::Model_Analyzer;
namespace EIR = ::Evolvix::Internal_Rep;

EMA::SSA_SDM::SSA_SDM() : 
        TimeSeries_On ( true ),
        AbsErrUpperBound(0)
        {}


EMA::SSA_SDM::SSA_SDM( const bool  TimeSeries_On) : 
        TimeSeries_On ( TimeSeries_On ),
        AbsErrUpperBound(0)
        {}



EMA::SSA_SDM::~SSA_SDM() {}

void EMA::SSA_SDM::Initialize(const E::Internal_Rep::Interface_Output& IntRep_rpar) {
    /// \todo create the RNG from outside the SSA_SDM simulator
    #if defined(__linux__) || defined(__APPLE__)
        std::ifstream Dev_Random("/dev/urandom", std::ios::in|std::ios::binary);
        assert(!Dev_Random.fail());
    
        //read a 32 byte block
        int Block;
        Dev_Random.read((char*)&Block, sizeof(int));
        RNG.Seed(Block);
    #elif _WIN32
        /// \todo The simulations need to be at least 1 millisecond apart,
        /// which should be the case, but we shouldn't rely on it.
		RNG.Seed((uint32_t)GetTickCount());
    #else
        RNG.Seed(0);
        ELOG(WARNING) << "Can't detect the OS, so the random number generator"
                         "seed is defaulting to zero.";
    #endif
    
    Time_Offset = IntRep_rpar.Get_EIR__Time__Simulation_Start();
    Time_Epochs.push_back(0);
    Time_Stop = IntRep_rpar.Get_EIR__Time__Simulation_Stop();
    Time_Stop += IntRep_rpar.Get_EIR__Time__Simulation_Stop()*1.0e-6; //Time gets increased by a bit to include in TSM
    Initialize_Parts(IntRep_rpar);
    Initialize_Actions(IntRep_rpar);
    
    //must call this after initialize_actions
    Initialize_Action_Dependencies(IntRep_rpar.Get_EIR__Part_Memo_IDs());
    
    //must call this after initialize_actions
    Initialize_Lazy_Update_Part_Dependencies(IntRep_rpar.Get_EIR__Part_Memo_IDs());
}



void EMA::SSA_SDM::Initialize_Parts(const E::Internal_Rep::Interface_Output& IntRep_rpar) {
    for(Part_ID ID = 0; ID < IntRep_rpar.Get_EIR__Part__ID_Maximal(); ++ID) {
        Parts.push_back(Part(ID, IntRep_rpar.Get_EIR__Part__Lazy_Update(ID)));
        
        //check that the part amount exists in the internal representation
        Parts.back().Set_Amount(IntRep_rpar.Get_EIR__Part__Amount_Initial(ID));
        Parts.back().Update_Previous_Amount();
    }
    
    if(Parts.size() == 0) {
        throw Worker_Exception("Zero parts in the Evolvix internal representation");
    }
    //assert(Parts.size() > 0)
}

void EMA::SSA_SDM::Initialize_Lazy_Update_Part_Dependencies(const std::vector<std::string>& Memo_IDs_rpar) {
    for(auto Part : Parts) {
        if( Part.Lazy_Update_Is_Enabled() == false ) {
            // ==> part must be updated immediately
            continue;
            // no need to add to the Dependencies for Lazy Updating...
        }
        Lazy_Update_Part_Dependencies[Part.Get_ID()]
            = Get_Part_Dependent_Propensities(Memo_IDs_rpar[Part.Get_ID()]);
    }
}

std::vector<EMA::Action*> EMA::SSA_SDM::Get_Part_Dependent_Propensities(const std::string& Memo_ID_rpar) {
    std::vector<Action*> Dependent_Actions;
    //go through each action's propensiyty function varmap
    for(auto& Action : Actions) {
        mu::Parser Propensity_Function = Action.Get_Propensity_Function();
        mu::varmap_type Variables = Propensity_Function.GetUsedVar();
        for(auto Var : Variables) {
            if(Var.first == Memo_ID_rpar) {
                Dependent_Actions.push_back(&Action);
                break;
            }
        }
    }
    return Dependent_Actions;
}

void EMA::SSA_SDM::Initialize_Actions(const E::Internal_Rep::Interface_Output& IntRep_rpar) {
    for(Action_ID ID = 0; ID < IntRep_rpar.Get_EIR__Action__ID_Maximal(); ++ID) {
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
    Initialize_Affected_Parts(IntRep_rpar);
    Initialize_Propensities(IntRep_rpar);
}

void EMA::SSA_SDM::Initialize_Affected_Parts(const E::Internal_Rep::Interface_Output& IntRep_rpar) {
    for(std::vector<Action>::iterator Action_it = Actions.begin(); Action_it != Actions.end(); ++Action_it) {
        std::vector<Part_ID>
                Affected_Parts_Internal_Rep =
                IntRep_rpar.Get_EIR__Action__AffectedBy_Part__ID(   Action_it->Get_ID() );
        std::vector<Part_ID> Current_Parts_Added;
        
        std::vector<Part_ID>::const_iterator Part_ID_it = Affected_Parts_Internal_Rep.begin();
        for(; Part_ID_it != Affected_Parts_Internal_Rep.end(); ++Part_ID_it) {
            //Check if the Part was already added to Affected_Parts
            if(std::find(Current_Parts_Added.begin(), Current_Parts_Added.end(), *Part_ID_it) == Current_Parts_Added.end()) {
                Current_Parts_Added.push_back(*Part_ID_it);
                Part* Affected_Part_ptr = &Parts[*Part_ID_it];
                double Net_Change = IntRep_rpar.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(Action_it->Get_ID(), *Part_ID_it);
                if(Net_Change != 0) Action_it->Add_Affected_Part(std::pair<Part*, double>(Affected_Part_ptr, Net_Change));
            }
        }
    }
}

void EMA::SSA_SDM::Initialize_Propensities(const E::Internal_Rep::Interface_Output& IntRep_rpar) {
    //the index of the Memo_ID strings corresponds to a Part_ID
    const std::vector<std::string> Memo_IDs = IntRep_rpar.Get_EIR__Part_Memo_IDs();
    Total_Propensity = 0;
    
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        //create the Propensity Function and set its expression
        std::string Propensity_Expression
            = IntRep_rpar.Get_EIR__Action__PropensityFunction_MuParserString(Action_it->Get_ID());
        Action_it->Set_Propensity_Function(Propensity_Expression, Parts, Memo_IDs);
        Update_Total_Propensity(Action_it->Get_Propensity(), 0);
        
        //todo uncomment this is using
        //Action_it->Set_Rate(IntRep_rpar.Get_EIR__Rate(Action_it->Get_ID()));
    }
}

void EMA::SSA_SDM::Initialize_Action_Dependencies(const std::vector<std::string>& Memo_IDs_rpar) {
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        std::vector<Action*> Dependent_Propensities = Get_Action_Dependent_Propensities(Action_it->Get_ID(),
                                                                                        Memo_IDs_rpar);
        Action_Dependencies[Action_it->Get_ID()] = Dependent_Propensities;
    }
}

std::vector<EMA::Action*> EMA::SSA_SDM::Get_Action_Dependent_Propensities(const E::Action_ID ID_vpar,
                                                                          const std::vector<std::string>& Memo_IDs_rpar) {
    
    
    ////////  OLD CODE Unclear algorithm.... will be deprecated  ////////////
    
    std::vector<Action*> Dependent_Propensities;
    const std::vector<std::pair<Part*, double>>& Parts_Affected = Actions[ID_vpar].Get_Affected_Parts();
    std::vector<Part_ID> Parts_Affected_IDs;
    for(const auto& Part_Pair : Parts_Affected) {
        Parts_Affected_IDs.push_back(Part_Pair.first->Get_ID());
    }
    
    //for each action, look to see if its propensity function uses any of the parts affected
    std::vector<Action>::iterator Action_it = Actions.begin();
    for(; Action_it != Actions.end(); ++Action_it) {
        mu::Parser Propensity_Function = Action_it->Get_Propensity_Function();
        mu::varmap_type Variables = Propensity_Function.GetUsedVar();
        if(Check_For_Shared_Part_ID(Parts_Affected_IDs, Variables, Memo_IDs_rpar)) {
            Dependent_Propensities.push_back(&(*Action_it));
        }
    }
    return Dependent_Propensities;
    
    
    ////////  NEW CODE Unclear algorithm.... ////////////

    
    
    // The two vectors that parts will be sorted into depending on whether they need immediate updating
    
    Actions[ID_vpar].Actions_Dependent_Requiring_Immediate_Update
    Actions[ID_vpar].Parts_Linking_To_Lazily_Updated_Dependent_Actions
    
    
    
    

    
    
                std::vector<Action*> Dependent_Propensities;
    
    
    
    const std::vector<std::pair<Part*, double>>& Parts_Affected = Actions[ID_vpar].Get_Affected_Parts();
    
                // no need to copy, is all inside of parts...?
                std::vector<Part_ID> Parts_Affected_IDs;
    
    
    for(const auto& Part_Pair : Parts_Affected) {
        
        Parts_Affected_IDs.push_back(Part_Pair.first->Get_ID());
    }
    
    //for each action, look to see if its propensity function uses any of the parts affected
    
    std::vector<Action>::iterator Action_it = Actions.begin();
    
    for(; Action_it != Actions.end(); ++Action_it) {
        
        mu::Parser Propensity_Function = Action_it->Get_Propensity_Function();
        
        mu::varmap_type Variables = Propensity_Function.GetUsedVar();
        
        
        // Need to distinnguish different cases:
        // 1. This action affects the other one (i.e. input or output from this action
        //    affects anything that serves as input to the other action (but not the output...)
        //    remember: Input can be Conumed or Modifying parts (and sometimes even products, but not always...)
        // OR The parts do not affect the action ...
        //
        // 2. Lazy parts vs Immediate update parts.
        //
        
        
        
        //
        
        
        
        
        
        
        
        
        
        
        ///// old code....
        if(Check_For_Shared_Part_ID(Parts_Affected_IDs, Variables, Memo_IDs_rpar)) {
            
            Dependent_Propensities.push_back(&(*Action_it));
            
        }
    }
    return Dependent_Propensities;
    
    
    

    
    
    
    
    
    
    
    
    
    
    
}

bool EMA::SSA_SDM::Check_For_Shared_Part_ID(
                                            
                                            /// Need to add directionality:
                                            
                                            // who influecnes whom...
                                            
                                            const std::vector<E::Part_ID>& Part_IDs_rpar,
                                        
                                            const mu::varmap_type& Variables_rpar,
                                            
                                            const std::vector<std::string>& Memo_IDs_rpar)
const
{
    
    // TODO (LL>Kurt): Only in a lazy updating context or also in other contexts???
    //
    
    /// TODO:  This must return an enum: NatureOfSharedPart...
    ///        Also, there is directionality in this: cannt assume that this is the same for both actions...
    ///
    
    
    
    
    
    mu::varmap_type::const_iterator Var_it = Variables_rpar.begin();
    
    for(; Var_it != Variables_rpar.end(); ++Var_it) {
        std::string Memo_ID = Var_it->first;
        Part_ID ID          = EMA::Translate_Memo_ID( Memo_ID, Memo_IDs_rpar);
        auto Part_ID_it     = std::find( Part_IDs_rpar.begin(), Part_IDs_rpar.end(), ID);
        
        if(     ( Part_ID_it     !=            Part_IDs_rpar.end()     )  &&
                ( Parts[*Part_ID_it].Lazy_Update_Is_Enabled() == false )
        )
        {
            return true;
        }
    }
    return false;
    
    // TODO: Fix this: must return an enum:
    //  options for enum:
    //          -
    
    
    
    
    
    
    
}

void EMA::SSA_SDM::Reset(const EIR::Interface_Output& IntRep_rpar) {
    Set_Current_Time(IntRep_rpar.Get_EIR__Time__Simulation_Start());
    
    for(auto& Part : Parts) {
        Part.Set_Amount(IntRep_rpar.Get_EIR__Part__Amount_Initial(Part.Get_ID()));
        Part.Update_Previous_Amount();
    }
    
    Total_Propensity = 0;
    AbsErrUpperBound = 0;
    
    for(auto& Act : Actions) {
        Act.Update_Propensity();
        Update_Total_Propensity(Act.Get_Propensity(), 0);
    }
}

void EMA::SSA_SDM::Start(E::Query::TimeSeries_Amounts_Manager& TSM_rpar) {
    TSM_rpar.Model_ref = this;
    
    if(Total_Propensity == 0) {
        Set_Current_Time(Time_Stop);
        
        if( TimeSeries_On ) {
            TSM_rpar.Report_Requested_Amounts(Get_Current_Time());
        }
        
        ELOG(WARNING) << "No Actions occured. All initial propensities were zero.";
        return;
    }
    
    while(true) {
        Step_Forward_In_Time();
        if(Get_Current_Time() > Time_Stop) {
            Set_Current_Time(Time_Stop);
            
            if( TimeSeries_On ) {
                TSM_rpar.Report_Requested_Amounts(Get_Current_Time() );
            }
            
            break;
        }
        
        Action_ID Next_Action = Get_Next_Action();
        Actions[Next_Action].Execute();
        Update_Propensities(Next_Action);
        
            if( TimeSeries_On ) {
                TSM_rpar.Report_Requested_Amounts(Get_Current_Time() );
            }


        Actions[Next_Action].Update_Previous_Time_Step_Part_Amounts();
        
        if(Total_Propensity == 0) {
            Set_Current_Time(Time_Stop);
        
                if( TimeSeries_On ) {
                    TSM_rpar.Report_Requested_Amounts(Get_Current_Time() );
                }

            break;
        }
    }
}

void EMA::SSA_SDM::Set_Current_Time(const double Time_vpar) {
    Time_Offset = Time_vpar;
    Time_Epochs.clear();
    Time_Epochs.push_back(0);
}

double EMA::SSA_SDM::Get_Current_Time() const {
    double Current_Time = 0;
    std::vector<double>::const_iterator Time_it = Time_Epochs.begin();
    for(; Time_it != Time_Epochs.end(); ++Time_it) Current_Time += *Time_it;
    Current_Time += Time_Offset;
    
    if(Current_Time > std::numeric_limits<double>::max()) {
        throw ::E::Worker_Exception("Simulation time larger than a double");
    }
    return Current_Time;
}

void EMA::SSA_SDM::Step_Forward_In_Time() {
    boost::random::exponential_distribution<> Exp_Dist;
    Exp_Dist.param(Total_Propensity);
    Advance_Time(Exp_Dist(RNG));
}

void EMA::SSA_SDM::Advance_Time(const double Increment_vpar) {
    //assumes that size of RNG's result type is 32 bits
    const double POW_2_21 = pow(2,21);
    assert(sizeof(RNG.max() == 4));
    
    //if we need do not need to reset the offset
    if(Time_Offset < POW_2_21 * Increment_vpar) {
        Time_Offset += Increment_vpar;
    } else { //need to reset the offset
        assert(!Time_Epochs.empty());
        
        //if the last epoch is not too big
        if(Time_Epochs.back() < POW_2_21 * Time_Offset) {
            Time_Epochs.back() += Time_Offset;
            Time_Offset = Increment_vpar;
        } else { //the last epoch is too big
            Time_Epochs.push_back(Time_Offset);
            Time_Offset = Increment_vpar;
        }
    }
}

E::Action_ID EMA::SSA_SDM::Get_Next_Action() {
    boost::random::uniform_real_distribution<> U01_Dist;

    //When we exit the loop, Action_it tells us the next Action
    std::vector<Action*>::iterator Action_it = Sorted_Actions.end();
    while(true) {
        double Random_Num = Total_Propensity * U01_Dist(RNG);
        double Partial_Sum = 0;
        Action_it = Sorted_Actions.begin();
        for(; Action_it != Sorted_Actions.end(); ++Action_it) {
            Partial_Sum += (*Action_it)->Get_Propensity();
            if(Partial_Sum > Random_Num) break;
        }
        if(Action_it != Sorted_Actions.end()) {
            break;
        } else {
            Total_Propensity = 0;
            for(auto& Action : Actions) {
                Update_Total_Propensity(Action.Get_Propensity(), 0);
            }
        }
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

void EMA::SSA_SDM::Update_Propensities(const E::Action_ID ID_vpar) {
    //update propensities depdenent on the action that occurred
    for(auto Action_ptr : Action_Dependencies[ID_vpar]) {
        Update_Propensity(Action_ptr->Get_ID());
    }
    
    //update propensities for the lazy update parts
    for(auto& Affected_Part_Pair : Actions[ID_vpar].Get_Affected_Parts()) {
        if(Affected_Part_Pair.first->Must_Update_Propensities_Immediately()) {
            for(auto Action_ptr : Lazy_Update_Part_Dependencies[Affected_Part_Pair.first->Get_ID()]) {
                Update_Propensity(Action_ptr->Get_ID());
            }
        }
    }
}

void EMA::SSA_SDM::Update_Propensity(const E::Action_ID ID_vpar) {
    
    double Old_Propensity = Actions[ID_vpar].Get_Propensity();
    Actions[ID_vpar].Update_Propensity();
    double New_Propensity = Actions[ID_vpar].Get_Propensity();
    
    Update_Total_Propensity(New_Propensity, Old_Propensity);
    
    //check if the an action's propensity dropped to zero
    //make sure there's at least one nonzero propensity
    if(New_Propensity == 0 && Old_Propensity > 0) {
        std::vector<Action>::const_iterator it =
        std::find_if(Actions.begin(),
                     Actions.end(),
                     boost::bind(&Action::Get_Propensity, _1) > 0);
        
        if(it == Actions.end()) Total_Propensity = 0;
    }
}

void EMA::SSA_SDM::Update_Total_Propensity(const double add_vpar, const double sub_vpar) {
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

void EMA::SSA_SDM::Set_Random_Number_Generator(E::Random_Number_Generator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_SDM::Get_Part_Amount(const E::Part_ID ID_vpar) const {
    return Parts[ID_vpar].Get_Amount();
}

double EMA::SSA_SDM::Get_Part_Amount_PreviousTimeStep(const E::Part_ID ID_vpar) const {
    return Parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_SDM::Get_Interpolated_Amount(const E::Part_ID ID_vpar, const double Time_vpar) const {
    return Parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_SDM::Get_Interpolated_Time(const E::Part_ID ID_vpar, const double Amount_vpar) const {
    return Get_Current_Time();
}