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

#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Action.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp"
#include "Evolvix_Headers/Tool/Random_Number_Generator.hpp"
#include "Evolvix_Headers/Workers/Worker_Exception.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"
#include "boost/unordered_map.hpp"
#include "boost/bind.hpp"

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
    ///  @brief   Produces a stochastic time series of a system of Parts and Actions.
    ///  @details Implements the Sorting Direct Method (J. M. McCollum, et. al.,
    ///           Comput Biol Chem, vol. 30, no. 1, pp. 39–49, Feb. 2006)
    ////////////////////////////////////////////////////////////////////////////////
    class SSA_SDM : public Model_Analyzer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///  @details   Actual initialization is done by Initialize()
        ///
        SSA_SDM();

        SSA_SDM(  const bool  TimeSeries_On );

        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor.
        ///
        virtual ~SSA_SDM();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the simulator, and afterwards it is ready to start.
        ///  @details   Uses the interface to get information about the Evolvix model, and uses that information to initialize the simulator.
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void Initialize(const Internal_Rep::Interface_Output& Int_Rep_rpar);
        
        
        
        
        
        
        
        
        
        // part of hack to get  parameters from Worker side ommandline options going...
        // we need a proper way of doing this.
        //bool   Initialize_Default_TimeSeries_On  (  bool TimeSeries_On  ) ;
        //bool   Initialize_Default_VolumeCorrection_On (  bool VolumeCorrection_On  ) ;

        

        
        
        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Resets the simulator
        ///  @param     Interface to the Evolvix internal representation.
        ///
        virtual void Reset(const Internal_Rep::Interface_Output& Int_Rep_rpar);
        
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
        virtual double Get_Part_Amount(const Part_ID) const;
        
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

        // part of hack to get  parameters from Worker side ommandline options going...
        // we need a proper way of doing this.
        bool   TimeSeries_On ;
        bool   VolumeCorrection_On ;

        
        
        
        ::Evolvix::Random_Number_Generator RNG; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double Total_Propensity; ///< The total propensity at the current time within the simulation.
        
        double Time_Offset; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        std::vector<double> Time_Epochs; ///< Sum of the Time_Epochs and Time_Offset is the current simulation time.
        
        double Time_Stop; ///< Time to end the simulation.  Not wall clock time.
        
        std::vector<Action> Actions; ///< Stores all of the Actions in the model.
        
        std::vector<Action*> Sorted_Actions; ///< The Actions are loosely sorted by how often they occur.
        
        std::vector<Part> Parts; ///< Stores all of the Parts in the model.
        
        //we assume that AbsErrUpperBound is accurate, but it may not
        //matter, because it seems to drastically overestimates the actual error
        //nevertheless, it would be good to double-check that with some analysis
        double AbsErrUpperBound = 0;
        
        
        
        ///////OLD   DEPRECATING CODE below ////////
        
        ///< Use an Action ID to look up which propensities are dependent on the Action.
        boost::unordered_map<Action_ID, std::vector<Action*>> Action_Dependencies;
        
        
        /////// NEW    REPLACEMENT CODE below  /////// Under development.
        
        
        /// Replacement data structure for the rather ill-defined Action Dependencies above
        /// ( not clear if this Immediately Update required actions or lazy updates as well...
        /// So now I will separate the two....
        /// also, there is no reason why we cannot use a vector of Action IDs with the index
        /// in the vector of actions.  (faster than map)
        std::vector<size_t> Actions_Dependent_Requiring_Immediate_Update ;
        
        /// I will not produce another vector for the Actions Requiring lazy update.
        /// these should rather all be stored where the parts are, to avoid duplication.
        
        
        /////// NEW    REPLACEMENT CODE above  /////// Under development.
        
        
        
        
        
        ///< Use a Part ID to look up which propensities are dependent on the Part.
        boost::unordered_map<Part_ID, std::vector<Action*>> Lazy_Update_Part_Dependencies;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Sets the current simulation time.
        ///  @param    double that the current time will be set to.
        ///
        void Set_Current_Time(const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current time in the simulation.
        ///
        double Get_Current_Time() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The time to the next Action is exponentially distributed, and the parameter is equal to the Total_Propensity.
        ///  @return    Time to the next Action.
        ///
        void Step_Forward_In_Time();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief    Advances the current simulation time.
        ///  @param    double that the will be added to the current simulation time.
        ///
        void Advance_Time(const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The next Action is chosen based on the Actions' propensities.
        ///  @return    Action_ID of the next reaction.
        ///
        Action_ID Get_Next_Action();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Move the Action toward the front of the Sorted_Actions.
        ///  @param     The iterator indicates which Action should be moved forward.
        ///
        void Move_Action_Forward(const std::vector<Action*>::iterator);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates Action propensities and the Total_Propensity.
        ///  @details   Only updates the propensities that change after an Action occurs.
        ///  @param     Action_ID tells the function which Action occurred, so it can determined which propensities need to be updated.
        ///
        void Update_Propensities(const Action_ID);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates an Action's propensity.
        ///  @param     Action_ID tells the function which Action's propensity to update.
        void Update_Propensity(const Action_ID);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Parts.
        ///  @details   Sets Parts' Amount and ID member variables.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the dependencies for the Lazy Update Parts.
        ///  @details   Does not set any dependencies for non-Lazy Update parts.
        ///  @param     Evolvix internal representation.
        ///
        void Initialize_Lazy_Update_Part_Dependencies(const std::vector<std::string>& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Part_ID of the Part whose dependent propensities will be returned.
        ///  @param     vector of all Part Memo_IDs.
        ///  @return    std::vector<Action*> whose elements point to the Actions with dependent propensities.
        ///
        std::vector<Action*> Get_Part_Dependent_Propensities(const std::string& Memo_ID_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the Actions.
        ///  @details   Sets the actions' ID, Propensity_Function, and Affected_Parts member variables.
        ///  @param      Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Actions(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes all of the actions' Affected_Parts member variable.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Affected_Parts(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes the propensities and the propensity functions.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Propensities(const Internal_Rep::Interface_Output&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes Action_Dependencies.
        ///
        void Initialize_Action_Dependencies(const std::vector<std::string>& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Action_ID of the Action whose dependent propensities will be returned.
        ///  @param     vector of all Part Memo_IDs.
        ///  @return    std::vector<Action*> whose elements point to the Actions with dependent propensities.
        ///
        std::vector<Action*> Get_Action_Dependent_Propensities(const Action_ID,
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
        ///  @brief     Updates the Total_Propensity by adding the first parameter and subtracting the second parameter.
        ///  @details   Keeps a running total of the accumulated round-off
        ///             error and recalculates the Total_Propensity when the error exceeds the random number generator's resolution.
        ///  @param     double which is added to the Total_Propensity
        ///  @param     double which is subtracted from the Total_Propensity
        ///
        void Update_Total_Propensity(const double add_rpar, const double sub_rpar);
    };
}}

#endif