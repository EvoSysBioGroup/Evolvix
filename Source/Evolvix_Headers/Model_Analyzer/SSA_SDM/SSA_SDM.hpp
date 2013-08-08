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
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Random_Number_Generator.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Action.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Model_Analyzer/nCr.hpp"

#include "boost/random/exponential_distribution.hpp"
#include "boost/random/uniform_real_distribution.hpp"
#include "boost/unordered_map.hpp"
#include "boost/bind.hpp"

#include "muParser/muParser.h"

#include <fstream>

#include <boost/log/attributes.hpp>
#include <boost/log/attributes/scoped_attribute.hpp>
#include <boost/log/attributes/value_extraction.hpp>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/sync_frontend.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/sources/basic_logger.hpp>
#include <boost/log/sources/logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/severity_channel_logger.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/trivial.hpp>
#include <boost/log/utility/formatting_ostream.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/value_ref.hpp>
#include <boost/make_shared.hpp>
#include <boost/optional.hpp>
#include <boost/phoenix/bind.hpp>
#include <boost/shared_ptr.hpp>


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
        void Set_Random_Number_Generator(Random_Number_Generator&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Time_Current of the simulation.
        ///
        double Get_Time_Current() const;
        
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
        Random_Number_Generator RNG; ///< Generates the random variables that are used to produce the stochastic time course.
        
        double Total_Propensity; ///< The total propensity at the current time within the simulation.
        
        double Time_Current; ///< Current time within the simulation.  Not wall clock time.
        
        double Time_Stop; ///< Time to end the simulation.  Not wall clock time.
        
        std::vector<Action> Actions; ///< Stores all of the Actions in the model.
        
        std::vector<Action*> Sorted_Actions; ///< The Actions are loosely sorted by how often they occur.
        
        std::vector<Part> Parts; ///< Stores all of the Parts in the model.
        
        boost::unordered_map<Action_ID, std::vector<Action*> > Propensity_Dependencies; ///< Use an Action ID to look up which propensities are dependent on the Action.
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The time to the next Action is exponentially distributed, and the parameter is equal to the Total_Propensity.
        ///  @return    Time to the next Action.
        ///
        void Step_Forward_In_Time();
        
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
        ///  @brief     Initializes the Parts.
        ///  @details   Sets Parts' Amount and ID member variables.
        ///  @param     Interface which provides access to the Internal_Rep.
        ///
        void Initialize_Parts(const Internal_Rep::Interface_Output&);
        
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
        ///  @brief     Matches the variables in a muParser expression to the corresponding Parts' amounts.
        ///  @param     mu::Parser which is the Propensity_Function of some Action.
        ///  @param     std::vector<std::string> constains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///
        void Link_Variables_To_Amounts(mu::Parser&, const std::vector<std::string>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Translates a Memo_ID into a Part_ID.
        ///  @param     std::string is the Memo_ID to be translated
        ///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///  @return    Part_ID contains the Part_ID corresponding to the Memo_ID.
        ///
        Part_ID Translate_Memo_ID(const std::string&, const std::vector<std::string>&) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Initializes Propensity_Dependencies.
        ///
        void Initialize_Propensity_Dependencies(const std::vector<std::string>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     Action_ID of the Action whose dependent propensities will be returned.
        ///  @return    std::vector<Action*> whose elements point to the Actions with dependent propensities.
        ///
        std::vector<Action*> Get_Dependent_Propensities(const Action_ID, const std::vector<std::string>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Checks to see if there is a Part within both of the parameters.
        ///  @param     std::vector<Part_ID>
        ///  @param     mu::varmap_type which contains Memo_IDs of Parts
        ///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
        ///  @return    bool that returns true if the two parameters share a Part
        bool Check_For_Shared_Part_ID(const std::vector<Part_ID>&,
                                      const mu::varmap_type&,
                                      const std::vector<std::string>&) const;
    };
}}

#endif