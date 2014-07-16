/// 
///  @file  Translate_Memo_ID.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 8/22/13  Authors and contributors as listed in the corresponding 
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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////

#include <Evolvix_Headers/Tool/Propensity_Function_Utils.hpp>

namespace EMA = Evolvix::Model_Analyzer;

////////////////////////////////////////////////////////////////////////////////
///  @brief     Translates a Memo_ID into a Part_ID.
///  @param     std::string is the Memo_ID to be translated
///  @param     std::vector<std::string> contains all of the Memo_IDs sorted by their corresponding Part_IDs.
///  @return    Part_ID contains the Part_ID corresponding to the Memo_ID.
///
Evolvix::Part_ID EMA::Translate_Memo_ID(
                                        const std::string& Memo_ID_rpar,
                                        const std::vector<std::string>& Memo_IDs_rpar) {
    std::vector<std::string>::const_iterator Memo_ID_it =
        std::find(Memo_IDs_rpar.begin(), Memo_IDs_rpar.end(), Memo_ID_rpar);
    
    if(Memo_ID_it == Memo_IDs_rpar.end()) {
        std::stringstream Msg;
        Msg
        << "Could not find the Memo_ID " << Memo_ID_rpar
        << " in the Evolvix internal representation.";
        
        throw Worker_Exception(Msg.str());
    }
    return Memo_ID_it - Memo_IDs_rpar.begin();
}
