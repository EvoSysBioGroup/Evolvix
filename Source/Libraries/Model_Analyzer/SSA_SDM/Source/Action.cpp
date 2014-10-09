/// 
///  @file  Action.cpp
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

#include <Evolvix_Headers/Model_Analyzer/SSA_SDM/action.hpp>

namespace EMA = ::Evolvix::Analyzers;
namespace E   = ::Evolvix;

void EMA::Action::execute() {
    for(auto& affected_part : affected_parts){
        auto part = affected_part.first;
        auto change = affected_part.second;
        part->value += change;
    }
}

void EMA::Action::updatePropensity(double& old_propensity, double& new_propensity) {

    try {
        old_propensity = propensity;
        propensity = propensity_function.Eval();
        new_propensity = propensity;
    } catch(mu::Parser::exception_type &exception) {
        std::stringstream msg;
        msg
        << "Could not evaluate the propensity function." << std::endl
        << exception.GetMsg() << std::endl
        << "Function: " << propensity_function.GetExpr();
        
        throw E::Worker_Exception(msg.str());
    }

    if(propensity < 0 || !boost::math::isfinite(propensity)) {
        std::stringstream msg;
        msg
        << "The Propensity function returned an invalid value." << std::endl
        << "Function: " << propensity_function.GetExpr() << std::endl
        << "Returned: " << propensity;
        
        throw E::Worker_Exception(msg.str());
    }
}

std::vector<Symbol_ptr> EMA::Action::getAffectedParts() const {
    std::vector<Symbol_ptr> parts;
    for(auto& pair : affected_parts) parts.push_back(pair.first);
    return parts;
}

void EMA::Action::setPropensityFunction(const std::string expression,
                                        SymbolContainer& parts) {
    
    propensity_function.SetExpr(expression);
    linkVariablesToAmounts(parts);
    propensity = propensity_function.Eval();
}

void EMA::Action::linkVariablesToAmounts(SymbolContainer& parts) {
    try {
        auto variables = propensity_function.GetUsedVar();
        
        for(auto& variable : variables){
            auto name = variable.first;
            propensity_function.DefineVar(name, &parts[name]->value);
        }
        
    } catch(const mu::Parser::exception_type& Ex_rpar) {
        std::stringstream msg;
        msg
        << "Could not parse the variables." << std::endl
        << Ex_rpar.GetMsg() << std::endl
        << "Function: " << propensity_function.GetExpr();
        
        throw Worker_Exception(msg.str());
    }
}



