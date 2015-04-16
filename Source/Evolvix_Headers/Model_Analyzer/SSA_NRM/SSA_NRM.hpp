/// 
///  @file  SSA_NRM.hpp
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

#ifndef SSA_NRM_hpp
#define SSA_NRM_hpp

#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_NRM/Action.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_NRM/Schedule.hpp"
#include "Evolvix_Headers/Tool/Random_Number_Generator.hpp"
#include "Evolvix_Headers/Workers/Worker_Exception.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"

#include "muParser/muParser.h"

#include <fstream>
#include <limits>
#include <vector>
#include <map>
#include <set>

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
    class SSA_NRM : public ModelAnalyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///  @details   Actual initialization is done by Initialize()
        ///
        SSA_NRM();
        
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
        void Set_Random_Number_Generator(::Evolvix::Random_Number_Generator&);
        
    private:
        ::Evolvix::Random_Number_Generator rng; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double time_offset; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        std::vector<double> time_epochs; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        double time_stop; ///< Time to end the simulation.  Not wall clock time.
        
        std::unordered_map<Action_ID, NRM::Action_ptr> actions; ///< The Actions are loosely sorted by how often they occur.
        
        NRM::Schedule event_calendar;

        const double POW_2_21;

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Sets the current simulation time. Should only be used to initialize the simulation.
        ///  @param    double that the current time will be set to.
        ///
        void setTime(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Starts a new epoch and resets time_offset to 0.
        ///
        void Begin_New_Epoch();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current time in the simulation.
        ///
        double getTime() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Draws a number from an exponential distribution based on an events propensity
        ///  @param    double that is the events propensity
        ///  @return   double Event time relative to current time
        ///
        double Draw_Exp_Dist_Event_Time(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Moves the simulation forward the next event time and fires the event
        ///
        void Step_Forward();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Advances the current simulation time by setting the offset into the future
        ///  @param    double that the offset will be set to
        ///
        void Advance_OffsetTime_To(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The next event is chosen based on the first item in the event calendar (shortest time to fire).
        ///  @return    Event_ID of the next event.
        ///
        Evolvix::Action_ID Next_Event();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Action_ID of the Action whose dependent propensities will be returned.
        ///  @return    std::vector<Action*> whose elements point to the Actions with dependent propensities.
        ///
        void setDependentPropensities(NRM::Action_ptr);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Actions.
        ///  @details   Sets the actions' ID, Propensity_Function, and Affected_Parts member variables.
        ///  @param      Interface which provides access to the Internal_Rep.
        ///
        void initializeModel(Model_ptr);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the event calendar.
        ///  @details   Populates the calendar with all the currently known events
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void initializeCalendar();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Checks to see if there is a Part within both of the parameters.
        ///  @param     std::vector<Part_ID>
        ///  @param     mu::varmap_type which contains Memo_IDs of Parts
        ///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///  @return    bool that returns true if the two parameters share a Part
        bool checkForSharedPart(const std::vector<Symbol_ptr>&,
                                const mu::varmap_type&) const;
    };
}}

#endif