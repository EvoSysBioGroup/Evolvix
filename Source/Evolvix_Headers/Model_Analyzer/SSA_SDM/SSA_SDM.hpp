/// 
///  @file  SSA_SDM.hpp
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

#ifndef SSA_SDM_hpp
#define SSA_SDM_hpp

#include <fstream>
#include <limits>
#include <unordered_map>
#include <memory>

#include "boost/bind.hpp"
#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"

#include <Evolvix_Headers/Tool/propensity_function_utils.hpp>
#include "Evolvix_Headers/Tool/random_number_generator.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include "Evolvix_Headers/Workers/worker_exception.hpp"
#include "Evolvix_Headers/Model_Analyzer/model_analyzer.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/action.hpp"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace Evolvix {
namespace Analyzers {
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Produces a stochastic time series of a system of Parts and Actions.
    ///  @details Implements the Sorting Direct Method (J. M. McCollum, et. al.,
    ///           Comput Biol Chem, vol. 30, no. 1, pp. 39–49, Feb. 2006)
    ////////////////////////////////////////////////////////////////////////////////
    class SSA_SDM : public ModelAnalyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the simulator, and afterwards it is ready to start.
        ///  @details   Uses the interface to get information about the Evolvix model, and uses that information to initialize the simulator.
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void initialize(Task_ptr);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Starts the simulation.
        ///  @details   Can be called after Initialize() completes.  Returns when the simulation time exceeds the stop time.
        ///
        virtual void start(Evolvix::Query::EvolvixTSO&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the pseudorandom number generator.
        ///  @details   When the generator is used by the simulator, the state of the generator changes.
        ///  @param     Random_Number_Generator to be used by the stochatic simulation algorithm.
        ///
        void setRandomNumberGenerator(::Evolvix::Random_Number_Generator&);
                
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current time in the simulation.
        ///
        double getTime() const;
        
    private:
        ::Evolvix::Random_Number_Generator rng; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double total_propensity; ///< The total propensity at the current time within the simulation.
        
        double time_offset; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        std::vector<double> time_epochs; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        double time_stop; ///< Time to end the simulation.  Not wall clock time.

        std::vector<Action_ptr> actions; ///< The Actions are loosely sorted by how often they occur.
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Sets the current simulation time.
        ///  @param    double that the current time will be set to.
        ///
        void setCurrentTime(const double);
        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The time to the next Action is exponentially distributed, and the parameter is equal to the Total_Propensity.
        ///  @return    Time to the next Action.
        ///
        void stepForwardInTime();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Advances the current simulation time.
        ///  @param    double that the will be added to the current simulation time.
        ///
        void advanceTime(const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The next Action is chosen based on the Actions' propensities.
        ///  @return    Action_ID of the next reaction.
        ///
        Action_ptr getNextAction();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Move the Action toward the front of the Sorted_Actions.
        ///  @param     The iterator indicates which Action should be moved forward.
        ///
        void moveActionForward(const std::vector<Action_ptr>::iterator);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates Action propensities and the Total_Propensity.
        ///  @details   Only updates the propensities that change after an Action occurs.
        ///  @param     Action_ID tells the function which Action occurred, so it can determined which propensities need to be updated.
        ///
        void updatePropensities(Action_ptr);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Actions.
        ///  @details   Sets the actions' ID, Propensity_Function, and Affected_Parts member variables.
        ///  @param      Interface which provides access to the Internal_Rep.
        ///
        void initializeModel(Model_ptr);
        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Action_ID of the Action whose dependent propensities will be returned.
        ///  @return    std::vector<Action*> whose elements point to the Actions with dependent propensities.
        ///
        void setDependentPropensities(Action_ptr);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Checks to see if there is a Part within both of the parameters.
        ///  @param     std::vector<Part_ID>
        ///  @param     mu::varmap_type which contains Memo_IDs of Parts
        ///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///  @return    bool that returns true if the two parameters share a Part
        bool checkForSharedPart(const std::vector<Symbol_ptr>&,
                                const mu::varmap_type&) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates the Total_Propensity by adding the first parameter and subtracting the second parameter.
        ///  @details   Keeps a running total of the accumulated round-off
        ///             error and recalculates the Total_Propensity when the error exceeds the random number generator's resolution.
        ///  @param     double which is added to the Total_Propensity
        ///  @param     double which is subtracted from the Total_Propensity
        ///
        void updateTotalPropensity(const double&, const double&);
    };
}}

#endif