/// 
///  @file  Tau_Leap.hpp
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

#ifndef Tau_Leap_hpp
#define Tau_Leap_hpp

#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap_Action.hpp"
#include "Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap_Part.hpp"
#include "Evolvix_Headers/Tool/Random_Number_Generator.hpp"
#include "Evolvix_Headers/Workers/Worker_Exception.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"
#include "boost/unordered_map.hpp"
#include "boost/bind.hpp"
#include "boost/smart_ptr/shared_ptr.hpp"

#include "muParser/muParser.h"

#include <fstream>
#include <limits>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace Evolvix {
namespace Model_Analyzer {
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   todo
    ///
    ////////////////////////////////////////////////////////////////////////////////
    class Tau_Leap : public Model_Analyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///  @details   Actual initialization is done by Initialize()
        ///
        Tau_Leap();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor.
        ///
        virtual ~Tau_Leap();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the simulator, and afterwards it is ready to start.
        ///  @details   Uses the interface to get information about the Evolvix model, and uses that information to initialize the simulator.
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void Initialize(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Resets the simulator to its initial state.
        ///
        void Reset(const Internal_Rep::Interface_Output&);
        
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
        void Set_Random_Number_Generator(boost::shared_ptr
                                         <::Evolvix::Random_Number_Generator>
                                         RNG_ptr_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the propensity functions of all the Actions.
        ///
        void Set_All_Propensity_Functions(const std::vector<
                                          std::pair<std::string, std::string>>&
                                          All_Propensity_Functions_rpar,
                                          
                                          const std::vector<std::string>&
                                          Memo_IDs_rpar);
        
        void Print_Propensity_Functions() const;
        
        virtual double Get_Part_Amount(const Part_ID) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Part_ID that determines which Part's Amount will be returned.
        ///  @return    The Part's current Amount.
        ///
        std::pair<double, double> Get_Part_Amounts(const Part_ID) const;
        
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
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return     double which is the current time.
        ///
        double Get_Current_Time() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Finds the next action that will occur. Needs to be
        ///             called before calling Step_Forward_In_Time()
        ///  @return    double which is the time to the next event.
        ///             Can return infinity.
        ///
        double Get_Time_Of_Next_Event();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The simulation executes a single Action and moves forward in time.
        ///
        void Step_Forward_In_Time();

    private:
        double Current_Time; ///< Start time of the simulation.
        
        ///  @brief     Generates the random variables that are used to produce
        //              the stochastic time series.
        boost::shared_ptr<::Evolvix::Random_Number_Generator> RNG_ptr;
        
        std::vector<Tau_Leap_Action> Actions; ///< Stores all of the Tau_Leap_Actions in the model.
        
        std::vector<std::pair<Tau_Leap_Part, Tau_Leap_Part>> Parts; ///< Stores all of the Parts in the model for the first Poisson process.
        
        boost::unordered_map<Action_ID, std::vector<Tau_Leap_Action*>> Propensity_Dependencies; ///< Use an Action_ID to look up which propensities are dependent on the Tau_Leap_Action.
        
        Tau_Leap_Action* Current_Action_ptr;
        
        double Time_Of_Next_Event;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Parts.
        ///  @details   Sets Parts' Amount and ID member variables.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Tau_Leap_Actions.
        ///  @details   Sets the Tau_Leap_Actions' ID, Propensity_Function, and Affected_Parts member variables.
        ///  @param      Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Actions(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes all of the Tau_Leap_Actions' Affected_Parts member variable.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Affected_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the propensity functions of an Action.
        ///
        void Set_Propensity_Functions(const ::Evolvix::Action_ID ID_vpar,
                                      const std::pair
                                        <std::string, std::string>&
                                        Propensity_Functions_rpar,
                                      const std::vector<std::string>& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes Propensity_Dependencies.
        ///
        void Initialize_Propensity_Dependencies(const std::vector<std::string>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Action_ID of the Tau_Leap_Action whose dependent propensities will be returned.
        ///  @return    std::vector<Tau_Leap_Action*> whose elements point to the Tau_Leap_Actions with dependent propensities.
        ///
        std::vector<Tau_Leap_Action*> Get_Dependent_Propensities(const Action_ID,
                                                        const std::vector<std::string>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Checks to see if there is a Part within both of the parameters.
        ///  @param     std::vector<Part_ID>
        ///  @param     mu::varmap_type which contains Memo_IDs of Parts
        ///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///  @return    bool that returns true if the two parameters share a Part
        bool Check_For_Shared_Part_ID(const std::vector<Part_ID>&,
                                      const mu::varmap_type&,
                                      const std::vector<std::string>&) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates Tau_Leap_Action event times.
        ///  @details   Only updates the propensities that change after an Tau_Leap_Action occurs.
        ///  @param     Action_ID tells the function which Tau_Leap_Action occurred,
        ///             so it can determined which propensities need to be updated.
        ///
        void Update_Event_Times();
    };
}}

#endif