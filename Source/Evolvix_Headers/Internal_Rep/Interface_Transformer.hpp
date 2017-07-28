/// 
///  @file  Interface_Transformer.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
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

#ifndef Internal_Rep_Interface_Transformer_hpp
#define Internal_Rep_Interface_Transformer_hpp

#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Workers/Worker_Exception.hpp"


#include <Evolvix_Headers/Logger.hpp>
//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG(Severity) << "Severity Log Call_from_FunctionNameID: Logged_Message_saying"; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
//  with these Severity level-macro's for messages: 
//      DEBUG or INFO or WARNING or ERROR or CRITICAL 
//
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.



#include <sstream>

namespace Evolvix {
namespace Internal_Rep {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Interface between the Parser and Internal_Rep.
    ///  @details The Parser can use it to add Parts, Actions, rates, etc. to the Internal_Rep.
    ////////////////////////////////////////////////////////////////////////////////
    class Interface_Transformer {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///
        Interface_Transformer();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor.
        ///  @param     Quest* which points to a protocol buffer representation of a Quest
        ///
        Interface_Transformer(Protobuf::Quest* const);

        
        void Expand_Representation();
    private:
        Protobuf::Quest* const Internal_Rep_ptr;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Constructs the expressions for muParser in a format for stochastic simulation algorithms.
        ///  @details   Processes the data in the internal representation and stores the constructed expressions in the internal representation.
        ///
        void Construct_muParser_Expressions();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     For a the action specific by the parameter constructs the expression for muParser in a format for stochastic simulation algorithms.
        ///  @param     Action_ID which specifies the action whose muParser expression will be constructed.
        ///
        void Construct_muParser_Expression_rates_For_Action(Action_ID);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Constructs the muParser_Expressions for DAE_IDAS_Dense
        ///
        void Construct_muParser_Expressions_DAE();
        
        void Construct_muParser_Expressions_DAE_For_Part(Part_ID&, Interface_Output&);
        
        void Construct_TimeSeries();
    };
}}




#endif
