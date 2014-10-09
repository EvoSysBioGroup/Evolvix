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

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/ssa_sdm.hpp"

namespace E = ::Evolvix;
namespace EMA = ::Evolvix::Analyzers;

void EMA::SSA_SDM::initialize(Task_ptr task) {
    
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
    
    time_offset = simulator->start_time;
    time_stop   = simulator->stop_time;
    
    total_propensity = 0;
    time_epochs.push_back(0);
    
    initializeModel(model);
}

void EMA::SSA_SDM::initializeModel(Model_ptr model) {
    auto parts = model->getParts();
    if(parts.empty()) throw Worker_Exception("Zero parts in the Evolvix internal representation");
    
    auto model_actions = model->getActions();
    if(model_actions.empty()) throw Worker_Exception("Zero actions in the Evolvix internal representation.");

    for(auto& model_action : model_actions) {
        auto current_action = std::make_shared<Action>();
        actions.push_back(current_action);
        
        auto affected_parts = model->getPartsOfAction(model_action);
        
        for(auto& affected_part : affected_parts) {
            auto net_change = tool::getNetChange(affected_part, model_action);
            if(net_change != 0) current_action->addAffectedPart(affected_part, net_change);
        }

        current_action->setPropensityFunction(tool::getPropensity(model_action), affected_parts);
        updateTotalPropensity(current_action->getPropensity(), 0);
    }
    
    for(auto& action : actions) setDependentPropensities(action);
}

void EMA::SSA_SDM::setDependentPropensities(EMA::Action_ptr action) {
    std::vector<EMA::Action_ptr> dependent_propensities;
    auto parts_affected = action->getAffectedParts();
    
    //for each action, look to see if its propensity function uses any of the parts affected
    for(auto& action : actions) {
        auto propensity_function = action->getPropensityFunction();
        auto variables = propensity_function.GetUsedVar();
        
        if(checkForSharedPart(parts_affected, variables)) dependent_propensities.push_back(action);
    }
    action->setPropensityDependencies(dependent_propensities);
}

bool EMA::SSA_SDM::checkForSharedPart(const std::vector<Symbol_ptr>& parts_affected,
                                      const mu::varmap_type& variables) const {
    for(auto& variable : variables) {
        auto name = variable.first;

        for(auto& part : parts_affected){
            if(name == part->name) return true;
        }
    }
    return false;
}

void EMA::SSA_SDM::start(Evolvix::Query::EvolvixTSO& tso) {
   tso.report(getTime());
    
    if(total_propensity == 0) {
        setCurrentTime(time_stop);
        auto time = getTime();
        tso.report( getTime());
        ELOG(WARNING) << "No Actions occured. All initial propensities were zero.";
        return;
    }
    
    while(true) {
        stepForwardInTime();
        if(getTime() > time_stop) {
            setCurrentTime(time_stop);
            tso.report(getTime());
            break;
        }
        
        auto action = getNextAction();
        action->execute();
        
        updatePropensities(action);
        tso.reportWithHint(getTime(), action->getAffectedParts());
        
        if(total_propensity == 0) {
            setCurrentTime(time_stop);
            tso.report(getTime());
            break;
        }
    }
}

void EMA::SSA_SDM::setCurrentTime(const double time) {
    time_offset = time;
    time_epochs.clear();
    time_epochs.push_back(0);
}

double EMA::SSA_SDM::getTime() const {
    double current_time = 0;

    for(auto& time_epoch : time_epochs) current_time += time_epoch;
    
    current_time += time_offset;
    
    if(current_time > std::numeric_limits<double>::max()) {
        throw ::Evolvix::Worker_Exception("Simulation time larger than a double");
    }
    return current_time;
}

void EMA::SSA_SDM::stepForwardInTime() {
    boost::random::exponential_distribution<> exp_dist;
    exp_dist.param(total_propensity);
    advanceTime(exp_dist(rng));
}

void EMA::SSA_SDM::advanceTime(const double increment) {
    //assumes that size of RNG's result type is 32 bits
    const double POW_2_21 = pow(2,21);
    assert(sizeof(rng.max() == 4));
    
    //if we need do not need to reset the offset
    if(time_offset < POW_2_21 * increment) {
        time_offset += increment;
    } else { //need to reset the offset
        assert(!time_epochs.empty());
        
        //if the last epoch is not too big
        if(time_epochs.back() < POW_2_21 * time_offset) {
            time_epochs.back() += time_offset;
            time_offset = increment;
        } else { //the last epoch is too big
            time_epochs.push_back(time_offset);
            time_offset = increment;
        }
    }
}

EMA::Action_ptr EMA::SSA_SDM::getNextAction() {
    boost::random::uniform_real_distribution<> U01_dist;
    double random_num = total_propensity * U01_dist(rng);
    double partial_sum = 0;
    
    //When we exit the loop, Action_it tells us the next Action
    auto action_it = actions.begin();

    for(; action_it != actions.end(); ++action_it) {
        partial_sum += (*action_it)->getPropensity();
        if(partial_sum > random_num) break;
    }
    auto next_action = *action_it;
    moveActionForward(action_it);
    return next_action;
}

void EMA::SSA_SDM::moveActionForward(const std::vector<EMA::Action_ptr>::iterator action_it) {
    if(*action_it != actions.front()) {
        std::swap(*action_it, *(action_it - 1));
    }
}

void EMA::SSA_SDM::updatePropensities(EMA::Action_ptr action) {
    bool propensity_went_to_zero = false;
    
    for(auto& dependent_action : action->getPropensityDependencies()) {
        double old_propensity;
        double new_propensity;
        dependent_action->updatePropensity(old_propensity, new_propensity);

        updateTotalPropensity(new_propensity, old_propensity);
        
        //check if the an action's propensity dropped to zero
        propensity_went_to_zero = (new_propensity == 0 && old_propensity > 0);
    }
    
    //make sure there's at least one nonzero propensity
    if(propensity_went_to_zero) {
        auto it = std::find_if(actions.begin(), actions.end(), boost::bind(&Action::getPropensity, _1) > 0);
        if(it == actions.end()) total_propensity = 0;
    }
}

void EMA::SSA_SDM::updateTotalPropensity(const double& add, const double& sub) {
    //this function assumes that AbsErrUpperBound is accurate, but it may not
    //matter, because it seems to drastically overestimates the actual error
    //nevertheless, it would be good to double-check that with some analysis
    static double AbsErrUpperBound = 0;
    
    //evaluates to 2^-32 for a 32 bit random number generator
    const static double MaxRelErr = pow(2, -1 * (double)sizeof(rng.max()) * CHAR_BIT);
    
    //see "Errors in Summation" in
    //"What Every Computer Scientist Should Know About Floating-Point Arithmetic"
    //there are three terms, so the error is 3*epsilon
    //note that std lib's epsilon is twice the epsilon the article refers to
    //see "Variant definitions" in the Wikipedia page on machine epsilon
    AbsErrUpperBound += (total_propensity + add - sub) * 1.5 * std::numeric_limits<double>::epsilon();
    
    //might have smaller floating errors if the propensities are subtracted
    //and added to the Total_Propensity instead of adding the net change
    //I don't know how to force the compiler to actually do it
    total_propensity += add;
    total_propensity -= sub;
    
    if(AbsErrUpperBound > MaxRelErr * total_propensity) {
        //recalculate total_propensity
        total_propensity = 0;
        for(auto& action : actions) total_propensity += action->getPropensity();
        AbsErrUpperBound = actions.size() * std::numeric_limits<double>::epsilon();
    }
}

void EMA::SSA_SDM::setRandomNumberGenerator(E::Random_Number_Generator& rng){this->rng = rng;}
