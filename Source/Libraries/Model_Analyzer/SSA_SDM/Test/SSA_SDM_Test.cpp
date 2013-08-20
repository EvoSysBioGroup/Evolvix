/// 
///  @file  SSA_SDM_Test.cpp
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
///  @brief     Tests the SDM simulator.
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>

#include <Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM.hpp>
#include <Evolvix_Headers/Internal_Rep/Mock_Interface_Output.hpp>
#include <Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp>

namespace EMA = Evolvix::Model_Analyzer;
namespace EIR = Evolvix::Internal_Rep;

using testing::Return;

TEST(SSA_SDM, ExpPopGrowth) {
    //various constants for the simulation
    const double Initial_Pop_Size = 10;
    const double Time_Start = 0;
    const double Time_Stop = 100;
    
    std::vector<Evolvix::Part_ID> Parts_Affected;
    Parts_Affected.push_back(0);
    
    std::vector<std::string> Memo_IDs;
    Memo_IDs.push_back("Part0");
    
    std::string Propensity_Func = ".001*Part0";
    
    EIR::Mock_Interface_Output Interface_Out;
    
    //get time info
    EXPECT_CALL(Interface_Out, Get_EIR__Time__Simulation_Start())
        .Times(1)
        .WillOnce(Return(Time_Start));
    EXPECT_CALL(Interface_Out, Get_EIR__Time__Simulation_Stop())
        .Times(1)
        .WillOnce(Return(Time_Stop));
    
    //get part info
    EXPECT_CALL(Interface_Out, Get_EIR__Part__ID_Maximal())
        .Times(1) //called twice in the for loop in SSA_SDM
        .WillRepeatedly(Return(1)); //only 1 part
//    EXPECT_CALL(Interface_Out, Get_EIR__Part__Amount_Initial(0)) //param is part id
//        .Times(1)
//        .WillOnce(Return(Initial_Pop_Size));
//    
//    //get action info
//    EXPECT_CALL(Interface_Out, Get_EIR__Action__ID_Maximal())
//        .Times(2) //called twice in the for loop in SSA_SDM
//        .WillRepeatedly(Return(1)); //only one action
//    EXPECT_CALL(Interface_Out, Get_EIR__Action__AffectedBy_Part__ID(0)) // param is Action_ID
//        .Times(1)
//        .WillOnce(Return(Parts_Affected));
//    EXPECT_CALL(Interface_Out, Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, 0))
//        .Times(1)
//        .WillOnce(Return(1)); //the population grows by one individual at a time
//    EXPECT_CALL(Interface_Out, Get_EIR__Part_Memo_IDs())
//        .Times(2) //once for action info, and once for propensity dependencies
//        .WillRepeatedly(Return(Memo_IDs));
//    EXPECT_CALL(Interface_Out, Get_EIR__Action__PropensityFunction_MuParserString(0)) // param is Action_ID
//        .Times(1)
//        .WillOnce(Return(Propensity_Func));
    
    EMA::SSA_SDM Sim = EMA::SSA_SDM();
    
    try {
        Sim.Initialize(Interface_Out);
    } catch(const Evolvix::Worker_Exception& Ex_rpar) {
        ELOG(ERROR, Ex_rpar.what());
        FAIL();
    }
    
    Evolvix::Query::TimeSeries_Amounts_Manager TSM;
    Sim.Start(TSM);
}
