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

namespace EMA = Evolvix::Model_Analyzer;

EMA::SSA_SDM::SSA_SDM() {
    RNG = RandomNumberGenerator();
}

EMA::SSA_SDM::~SSA_SDM() {}

void EMA::SSA_SDM::Initialize(const Interface& Interface_rpar) {
    Time_Current = Interface_rpar.Get_EIR__Time__Simulation_Start();
    Time_End = Interface_rpar.Get_EIR__Time__Simulation_Stop();
    
    Initialize_Parts(Interface_rpar);
    
    
    
    
    
    
    
    /// \todo Write Initialize().
    Total_Propensity = 3;
    Time_Current = 0;
    Time_End = 10000;
}

void EMA::SSA_SDM::Initialize_Parts(const Interface& Interface_rpar) {
    Parts_Container.resize(Interface_rpar.Get_EIR__Part__ID_Maximal());
}

void EMA::SSA_SDM::Start(TimeSeries_Counts_Manager& TSM_rpar) {
    /// \todo Find a better way to handle Total_Propensity's floating point errors.
    double Threshold = .0000001; //need to recalculate propensity if the propensity is near 0
    
    while(Time_Current < Time_End) {
        if(Total_Propensity < Threshold) {
            Recalculate_Total_Propensity();
            if(Total_Propensity == 0) break;
        }
        Step_Forward_In_Time();
        Evolvix::Action_ID Next_Action = Get_Next_Action();
        Actions_Container[Next_Action].Execute();
        Update_Propensities(Next_Action);
    }
}

void EMA::SSA_SDM::Recalculate_Total_Propensity() {
    Total_Propensity = 0;
    for(std::vector<Action>::iterator Action_it = Actions_Container.begin();
        Action_it != Actions_Container.end();
        Action_it++) {
        Total_Propensity += Action_it->Get_Propensity();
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
    std::vector<Action*>::iterator Action_it;
    for(Action_it = Sorted_Actions_Container.begin();
        Action_it != Sorted_Actions_Container.end();
        Action_it++) {
        Partial_Sum += (*Action_it)->Get_Propensity();
        if(Random_Num < Partial_Sum) break;
    }
    Move_Action_Forward(Action_it);
    return (*Action_it)->Get_ID();
}

void EMA::SSA_SDM::Move_Action_Forward(std::vector<Action*>::iterator Action_it_vpar) {
    if(*Action_it_vpar != Sorted_Actions_Container.front()) {
        std::swap(*Action_it_vpar, *(Action_it_vpar - 1));
    }
}

void EMA::SSA_SDM::Update_Propensities(Evolvix::Action_ID ID_vpar) {
    for(std::vector<Action*>::iterator Action_it = Propensity_Dependencies_Container[ID_vpar].begin();
        Action_it != Propensity_Dependencies_Container[ID_vpar].end();
        Action_it++) {
        Action* Action_ptr = *Action_it;
        double Old_Propensity = Action_ptr->Get_Propensity();
        Action_ptr->Update_Propensity();
        double New_Propensity = Action_ptr->Get_Propensity();
        Total_Propensity += New_Propensity - Old_Propensity;
    }
}

void EMA::SSA_SDM::Set_RandomNumberGenerator(RandomNumberGenerator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_SDM::Get_Time_Current() const {
    return Time_Current;
}

double EMA::SSA_SDM::Get_Part_Count(const Evolvix::Part_ID ID_vpar) const {
    return Parts_Container[ID_vpar].Get_Amount();
}

double EMA::SSA_SDM::Get_Part_Count_PreviousTimeStep(const Evolvix::Part_ID ID_vpar) const {
    /// \todo Write Get_Part_Amount_PreviousTimeStep().
    return 0;
}

double EMA::SSA_SDM::Get_Interpolated_Count(const Evolvix::Part_ID ID_vpar, const double Time_vpar) const {
    /// \todo Write Get_Interpolated_Count().
    return 0;
}

double EMA::SSA_SDM::Get_Interpolated_Time(const Evolvix::Part_ID ID_vpar, const double Count_vpar) const {
    /// \todo Write Get_Interpolated_Time().
    return 0;
}