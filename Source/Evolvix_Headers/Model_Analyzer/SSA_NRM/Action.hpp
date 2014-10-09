///
///  @file  Action.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding 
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

#ifndef SSA_NRM_Action_hpp
#define SSA_NRM_Action_hpp

#include <Evolvix_Headers/Model_Analyzer/SSA_NRM/part.hpp>
#include <Evolvix_Headers/Tool/propensity_function_utils.hpp>
#include <Evolvix_Headers/Tool/nCr.hpp>
#include <Evolvix_Headers/Workers/worker_exception.hpp>

#include <muParser/muParser.h>

#include <boost/math/special_functions/fpclassify.hpp>

#include <vector>
#include <set>
#include <utility>

namespace Evolvix {
namespace Analyzers {
    namespace NRM {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Stores information about an Action.
    ////////////////////////////////////////////////////////////////////////////////

        class Action {
        public:
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Default constructor
            ///
            Action();
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Nondefault constructor.
            ///  @param     Action_ID is used to set the action's ID.
            ///
            Action(const Action_ID);
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Destructor
            ///
            ~Action();
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @param     std::pair<Part*, double> is added to Affected_Parts.
            ///
            void Add_Affected_Part(NRM::Part*, double);

            ////////////////////////////////////////////////////////////////////////////////
            ///  @return    Part_ID for each of the parts affected by the action.
            ///
            std::vector<Part_ID> Get_Affected_Parts() const;

            ////////////////////////////////////////////////////////////////////////////////
            ///  @return    Current propensity of the Action.
            ///
            double Propensity() const;
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @return    Action_ID        ///
            Action_ID ID() const;
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Executes the Action.
            ///  @details   Changes the amounts of the Parts consumed or produced by this Action.
            ///
            void Execute();
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Updates the propensity of the Action.
            ///  @details   The propensity is determined by evaluation the Action's propensity function.
            ///
            void Update_Propensity();
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Updates all of the Previous_Amounts for the Parts in affected_parts.
            ///
            void Update_Previous_Time_Step_Part_Amounts();
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @param     mu::Parser object that serves as the propensity function
            ///
            void Set_Propensity_Function(const std::string& Expression_rpar,
                                         std::vector<NRM::Part>& Parts_rpar,
                                         const std::vector<std::string>& Memo_IDs_rpar);
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Matches the variables in a muParser expression to the corresponding Parts' amounts.
            ///  @param     std::vector<Part> which is all the Parts in the model.
            ///  @param     std::vector<std::string> contains all of the Memo_IDs
            ///             sorted by their corresponding Part_IDs.
            ///
            void Link_Variables_To_Amounts(std::vector<NRM::Part>& Parts_rpar,
                                           const std::vector<
                                                std::string
                                           >& Memo_IDs_rpar);
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @return    mu::Parser which is the propensity function
            ///
            mu::Parser Get_Propensity_Function();
            
        private:
            Action_ID id; ///< Unique identifier of the action
            
            ///  @brief     Indicates which Parts are produced/consumed by the Action and the stoichiometry
            std::vector<std::pair<NRM::Part*, double>> Affected_Parts;
            std::set<Evolvix::Part_ID> IDs_Of_Affected_Parts;

            double propensity; ///< The current propensity of the action.
            
            mu::Parser Propensity_Function; ///< Evaluating the function gives the current propensity of the action.
        };
    }
}}

#endif
