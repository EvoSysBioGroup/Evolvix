/// 
///  @file  SSA_NRM.cpp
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

#include "Evolvix_Headers/Model_Analyzer/SSA_NRM/SSA_NRM.hpp"

#include <set>

namespace E = ::Evolvix;
namespace EMA = ::Evolvix::Model_Analyzer;

EMA::SSA_NRM::SSA_NRM()
: POW_2_21(pow(2, 21))
{}

EMA::SSA_NRM::~SSA_NRM() {}

void EMA::SSA_NRM::Initialize(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    /// \todo create the RNG from outside the SSA_NRM simulator
    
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

    Time_Offset = 0;
    Set_Time(Interface_rpar.Get_EIR__Time__Simulation_Start());
    Time_Stop = Interface_rpar.Get_EIR__Time__Simulation_Stop();
    Time_Stop += Interface_rpar.Get_EIR__Time__Simulation_Stop()*1.0e-9; //Time gets increased by a bit to include in TSM
    Initialize_Parts(Interface_rpar);
    Initialize_Actions(Interface_rpar);
    Initialize_Affected_Actions(Interface_rpar);
    Initialize_Calendar(Interface_rpar);
}

void EMA::SSA_NRM::Initialize_Parts(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    
    // Prime the vector with a blank part. Element 0 is reserved.
    parts.push_back(NRM::Part(0));

    for (Part_ID part_id = 0; part_id < Interface_rpar.Get_EIR__Part__ID_Maximal(); ++part_id) {
        if (Interface_rpar.Get_EIR__Part__Exists(part_id)) {
            parts.push_back(NRM::Part(part_id));
        }
        
        //check that the part amount exists in the internal representation
        parts.back().Change_Amount(Interface_rpar.Get_EIR__Part__Amount_Initial(part_id));
        parts.back().Update_Previous_Amount();
        part_indices[part_id] = parts.size() - 1;
    }

    if(parts.size() < 2) {
        throw Worker_Exception("Zero parts in the Evolvix internal representation during NRM initialization.");
    }
}

void EMA::SSA_NRM::Initialize_Actions(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    
    // Prime the vector with a blank action. Element 0 is reserved.
    actions.push_back(Action(0));

    for (Action_ID action_id = 0; action_id < Interface_rpar.Get_EIR__Action__ID_Maximal(); ++action_id) {
        if (Interface_rpar.Get_EIR__Action__Exists(action_id)) {
            actions.push_back(Action(action_id));
            action_indices[action_id] = actions.size() - 1;
        }
    }
    
    if(actions.size() < 2) {
        throw Worker_Exception("Zero actions in the Evolvix internal representation during NRM initialization.");
    }
    
    Initialize_Affected_Parts(Interface_rpar);
    Initialize_Propensities(Interface_rpar);
}

void EMA::SSA_NRM::Initialize_Affected_Parts(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    
    affected_parts.resize(actions.size());

    for (std::size_t action_index = 1; action_index < actions.size(); action_index++) {
        for (const auto affected_part_id : Interface_rpar.Get_EIR__Action__AffectedBy_Part__ID(actions[action_index].ID())) {
            double Net_Change = Interface_rpar.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(actions[action_index].ID(), affected_part_id);
            if (Net_Change != 0.0){
                affected_parts[action_index].insert(std::pair<std::size_t, double>(part_indices[affected_part_id], Net_Change));
            }
        }
    }
}

void EMA::SSA_NRM::Initialize_Affected_Actions(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {

    affected_actions.resize(actions.size());
    
    // This is confusing... It finds all the actions that are affected by every other action by comparing affected_parts and parts_consumed

    for (std::size_t action_index_1st = 1; action_index_1st < actions.size(); action_index_1st++) {
        for (const auto affected_part : affected_parts[action_index_1st]) {
            for (std::size_t action_index_2nd = 1; action_index_2nd < actions.size(); action_index_2nd++) {
                for (const auto part_consumed_id : Interface_rpar.Get_EIR__Action__Parts_Consumed(actions[action_index_2nd].ID())) {
                    if (part_indices[part_consumed_id] == affected_part.first) {
                        affected_actions[action_index_1st].insert(action_index_2nd);
                    }
                }
            }
        }
    }
}

void EMA::SSA_NRM::Initialize_Propensities(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    //the index of the Memo_ID strings corresponds to a Part_ID
    const std::vector<std::string> Memo_IDs = Interface_rpar.Get_EIR__Part_Memo_IDs();
    
    for (std::size_t action_index = 1; action_index < actions.size(); action_index++) {
        //create the Propensity Function and set its expression
        std::string Propensity_Expression = Interface_rpar.Get_EIR__Action__PropensityFunction_MuParserString(actions[action_index].ID());
        actions[action_index].Set_Propensity_Function(Propensity_Expression, parts, Memo_IDs);
    }
}

void EMA::SSA_NRM::Initialize_Calendar(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {

    for (std::size_t action_index = 1; action_index < actions.size(); action_index++) {
        if (actions[action_index].Propensity() > 0)
        {
            double action_time = Draw_Exp_Dist_Event_Time(actions[action_index].Propensity());
            event_schedule.Add_Event(action_index, action_time);
        }
    }
}

void EMA::SSA_NRM::Start(Evolvix::Query::TimeSeries_Amounts_Manager& TSM_rpar) {

    TSM_rpar.Model_ref = this;

    if (!event_schedule.Next_Event()) {
        Set_Time(Time_Stop);
        TSM_rpar.Report_Requested_Amounts(Current_Time());
        ELOG(WARNING) << "No Actions occured. All initial propensities were zero.";
        return;
    }

    if (Current_Time() > Time_Stop) {
        Set_Time(Time_Stop);
        TSM_rpar.Report_Requested_Amounts(Current_Time());
        ELOG(WARNING) << "No Actions occured. Start time was after stop time.";
        return;
    }

    while (event_schedule.Next_Event()) {

        Step_Forward();

        if (Current_Time() > Time_Stop) {
            Set_Time(Time_Stop);
            TSM_rpar.Report_Requested_Amounts(Current_Time());
            break;
        }

        TSM_rpar.Report_Requested_Amounts(Current_Time());
    }
}

void EMA::SSA_NRM::Set_Time(const double new_time){

    Time_Epochs.clear();
    Time_Epochs.push_back(new_time);
    Time_Offset = 0;
}


void EMA::SSA_NRM::Begin_New_Epoch() {

    Time_Epochs.push_back(Time_Offset);
    event_schedule.Adjust_All_Events(-1 * Time_Offset);
    Time_Offset = 0.0;
}

double EMA::SSA_NRM::Current_Time() const {
    double current_time = 0;
    for (const auto epoch_time : Time_Epochs) current_time += epoch_time;
    current_time += Time_Offset;
    
    if (current_time > std::numeric_limits<double>::max()) {
        throw ::Evolvix::Worker_Exception("Simulation time has grown larger than a double");
    }
    return current_time;
}


double EMA::SSA_NRM::Draw_Exp_Dist_Event_Time(double event_propensity) {
    boost::random::exponential_distribution<> Exp_Dist;
    Exp_Dist.param(event_propensity);
    return Exp_Dist(RNG);
}

void EMA::SSA_NRM::Step_Forward() {

    // Get the ID of the next event
    E::Event_ID next_event = event_schedule.Next_Event();

    // Move time forward to next event
    Advance_Offset_Time_To(event_schedule.Next_Event_Time());

    // fire next event and update parts
    for (const auto affected_part : affected_parts[next_event]) {
        parts[affected_part.first].Change_Amount(affected_part.second);
    }

    // Update affected actions' propensities and firing times, then update the schedule
    double adjusted_magnitude = Time_Offset / POW_2_21;  // Save some calculations below
    for (const auto affected_action : affected_actions[next_event]) {
        actions[affected_action].Update_Propensity();
        if (actions[affected_action].Propensity() > 0.0)
        {
            double updated_firing_time = Draw_Exp_Dist_Event_Time(actions[affected_action].Propensity());
            
            if (!std::isinf(updated_firing_time)) {
                // Determine if the Time_Offset has grown too large in relation to the individual event times
                if (adjusted_magnitude > updated_firing_time) {
                    Begin_New_Epoch();
                    adjusted_magnitude = 0;
                }
                if (event_schedule.Scheduled_Event(affected_action)) {
                    event_schedule.Update_Event(affected_action, Time_Offset + updated_firing_time);
                }
                else {
                    event_schedule.Add_Event(affected_action, Time_Offset + updated_firing_time);
                }
            }
            else if (event_schedule.Scheduled_Event(affected_action)) {
                event_schedule.Cancel_Event(affected_action);
            }
        }
        else if (event_schedule.Scheduled_Event(affected_action)) {
            event_schedule.Cancel_Event(affected_action);
        }
    }
}

void EMA::SSA_NRM::Advance_Offset_Time_To(const double new_offset) {

    if (new_offset < Time_Offset) {
        throw ::Evolvix::Worker_Exception("Simulation time was being set backwards in SSA_NRM::Advance_Offset_Time_To.");
    }
    Time_Offset = new_offset;
}

Evolvix::Action_ID EMA::SSA_NRM::Next_Event() {
    return event_schedule.Next_Event();
}

void EMA::SSA_NRM::Set_Random_Number_Generator(E::Random_Number_Generator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_NRM::Get_Part_Amount(const Evolvix::Part_ID ID_vpar) const {
    return parts[part_indices.at(ID_vpar)].Get_Amount();
}

double EMA::SSA_NRM::Get_Part_Amount_PreviousTimeStep(const Evolvix::Part_ID ID_vpar) const {
    return parts[part_indices.at(ID_vpar)].Get_Previous_Amount();
}

double EMA::SSA_NRM::Get_Interpolated_Amount(const Evolvix::Part_ID ID_vpar, const double Time_vpar) const {
    return parts[part_indices.at(ID_vpar)].Get_Previous_Amount();
}

double EMA::SSA_NRM::Get_Interpolated_Time(const Evolvix::Part_ID ID_vpar, const double Amount_vpar) const {
    return Current_Time();
}