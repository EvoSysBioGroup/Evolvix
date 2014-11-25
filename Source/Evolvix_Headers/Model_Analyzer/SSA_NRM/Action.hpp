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

#include <boost/math/special_functions/fpclassify.hpp>

#include "Evolvix_Headers/Tool/nCr.hpp"
#include "muParser/muParser.h"
#include "Evolvix_Headers/Internal_Rep/internal_memory.hpp"
#include "Evolvix_Headers/Tool/propensity_function_utils.hpp"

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
        Action(){
            propensity_function.DefineFun("nCr", nCr, false);
            propensity_function.SetExpr("");
            propensity = NAN;
        }

        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current propensity of the Action.
        ///
        double getPropensity() const { return propensity;}
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Executes the Action.
        ///  @details   Changes the amounts of the Parts consumed or produced by this Action.
        ///
        void execute();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates the propensity of the Action.
        ///  @details   The propensity is determined by evaluation the Action's propensity function.
        ///
        void updatePropensity(double&, double&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     std::pair<Part*, double> is added to Affected_Parts.
        ///
        void addAffectedPart(Symbol_ptr part, int net_change) {
            affected_parts.push_back(part);
            net_changes.push_back(net_change);
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Part_ID for each of the parts affected by the action.
        ///
        const std::vector<Symbol_ptr>& getAffectedParts() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Matches the variables in a muParser expression to the corresponding Parts' amounts.
        ///  @param     std::vector<Part> which is all the Parts in the model.
        ///  @param     std::vector<std::string> contains all of the Memo_IDs
        ///             sorted by their corresponding Part_IDs.
        ///
        void linkVariablesToAmounts(SymbolContainer&);
        
        void setPropensityFunction(const std::string, SymbolContainer&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    mu::Parser which is the propensity function
        ///
        mu::Parser getPropensityFunction() {return propensity_function;}
        
        void setPropensityDependencies(std::vector<std::shared_ptr<Action>> propensity_dependencies){
            this->propensity_dependencies = propensity_dependencies;
        }
        
        std::vector<std::shared_ptr<Action>> getPropensityDependencies(){ return propensity_dependencies;}
        
    private:
        std::vector<int> net_changes; // WARNING: the index is synced with affected_parts;
        std::vector<Symbol_ptr> affected_parts;
        
        double propensity;
        mu::Parser propensity_function;
        std::vector<std::shared_ptr<Action>> propensity_dependencies;
    };
    
    typedef std::shared_ptr<Action> Action_ptr;
    }
}}

#endif
