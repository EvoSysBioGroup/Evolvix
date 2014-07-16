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

#ifndef SSA_SDM_Action_hpp
#define SSA_SDM_Action_hpp

#include <Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp>
#include <Evolvix_Headers/Tool/Propensity_Function_Utils.hpp>
#include <Evolvix_Headers/Tool/nCr.hpp>
#include <Evolvix_Headers/Workers/Worker_Exception.hpp>

#include <muParser/muParser.h>

#include <boost/math/special_functions/fpclassify.hpp>

#include <vector>
#include <utility>

namespace Evolvix {
namespace Model_Analyzer {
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
        ///  @return    Current propensity of the Action.
        ///
        double Get_Propensity() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Action_ID        ///
        Action_ID Get_ID() const;
        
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
        ///  @brief     Updates all of the Previous_Amounts for the Parts in Affected_Parts.
        ///
        void Update_Previous_Time_Step_Part_Amounts();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     std::pair<Part*, double> is added to Affected_Parts.
        ///
        void Add_Affected_Part(const std::pair<Part*, double>&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Part_ID for each of the parts affected by the action.
        ///
        std::vector<std::pair<Part*, double>>& Get_Affected_Parts();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     mu::Parser object that serves as the propensity function
        ///
        void Set_Propensity_Function(const std::string& Expression_rpar,
                                     std::vector<Part>& Parts_rpar,
                                     const std::vector<std::string>& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Matches the variables in a muParser expression to the corresponding Parts' amounts.
        ///  @param     std::vector<Part> which is all the Parts in the model.
        ///  @param     std::vector<std::string> contains all of the Memo_IDs
        ///             sorted by their corresponding Part_IDs.
        ///
        void Link_Variables_To_Amounts(std::vector<Part>& Parts_rpar,
                                       const std::vector<
                                            std::string
                                       >& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    mu::Parser which is the propensity function
        ///
        mu::Parser Get_Propensity_Function();
        
        void Set_Rate(double Rate_vpar);
        
    private:
        Action_ID ID; ///< Unique identifier of the action
        
        ///  @brief     Indicates which Parts are produced/consumed by the Action and the stoichiometry
        /// TODO (LL>Kurt) Is this a vector of all parts or only of the non-lazy parts?
        ///      THere should be a clear distinction between the lazy and non-lazy parts...
        ///      for performance reasons; else the few actions that constantly get updated will result in
        ///      maybe not updates but in massive vector/map/etc stl operations that are hugely expensive....
        ///      Please check...
        std::vector<std::pair<Part*, double>> Affected_Parts;
        
        double Propensity; ///< The current propensity of the action.
        
        mu::Parser Propensity_Function; ///< Evaluating the function gives the current propensity of the action.
        
        double Rate;
        
        
        
        /////// NEW    CODE below  /////// Under development.
        
        
        /// Replacement data structure for the rather ill-defined "Action Dependencies" in SSA_SDM_Lib
        /// ( not clear if these actions need Immediate Updates or can be lazy  ...)
        /// It is best to separate the two....
        
        /// Also the Dependent actions are best stored inside of the actions.
        /// Likewise the dependent parts (and vectors are faster than maps...).
        
        //  All actions in this vector *always* require immediate updates.
        std::vector<size_t> 	Actions_Dependent_Requiring_Immediate_Update	 ;
        
        //  All Parts in this vector are lazy update parts and the actions they link to
        //  are all updated lazily from the view point of this action.
        std::vector<size_t> 	Parts_Linking_To_Lazily_Updated_Dependent_Actions	 ;
        
        
        
        
        
    };
}}

#endif
