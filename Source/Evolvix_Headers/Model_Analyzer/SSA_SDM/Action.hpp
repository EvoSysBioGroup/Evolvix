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

#ifndef SSA_SDM_Tests_Action_hpp
#define SSA_SDM_Tests_Action_hpp

#include "Evolvix_Headers/Types.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp"

#include "muparser.h"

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
        ///  @brief     Destructor
        ///
        ~Action();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Current propensity of the Action.
        ///
        double Get_Propensity() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Evolvix::Action_ID        ///
        Evolvix::Action_ID Get_ID() const;
        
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
        
    private:
        Evolvix::Action_ID ID; ///< Unique identifier of the Action
        
        std::vector<std::pair<Part*, double> > Parts_Affected_Container; ///< Indicates which Parts are produced/consumed by the Action
        
        double Propensity;
        
        mu::Parser Propensity_Function;
    };
}}

#endif
