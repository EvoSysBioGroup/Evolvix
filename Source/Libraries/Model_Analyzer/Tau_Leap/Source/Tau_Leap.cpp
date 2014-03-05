/// 
///  @file  Tau_Leap.cpp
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

#include "Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap.hpp"

namespace E   = ::Evolvix;
namespace EMA = ::Evolvix::Model_Analyzer;
namespace EIR = ::Evolvix::Internal_Rep;

EMA::Tau_Leap::Tau_Leap()
: RNG_ptr(boost::make_shared<E::Random_Number_Generator>()),
  Current_Action_ptr(nullptr),
  Time_Of_Next_Event(std::numeric_limits<double>::infinity()) {}

EMA::Tau_Leap::~Tau_Leap() {}

void EMA::Tau_Leap::Initialize(const EIR::Interface_Output& Interface_rpar) {
    /// \todo Set the RNG from outside the Tau_Leap simulator
    
    #if defined(__linux__) || defined(__APPLE__)
        std::ifstream Dev_Random("/dev/urandom", std::ios::in|std::ios::binary);
        assert(!Dev_Random.fail());
    
        //read a 32 byte block
        int Block;
        Dev_Random.read((char*)&Block, sizeof(int));
        RNG_ptr->Seed(Block);
    #elif _WIN32
        /// \todo The simulations need to be at least 1 millisecond apart,
        /// which should be the case, but we shouldn't rely on it.
		RNG_ptr->Seed((uint32_t)GetTickCount());
    #else
        RNG.Seed(0);
        ELOG(WARNING) << "Can't detect the OS, so the random number generator"
                         "seed is defaulting to zero.";
    #endif
    
    Current_Time = Interface_rpar.Get_EIR__Time__Simulation_Start();
    
    Initialize_Parts(Interface_rpar);
    Initialize_Actions(Interface_rpar);
}

void EMA::Tau_Leap::Initialize_Parts(const EIR::Interface_Output& Interface_rpar) {
    Parts.clear();
    for(Part_ID ID = 0; ID < Interface_rpar.Get_EIR__Part__ID_Maximal(); ++ID) {
        Parts.push_back(std::make_pair<>(Tau_Leap_Part(ID), Tau_Leap_Part(ID)));

        //check that the part amount exists in the internal representation
        double Initial_Amount = Interface_rpar.Get_EIR__Part__Amount_Initial(ID);
        
        if(Initial_Amount < 0) {
            throw Worker_Exception("Initial amount of Parts must be positive.");
        }
        
        Parts.back().first.Change_Amount(Initial_Amount);
        Parts.back().first.Update_Previous_Amount();
        
        Parts.back().second.Change_Amount(Initial_Amount);
        Parts.back().second.Update_Previous_Amount();
    }
    
    if(Parts.size() == 0) {
        throw Worker_Exception("Zero parts in the Evolvix internal representation");
    }
    //assert(Parts.size() > 0)
}

void EMA::Tau_Leap::Initialize_Actions(const EIR::Interface_Output& Interface_rpar) {
    for(Action_ID ID = 0; ID < Interface_rpar.Get_EIR__Action__ID_Maximal(); ++ID) {
        Actions.push_back(Tau_Leap_Action(ID, RNG_ptr));
    }
    
    if(Actions.size() == 0) {
        throw Worker_Exception("Zero actions in the Evolvix internal representation.");
    }
    //assert(Actions.size() > 0)

    Initialize_Affected_Parts(Interface_rpar);
}

void EMA::Tau_Leap::Initialize_Affected_Parts(const EIR::Interface_Output& Interface_rpar) {
    for(auto& Current_Action : Actions) {
        std::vector<Part_ID> Affected_Parts_Internal_Rep =
            Interface_rpar.Get_EIR__Action__AffectedBy_Part__ID(Current_Action.Get_ID());
        
        std::vector<Part_ID> Current_Parts_Added;
        
        for(auto Current_Part_ID : Affected_Parts_Internal_Rep) {
            //Check if the Part was already added to Affected_Parts
            if(std::find(Current_Parts_Added.begin(),
                         Current_Parts_Added.end(),
                         Current_Part_ID) == Current_Parts_Added.end()) {
                
                //note that the Part is now in the Parts_Affected container in the Tau_Leap_Action
                Current_Parts_Added.push_back(Current_Part_ID);
                
                //get a pointer to the Part
                Tau_Leap_Part* Affected_Part_1_ptr = &(Parts[Current_Part_ID].first);
                Tau_Leap_Part* Affected_Part_2_ptr = &(Parts[Current_Part_ID].second);
                
                //get the net change (i.e. net stoichiometry)
                double Net_Change = Interface_rpar.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction
                                        (
                                            Current_Action.Get_ID(), Current_Part_ID
                                        );
                
                //add the affected part to the Action's Affected_Parts container
                if(Net_Change != 0) Current_Action.Add_Affected_Part
                                                (
                                                    Affected_Part_1_ptr,
                                                    Affected_Part_2_ptr,
                                                    Net_Change
                                                );
            }
        }
    }
}

void EMA::Tau_Leap::Set_All_Propensity_Functions(const std::vector<
                                                std::pair<std::string, std::string>>&
                                                All_Propensity_Functions_rpar,
                                            const std::vector<std::string>&
                                                Memo_IDs_rpar) {
    size_t ID = 0;
    for(const auto Prop_Funcs : All_Propensity_Functions_rpar) {
        Set_Propensity_Functions(ID,
                                 Prop_Funcs,
                                 Memo_IDs_rpar);
        ++ID;
    }
    
    Initialize_Propensity_Dependencies(Memo_IDs_rpar);
    
    for(auto& Action : Actions) {
        Action.Update_Event_Times(Current_Time);
    }
}

void EMA::Tau_Leap::Print_Propensity_Functions() const {
    for(const auto Action : Actions) {
        std::cout << "ID: " << Action.Get_ID()
                  << std::endl
                  << Action.Get_Propensity_Functions().first.GetExpr()
                  << std::endl
                  << Action.Get_Propensity_Functions().second.GetExpr()
                  << std::endl << std::endl;
    }
    std::cout << "**************" << std::endl << std::endl;
}

void EMA::Tau_Leap::Set_Propensity_Functions(const E::Action_ID ID_vpar,
                                        const std::pair<std::string, std::string>&
                                            Propensity_Functions_rpar,
                                        const std::vector<std::string>&
                                            Memo_IDs_rpar) {
    assert(ID_vpar >= 0);
    assert(! Memo_IDs_rpar.empty());
    Actions[ID_vpar].Set_Propensity_Functions(Propensity_Functions_rpar.first,
                                              Propensity_Functions_rpar.second,
                                              Parts,
                                              Memo_IDs_rpar);
}

void EMA::Tau_Leap::Initialize_Propensity_Dependencies(const std::vector<std::string>& Memo_IDs_rpar) {
    for(auto& Current_Action : Actions) {
        std::vector<Tau_Leap_Action*> Actions_With_Dependent_Propensities =
            Get_Dependent_Propensities(Current_Action.Get_ID(), Memo_IDs_rpar);
        
        Propensity_Dependencies[Current_Action.Get_ID()] =
            Actions_With_Dependent_Propensities;
    }
}

std::vector<EMA::Tau_Leap_Action*> EMA::Tau_Leap::Get_Dependent_Propensities(const Evolvix::Action_ID ID_vpar,
                                                                   const std::vector<std::string>& Memo_IDs_rpar) {
    std::vector<Tau_Leap_Action*> Actions_With_Dependent_Propensities;
    
    const std::vector<Part_ID> Parts_Affected =
        Actions[ID_vpar].Get_Affected_Parts();
    
    //for each action, look to see if its propensity function uses any of the parts affected
    for(auto& Current_Action : Actions) {
        std::pair<::mu::Parser, ::mu::Parser> Propensity_Functions =
            Current_Action.Get_Propensity_Functions();
        
        mu::varmap_type Variables_1;
        mu::varmap_type Variables_2;
        
        try {
             Variables_1 = Propensity_Functions.first.GetUsedVar();
             Variables_2 = Propensity_Functions.second.GetUsedVar();
        } catch(const ::mu::Parser::exception_type& Ex_rpar) {
            std::stringstream Msg;
            Msg
            << "Could not parse the variables." << std::endl
            << Ex_rpar.GetMsg() << std::endl
            << "Function: " << Propensity_Functions.first.GetExpr();
            
            throw Worker_Exception(Msg.str());
        }
        
        assert(Variables_1.size() == Variables_2.size());
        
        ::mu::varmap_type::const_iterator Var_1_it = Variables_1.begin();
        ::mu::varmap_type::const_iterator Var_2_it = Variables_2.begin();
        
        for(; Var_1_it != Variables_1.end(); ++Var_1_it, ++Var_2_it) {
            assert(std::string(Var_1_it->first) == std::string(Var_2_it->first));
        }

        
        if(Check_For_Shared_Part_ID(Parts_Affected, Variables_1, Memo_IDs_rpar)) {
            Actions_With_Dependent_Propensities.push_back(&Current_Action);
        }
    }
    return Actions_With_Dependent_Propensities;
}

bool EMA::Tau_Leap::Check_For_Shared_Part_ID(const std::vector<Evolvix::Part_ID>& Parts_rpar,
                                        const mu::varmap_type& Variables_rpar,
                                        const std::vector<std::string>& Memo_IDs_rpar) const {
    mu::varmap_type::const_iterator Var_it = Variables_rpar.begin();
    for(; Var_it != Variables_rpar.end(); ++Var_it) {
        std::string Memo_ID = Var_it->first;
        Part_ID ID = EMA::Translate_Memo_ID(Memo_ID, Memo_IDs_rpar);
        std::vector<Part_ID>::const_iterator Part_ID_it = std::find(Parts_rpar.begin(), Parts_rpar.end(), ID);
        if(Part_ID_it != Parts_rpar.end()) {
            return true;
        }
    }
    return false;
}

void EMA::Tau_Leap::Reset(const EIR::Interface_Output& Interface_rpar) {
    Current_Time = Interface_rpar.Get_EIR__Time__Simulation_Start();
    Current_Action_ptr = nullptr;
    Time_Of_Next_Event = std::numeric_limits<double>::signaling_NaN();
    
    for(auto& Part_Pair : Parts) {
        assert(Part_Pair.first.Get_ID() == Part_Pair.second.Get_ID());
        double Initial_Amount =
            Interface_rpar.Get_EIR__Part__Amount_Initial(Part_Pair.first.Get_ID());
    
        if(Initial_Amount < 0) {
            throw Worker_Exception("Initial amount of Parts must be positive.");
        }
        
        Part_Pair.first.Set_Amount(Initial_Amount);
        Part_Pair.second.Set_Amount(Initial_Amount);
        
        Part_Pair.first.Update_Previous_Amount();
        Part_Pair.first.Update_Previous_Amount();
    }
    
    for(auto& Action : Actions) {
        Action.Reset(Current_Time);
    }
}

void EMA::Tau_Leap::Start(Evolvix::Query::TimeSeries_Amounts_Manager& TSM_rpar) {
    assert(false); //this function should not be used
}

double EMA::Tau_Leap::Get_Current_Time() const {
    return Current_Time;
}

double EMA::Tau_Leap::Get_Time_Of_Next_Event() {
    assert(Actions.size() > 0);
    
    //find minimum event time among all of the actions
    std::vector<Tau_Leap_Action>::iterator Action_it = Actions.begin();
    Current_Action_ptr = &(*Action_it);
    Time_Of_Next_Event = Action_it->Get_Next_Event_Time();
    ++Action_it;
    
    for(; Action_it != Actions.end(); ++Action_it) {
        double Event_Time = Action_it->Get_Next_Event_Time();
        if(Event_Time < Time_Of_Next_Event) {
            Time_Of_Next_Event = Event_Time;
            Current_Action_ptr = &(*Action_it);
        }
    }
    
    assert(Time_Of_Next_Event > 0); // Min_Time can be infinity
    assert(Current_Action_ptr != nullptr);
    return Time_Of_Next_Event;
}

void EMA::Tau_Leap::Step_Forward_In_Time() {
    assert(Time_Of_Next_Event > 0 &&
           Time_Of_Next_Event != std::numeric_limits<double>::signaling_NaN());
    
    if(Time_Of_Next_Event == std::numeric_limits<double>::infinity()) {
        throw Worker_Exception("Cannot step forward. Time to next event is "
                                "infinity.");
    }
    
    Current_Time = Time_Of_Next_Event;
    Current_Action_ptr->Execute();
    
    //need to call this after updating the Current_Time
    Update_Event_Times();
    
    //reset the member variables
    Current_Action_ptr = nullptr;
    Time_Of_Next_Event = std::numeric_limits<double>::signaling_NaN();
}

void EMA::Tau_Leap::Update_Event_Times() {
    //this function knows which action occured, because the action is
    //indicated by next_action_ptr
    assert(Current_Action_ptr != nullptr);
    for(auto& Action_ptr : Propensity_Dependencies[Current_Action_ptr->Get_ID()]) {
        Action_ptr->Update_Event_Times(Current_Time);
    }
}

void EMA::Tau_Leap::Set_Random_Number_Generator(boost::shared_ptr
                                           <E::Random_Number_Generator>
                                           RNG_ptr_vpar) {
    RNG_ptr = RNG_ptr_vpar;
}

double EMA::Tau_Leap::Get_Part_Amount(const Evolvix::Part_ID ID_vpar) const {
    assert(false); //not implemented
    return Parts[ID_vpar].first.Get_Amount();
}

std::pair<double, double> EMA::Tau_Leap::Get_Part_Amounts(const Evolvix::Part_ID ID_vpar) const {
    return std::make_pair<>(Parts[ID_vpar].first.Get_Amount(),
                            Parts[ID_vpar].second.Get_Amount());
}

double EMA::Tau_Leap::Get_Part_Amount_PreviousTimeStep(const Evolvix::Part_ID ID_vpar) const {
    assert(false); //not implemented
    return Parts[ID_vpar].first.Get_Previous_Amount();
}

double EMA::Tau_Leap::Get_Interpolated_Amount(const Evolvix::Part_ID ID_vpar, const double Time_vpar) const {
    assert(false); //not implemented
    return Parts[ID_vpar].first.Get_Previous_Amount();
}

double EMA::Tau_Leap::Get_Interpolated_Time(const Evolvix::Part_ID ID_vpar, const double Amount_vpar) const {
    assert(false); //not implemented
    return 0;
}