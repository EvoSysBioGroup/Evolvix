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
namespace EMA = ::Evolvix::Analyzers;

EMA::SSA_NRM::SSA_NRM()
: POW_2_21(pow(2, 21))
{}

void EMA::SSA_NRM::initialize(Task_ptr task) {
    
#if defined(__linux__) || defined(__APPLE__)
    std::ifstream dev_random("/dev/urandom", std::ios::in|std::ios::binary);
    assert(!dev_random.fail());
    
    //read a 32 byte block
    int block;
    dev_random.read((char*)&block, sizeof(int));
    rng.Seed(block);
#elif _WIN32
    /// \todo The simulations need to be at least 1 millisecond apart,
    /// which should be the case, but we shouldn't rely on it.
    rng.Seed((uint32_t)GetTickCount());
#else
    rng.Seed(0);
    ELOG(WARNING) << "Can't detect the OS, so the random number generator"
    "seed is defaulting to zero.";
#endif
    
    auto model = task->model;
    auto simulator = task->simulator;
    
    time_offset = 0;
    setTime(simulator->start_time);
    
    time_stop = simulator->stop_time;
    initializeModel(model);
    initializeCalendar();
}

void EMA::SSA_NRM::initializeModel(Model_ptr model) {
    auto parts = model->getParts();
    if(parts.empty()) throw Worker_Exception("Zero parts in the Evolvix internal representation");
    
    auto model_actions = model->getActions();
    if(model_actions.empty()) throw Worker_Exception("Zero actions in the Evolvix internal representation.");
    
    Action_ID id = 0;
    for(auto& model_action : model_actions) {
        auto current_action = std::make_shared<NRM::Action>(id);
        actions[id] = current_action;
        
        auto affected_parts = model->getPartsOfAction(model_action);
        
        for(auto& affected_part : affected_parts) {
            auto net_change = tool::getNetChange(affected_part, model_action);
            if(net_change != 0) current_action->addAffectedPart(affected_part, net_change);
        }
        
        current_action->setPropensityFunction(tool::getPropensity(model_action), affected_parts);
        id++;
    }
    
    for(auto& action : actions) setDependentPropensities(action.second);
}

void EMA::SSA_NRM::setDependentPropensities(NRM::Action_ptr dependent_action) {
    std::vector<NRM::Action_ptr> dependent_propensities;
    auto parts_affected = action->getAffectedParts();
    
    //for each action, look to see if its propensity function uses any of the parts affected
    for(auto& action : actions) {
        auto propensity_function = action.second->getPropensityFunction();
        auto variables = propensity_function.GetUsedVar();
        
        if(checkForSharedPart(parts_affected, variables)) dependent_propensities.push_back(action.second);
    }
    dependent_action->setPropensityDependencies(dependent_propensities);
}

bool EMA::SSA_NRM::checkForSharedPart(const std::vector<Symbol_ptr>& parts_affected,
                                      const mu::varmap_type& variables) const {
    for(auto& variable : variables) {
        auto name = variable.first;
        
        for(auto& part : parts_affected){
            if(name == part->name) return true;
        }
    }
    return false;
}

void EMA::SSA_NRM::initializeCalendar() {

    for (const auto action : actions) {
        if (action.second->getPropensity() > 0.0)
        {
            double action_time = Draw_Exp_Dist_Event_Time(action.second->getPropensity());
            if (!std::isinf(action_time)) {
                if (!(action_time < 0.0)) {
                    event_calendar.Add_Event(action.first, action_time);
                }
                else {
                    throw ::Evolvix::Worker_Exception("Negative event time in NRM calendar initialization.");
                }
            }
        }
    }
}

void EMA::SSA_NRM::start(Evolvix::Query::EvolvixTSO& tso) {
    if (event_calendar.Next_Event() == event_calendar.NULL_EVENT) {
        setTime(time_stop);
        tso.report(getTime());
        ELOG(WARNING) << "No Actions occured. All initial propensities were zero.";
        return;
    }

    if (getTime() > time_stop) {
        setTime(time_stop);
        tso.report(getTime());
        ELOG(WARNING) << "No Actions occured. Start time was after stop time.";
        return;
    }

    while (event_calendar.Next_Event() != event_calendar.NULL_EVENT) {

        Step_Forward();

        if (getTime() > time_stop) {
            setTime(time_stop);
            tso.report(getTime());
            break;
        }
        tso.report(getTime());
    }
}

void EMA::SSA_NRM::setTime(const double new_time){

    time_epochs.clear();
    time_epochs.push_back(new_time);
    time_offset = 0.0;
}


void EMA::SSA_NRM::Begin_New_Epoch() {

    time_epochs.push_back(time_offset);
    event_calendar.Adjust_All_Events(-1 * time_offset);
    time_offset = 0.0;
}

double EMA::SSA_NRM::getTime() const {
    double current_time = 0.0;
    for (const auto epoch_time : time_epochs) current_time += epoch_time;
    current_time += time_offset;
    
    if (current_time > std::numeric_limits<double>::max()) {
        throw ::Evolvix::Worker_Exception("Simulation time has grown larger than a double");
    }
    return current_time;
}


double EMA::SSA_NRM::Draw_Exp_Dist_Event_Time(double event_propensity) {
    boost::random::exponential_distribution<> Exp_Dist;
    Exp_Dist.param(event_propensity);
    return Exp_Dist(rng);
}

void EMA::SSA_NRM::Step_Forward() {

    // Get the ID of the next event
    E::Event_ID next_event = event_calendar.Next_Event();

    // Move time forward to next event
    Advance_OffsetTime_To(event_calendar.Next_Event_Time());

    // Update affected actions' propensities and firing times, then update the schedule
    double adjusted_magnitude = time_offset / POW_2_21;  // Save some calculations below
    for (const auto affected_action : actions[next_event]) {
        actions[affected_action].Update_Propensity();
        if (actions[affected_action].Propensity() > 0.0)
        {
            double updated_firing_time = Draw_Exp_Dist_Event_Time(actions[affected_action].Propensity());
            
            if (!std::isinf(updated_firing_time)) {
                // Determine if the time_offset has grown too large in relation to the individual event times
                if (adjusted_magnitude > updated_firing_time) {
                    Begin_New_Epoch();
                    adjusted_magnitude = 0.0;
                }
                if (event_calendar.Scheduled_Event(affected_action)) {
                    event_calendar.Update_Event(affected_action, time_offset + updated_firing_time);
                }
                else {
                    event_calendar.Add_Event(affected_action, time_offset + updated_firing_time);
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

void EMA::SSA_NRM::Advance_OffsetTime_To(const double new_offset) {
    if (new_offset < time_offset) {
        throw ::Evolvix::Worker_Exception("Simulation time was being set backwards in SSA_NRM::Advance_OffsetTime_To.");
    }
    time_offset = new_offset;
}

Evolvix::Action_ID EMA::SSA_NRM::Next_Event() { return event_calendar.Next_Event();}
void EMA::SSA_NRM::Set_Random_Number_Generator(E::Random_Number_Generator& rng_vpar) { rng = rng_vpar;}