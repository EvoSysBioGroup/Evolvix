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
    
    resize_Parts_List(Interface_rpar.Get_EIR__Part__ID_Maximal());

    for (Part_ID part_id = 0; part_id < Interface_rpar.Get_EIR__Part__ID_Maximal(); ++part_id) {
        if (Interface_rpar.Get_EIR__Part__Exists(part_id)) {
            active_parts.insert(part_id);
            parts[part_id].Change_Amount(Interface_rpar.Get_EIR__Part__Amount_Initial(part_id));
            parts[part_id].Update_Previous_Amount();
        }
    }

    if(parts.size() < 1) {
        throw Worker_Exception("Zero parts in the Evolvix internal representation during NRM initialization.");
    }
}

void EMA::SSA_NRM::Initialize_Actions(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    
    resize_Actions_List(Interface_rpar.Get_EIR__Action__ID_Maximal());

    for (Action_ID action_id = 0; action_id < Interface_rpar.Get_EIR__Action__ID_Maximal(); ++action_id) {
        if (Interface_rpar.Get_EIR__Action__Exists(action_id)) {
            active_actions.insert(action_id);
        }
    }
    
    if(active_actions.size() < 1) {
        throw Worker_Exception("Zero actions in the Evolvix internal representation during NRM initialization.");
    }
    
    Initialize_Affected_Parts(Interface_rpar);
    Initialize_Propensities(Interface_rpar);
}

void EMA::SSA_NRM::Initialize_Affected_Parts(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    
    affected_parts.resize(actions.size());

    for (const auto action : active_actions) {
        for (const auto affected_part_id : Interface_rpar.Get_EIR__Action__AffectedBy_Part__ID(action)) {
            double Net_Change = Interface_rpar.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(action, affected_part_id);
            if (Net_Change != 0.0){
                NRM::Part* Affected_Part_ptr = &parts[affected_part_id];
                affected_parts[action].insert(std::pair<std::size_t, double>(affected_part_id, Net_Change));
                actions[action].Add_Affected_Part(&parts[affected_part_id], Net_Change);
            }
        }
    }
}

void EMA::SSA_NRM::Initialize_Affected_Actions(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {

    affected_actions.resize(actions.size());
    
    // This is confusing... It finds all the actions that are affected by every other action by comparing affected_parts from the first action with parts_consumed of the second action

    for (const auto action_1st : active_actions) {
        for (const auto& affected_part : affected_parts[action_1st]) {
            for (const auto action_2nd : active_actions) {

                std::vector<Evolvix::Part_ID> parts_consumed = Interface_rpar.Get_EIR__Action__Parts_Consumed(action_2nd);
                
                for (const auto part_consumed_id : parts_consumed) {
                    if (part_consumed_id == parts[affected_part.first].ID()) {
                        affected_actions[action_1st].insert(action_2nd);
                    }
                }
            }
        }
    }
}

void EMA::SSA_NRM::Initialize_Propensities(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {
    //the index of the Memo_ID strings corresponds to a Part_ID
    const std::vector<std::string> Memo_IDs = Interface_rpar.Get_EIR__Part_Memo_IDs();
    
    for (const auto action : active_actions) {
        //create the Propensity Function and set its expression
        std::string Propensity_Expression = Interface_rpar.Get_EIR__Action__PropensityFunction_MuParserString(action);
        actions[action].Set_Propensity_Function(Propensity_Expression, parts, Memo_IDs);
    }
}

void EMA::SSA_NRM::Initialize_Calendar(const Evolvix::Internal_Rep::Interface_Output& Interface_rpar) {

    for (const auto active_action : active_actions) {
        if (actions[active_action].Propensity() > 0.0)
        {
            double action_time = Draw_Exp_Dist_Event_Time(actions[active_action].Propensity());
            if (!std::isinf(action_time)) {
                if (!(action_time < 0.0)) {
                    event_calendar.Add_Event(active_action, action_time);
                }
                else {
                    throw ::Evolvix::Worker_Exception("Negative event time in NRM calendar initialization.");
                }
            }
        }
    }
}

void EMA::SSA_NRM::Start(Evolvix::Query::TimeSeries_Amounts_Manager& TSM_rpar) {

    TSM_rpar.Model_ref = this;

    if (event_calendar.Next_Event() == event_calendar.NULL_EVENT) {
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

    while (event_calendar.Next_Event() != event_calendar.NULL_EVENT) {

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
    Time_Offset = 0.0;
}


void EMA::SSA_NRM::Begin_New_Epoch() {

    Time_Epochs.push_back(Time_Offset);
    event_calendar.Adjust_All_Events(-1 * Time_Offset);
    Time_Offset = 0.0;
}

double EMA::SSA_NRM::Current_Time() const {
    double current_time = 0.0;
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
    E::Event_ID next_event = event_calendar.Next_Event();

    // Move time forward to next event
    Advance_Offset_Time_To(event_calendar.Next_Event_Time());

    // fire next event and update parts
    for (const auto& affected_part : affected_parts[next_event]) {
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
                    adjusted_magnitude = 0.0;
                }
                if (event_calendar.Scheduled_Event(affected_action)) {
                    event_calendar.Update_Event(affected_action, Time_Offset + updated_firing_time);
                }
                else {
                    event_calendar.Add_Event(affected_action, Time_Offset + updated_firing_time);
                }
            }
            else if (event_calendar.Scheduled_Event(affected_action)) {
                event_calendar.Cancel_Event(affected_action);
            }
        }
        else if (event_calendar.Scheduled_Event(affected_action)) {
            event_calendar.Cancel_Event(affected_action);
        }
    }
}

void EMA::SSA_NRM::resize_Actions_List(std::size_t new_size){
    if (new_size > actions.size()) {
        for (std::size_t new_action_id = actions.size(); new_action_id < new_size; new_action_id++) {
            actions.push_back(Action(new_action_id));
        }
    }
    else if (new_size < actions.size()) {
        actions.resize(new_size);
    }
}

void EMA::SSA_NRM::resize_Parts_List(std::size_t new_size){
    if (new_size > parts.size()) {
        for (std::size_t new_part_id = parts.size(); new_part_id < new_size; new_part_id++) {
            parts.push_back(NRM::Part(new_part_id));
        }
    }
    else if (new_size < parts.size()) {
        parts.resize(new_size);
    }
}

void EMA::SSA_NRM::Advance_Offset_Time_To(const double new_offset) {

    if (new_offset < Time_Offset) {
        throw ::Evolvix::Worker_Exception("Simulation time was being set backwards in SSA_NRM::Advance_Offset_Time_To.");
    }
    Time_Offset = new_offset;
}

Evolvix::Action_ID EMA::SSA_NRM::Next_Event() {
    return event_calendar.Next_Event();
}

void EMA::SSA_NRM::Set_Random_Number_Generator(E::Random_Number_Generator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_NRM::Get_Part_Amount(const Evolvix::Part_ID ID_vpar) const {
    return parts[ID_vpar].Get_Amount();
}

double EMA::SSA_NRM::Get_Part_Amount_PreviousTimeStep(const Evolvix::Part_ID ID_vpar) const {
    return parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_NRM::Get_Interpolated_Amount(const Evolvix::Part_ID ID_vpar, const double Time_vpar) const {
    return parts[ID_vpar].Get_Previous_Amount();
}

double EMA::SSA_NRM::Get_Interpolated_Time(const Evolvix::Part_ID ID_vpar, const double Amount_vpar) const {
    return Current_Time();
}