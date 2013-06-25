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

#ifndef SSA_SDM_Test_SDM_Simulator_hpp
#define SSA_SDM_Test_SDM_Simulator_hpp

#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/RandomNumberGenerator.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Action.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"

#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"
#include "boost/unordered_map.hpp"

namespace Evolvix {
namespace Model_Analyzer {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Produces a stochastic time series of a system of Parts and Actions.
    ///  @details Implements the Sorting Direct Method (J. M. McCollum, et. al., Comput Biol Chem, vol. 30, no. 1, pp. 39–49, Feb. 2006)
    ////////////////////////////////////////////////////////////////////////////////
    class SSA_SDM : public Model_Analyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///  @details   Actual initialization is done by Initialize()
        ///
        SSA_SDM();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor.
        ///
        virtual ~SSA_SDM();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the simulator, and afterwards it is ready to start.
        ///  @details   Uses the interface to get information about the Evolvix model, and uses that information to initialize the simulator.
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void Initialize(const Interface&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Starts the simulation.
        ///  @details   Can be called after Initialize() completes.  Returns when the simulation time exceeds the stop time.
        ///
        virtual void Start(TimeSeries_Counts_Manager&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the pseudorandom number generator.
        ///  @details   When the generator is used by the simulator, the state of the generator changes.
        ///  @param     RandomNumberGenerator to be used by the stochatic simulation algorithm.
        ///
        void Set_RandomNumberGenerator(Evolvix::Model_Analyzer::RandomNumberGenerator&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Time_Current of the simulation.
        ///
        double Get_Time_Current() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Evolvix::Part_ID that determines which Part's count will be returned.
        ///  @return    The Part's current count.
        ///
        virtual double Get_Part_Count(const Evolvix::Part_ID) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Evolvix::Part_ID that determines which Part's previous count will be returned.
        ///  @return    The Part count at the previous time step.
        ///
        virtual double Get_Part_Count_PreviousTimeStep(const Evolvix::Part_ID) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Evolvix::Part_ID that determines which Part's previous count will be returned.
        ///  @param     double that is not used
        ///  @return    The Part count at the previous time step.
        ///
        virtual double Get_Interpolated_Count(const Evolvix::Part_ID, const double) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Returns the previous time before the most recent time step.
        ///  @param     Evolvix::Part_ID of the part whose count we are interested in
        ///  @param     double which is the count of the part
        ///  @return    double which is the time before the most recent time step.
        ///
        virtual double Get_Interpolated_Time(const Evolvix::Part_ID, const double) const;
        
    private:
        Evolvix::Model_Analyzer::RandomNumberGenerator RNG; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double Total_Propensity; ///< The total propensity at the current time within the simulation.
        
        double Time_Current; ///< Current time within the simulation.  Not wall clock time.
        
        double Time_End; ///< Time to end the simulation.  Not wall clock time.
        
        std::vector<Action> Actions_Container; ///< Stores all of the Actions in the model.
        
        std::vector<Action*> Sorted_Actions_Container; ///< The Actions are loosely sorted by how often they occur.
        
        std::vector<Part> Parts_Container; ///< Stores all of the Parts in the model.
        
        boost::unordered_map<Evolvix::Action_ID, std::vector<Action*> > Propensity_Dependencies_Container; ///< use an Action ID to look up which propensities are dependent on the Action
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Recalculates the Total_Propensity.
        ///
        void Recalculate_Total_Propensity();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The time to the next Action is exponentially distributed, and the parameter is equal to the Total_Propensity.
        ///  @return    Time to the next Action.
        ///
        void Step_Forward_In_Time();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The next Action is chosen based on the Actions' propensities.
        ///  @return    Evolvix::Action_ID of the next reaction.
        ///
        Evolvix::Action_ID Get_Next_Action();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Move the Action toward the front of the Sorted_Actions_Container.
        ///  @param     The iterator indicates which Action should be moved forward.
        ///
        void Move_Action_Forward(std::vector<Action*>::iterator);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates Action propensities and the Total_Propensity.
        ///  @details   Only updates the propensities that change after an Action occurs.
        ///  @param     Evolvix::Action_ID tells the function which Action occurred, so it can determined which propensities need to be updated.
        ///
        void Update_Propensities(Evolvix::Action_ID);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Parts_Container.
        ///
        void Initialize_Parts(const Interface&);
    };
}}

#endif