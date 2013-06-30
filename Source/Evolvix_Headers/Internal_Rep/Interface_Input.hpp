/// 
///  @file  Interfacer_Input.hpp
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

#ifndef Interface_Tests_Interface_Input_hpp
#define Interface_Tests_Interface_Input_hpp

#include "Evolvix_Protobuf_Full.pb.h"
#include "Evolvix_Headers/Types.hpp"

namespace Evolvix {
namespace Internal_Rep {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Interface between the Parser and Internal_Rep.
    ///  @details The Parser can use it to add Parts, Actions, rates, etc. to the Internal_Rep.
    ////////////////////////////////////////////////////////////////////////////////
    class Interface_Input {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///
        Interface_Input();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor.
        ///  @param     Quest* which points to a protocol buffer representation of a Quest
        ///
        Interface_Input(Protobuf::Quest* const);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   If the Part does not already exist in the Internal_Rep, then the Part is created.
        ///  @param     std::string which is the Part's UserName.
        ///  @return    Part_ID of the Part corresponding to the User Name parameter.
        ///
        Part_ID Get_Part_ID(const std::string&);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Always creates a new action in the Internal_Rep.
        ///  @param     std::string which is the Action's UserName.
        ///  @return    Action_ID of the Action corresponding to the UserName parameter.
        ///
        Action_ID Get_Action_ID();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Links a part and an action.
        ///  @param     Action_ID
        ///  @param     Part_ID
        ///
        void Add_Affected_Part(const Action_ID, const Part_ID);
        
        void Add_Rate();
        void Add_TimeSeries();
        void Add_Simulation();
        
    private:
        Protobuf::Quest* const Internal_Rep_ptr;
        
        Action_ID Next_Action_ID = 0;
    };

    
    
}}



#endif
