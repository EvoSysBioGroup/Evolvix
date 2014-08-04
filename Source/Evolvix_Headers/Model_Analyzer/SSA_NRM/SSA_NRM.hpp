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
#include "Evolvix_Headers/Model_Analyzer/SSA_NRM/Part.hpp"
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
namespace Model_Analyzer {
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Produces a stochastic time series of a system of Parts and Actions.
    ///  @details Implements the Sorting Direct Method (J. M. McCollum, et. al.,
    ///           Comput Biol Chem, vol. 30, no. 1, pp. 39–49, Feb. 2006)
    ////////////////////////////////////////////////////////////////////////////////
    class SSA_NRM : public Model_Analyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///  @details   Actual initialization is done by Initialize()
        ///
        SSA_NRM();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor.
        ///
        virtual ~SSA_NRM();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the simulator, and afterwards it is ready to start.
        ///  @details   Uses the interface to get information about the Evolvix model, and uses that information to initialize the simulator.
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void Initialize(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Starts the simulation.
        ///  @details   Can be called after Initialize() completes.  Returns when the simulation time exceeds the stop time.
        ///
        virtual void Start(Query::TimeSeries_Amounts_Manager&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the pseudorandom number generator.
        ///  @details   When the generator is used by the simulator, the state of the generator changes.
        ///  @param     Random_Number_Generator to be used by the stochatic simulation algorithm.
        ///
        void Set_Random_Number_Generator(::Evolvix::Random_Number_Generator&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Part_ID that determines which Part's Amount will be returned.
        ///  @return    The Part's current Amount.
        ///
        virtual double Get_Part_Amount(const Evolvix::Part_ID) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Part_ID that determines which Part's previous Amount will be returned.
        ///  @return    The Part Amount at the previous time step.
        ///
        virtual double Get_Part_Amount_PreviousTimeStep(const Part_ID) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Part_ID that determines which Part's previous Amount will be returned.
        ///  @param     double that is not used
        ///  @return    The Part Amount at the previous time step.
        ///
        virtual double Get_Interpolated_Amount(const Part_ID, const double) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Returns the previous time before the most recent time step.
        ///  @param     Part_ID of the Part whose Amount we are interested in
        ///  @param     double which is the Amount of the Part
        ///  @return    double which is the time before the most recent time step.
        ///
        virtual double Get_Interpolated_Time(const Part_ID, const double) const;
        
    private:
        ::Evolvix::Random_Number_Generator RNG; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double Time_Offset; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        std::vector<double> Time_Epochs; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        double Time_Stop; ///< Time to end the simulation.  Not wall clock time.

        std::vector<Action> actions; ///< Stores all of the Actions in the model.
        std::set<Evolvix::Action_ID> active_actions; ///< Used to track which actions are active in this simulation
        
        std::vector<NRM::Part> parts; ///< Stores all of the Parts in the model.
        std::set<Evolvix::Part_ID> active_parts; ///< Used to track which parts are active in this simulation
        
        std::vector<std::set<std::size_t>> affected_actions; ///< Associates an action (primary index same as the actions vector) with other actions that require a propensity update when the primary action is fired
        std::vector<std::set<std::pair<std::size_t, double>>> affected_parts; ///< Associates an action (primary index same as the actions vector) with parts that are changed when the action fires
        
        NRM::Schedule event_calendar;

        const double POW_2_21;

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Sets the current simulation time. Should only be used to initialize the simulation.
        ///  @param    double that the current time will be set to.
        ///
        void Set_Time(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Starts a new epoch and resets time_offset to 0.
        ///
        void Begin_New_Epoch();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current time in the simulation.
        ///
        double Current_Time() const;
        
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
        void Advance_Offset_Time_To(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The next event is chosen based on the first item in the event calendar (shortest time to fire).
        ///  @return    Event_ID of the next event.
        ///
        Evolvix::Action_ID Next_Event();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Parts.
        ///  @details   Sets Parts' Amount and ID member variables.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Actions.
        ///  @details   Sets the actions' ID, Propensity_Function, and Affected_Parts member variables.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Actions(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the event calendar.
        ///  @details   Populates the calendar with all the currently known events
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Calendar(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes all of the actions' Affected_Parts member variable.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Affected_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes all of the parts' Affected_Actions list.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Affected_Actions(const Internal_Rep::Interface_Output&);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the propensities and the propensity functions.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Propensities(const Internal_Rep::Interface_Output&);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Changes the size of the action list
        ///  @param     The new size of the list as std::size_t
        ///
        void resize_Actions_List(std::size_t);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Changes the size of the part list
        ///  @param     The new size of the list as std::size_t
        ///
        void resize_Parts_List(std::size_t);

    };
}}

#endif