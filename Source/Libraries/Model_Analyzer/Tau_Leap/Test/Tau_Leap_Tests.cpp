
///
///  @file  Tau_Leap_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 9/23/13  Authors and contributors as listed in the corresponding 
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

#include "Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap.hpp"
#include "Evolvix_Headers/Internal_Rep/Mock_Interface_Output.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"

namespace EMA = Evolvix::Model_Analyzer;
namespace EIR = Evolvix::Internal_Rep;
namespace E = ::Evolvix;

using testing::Return;
using ::testing::AtLeast;

//since Build_Dir is in an unnamed namespace, it is not accessible outside the
//translation unit
namespace {
    std::string Build_Dir;
}

class Build_Dir_Env : public ::testing::Environment {
public:
    Build_Dir_Env(const std::string& Dir_rpar) {
        Build_Dir = Dir_rpar;
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    //argv[0] contains the path to the executable for this file
    std::string Dir =
    boost::filesystem::path(argv[0]).parent_path().string();
    ::testing::AddGlobalTestEnvironment(new Build_Dir_Env(Dir));
    
    return RUN_ALL_TESTS();
}

class Tau_Leap_Example_Model : public ::testing::Test {
protected:
    //MODEL
    //A + B --> 2C --> D
    
    Tau_Leap_Example_Model()
    : Part_0_Initial_Amount(10),
      Part_1_Initial_Amount(5),
      Part_2_Initial_Amount(0),
      Part_3_Initial_Amount(0),
      Action_0_Func("0.01*Part0*Part1"),
      Action_1_Func("0.01*Part2*(Part2-1) * 0.5") {

		std::vector<std::string> temp;
		temp.push_back("Part0");
		temp.push_back("Part1");
		temp.push_back("Part2");
		temp.push_back("Part3");
		Memo_IDs = temp;
	}
    
    
    virtual void SetUp() {
        EIR::Mock_Interface_Output Int_Rep;
        
        //Sim time
        EXPECT_CALL(Int_Rep, Get_EIR__Time__Simulation_Start())
            .Times(1)
            .WillOnce(Return(0));
        
        //Parts
        EXPECT_CALL(Int_Rep, Get_EIR__Part__ID_Maximal())
            .Times(AtLeast(1))
            .WillRepeatedly(Return(4));
        
        EXPECT_CALL(Int_Rep, Get_EIR__Part__Amount_Initial(0))
            .WillRepeatedly(Return(Part_0_Initial_Amount));
       
        EXPECT_CALL(Int_Rep, Get_EIR__Part__Amount_Initial(1))
            .WillRepeatedly(Return(Part_1_Initial_Amount));
        
        EXPECT_CALL(Int_Rep, Get_EIR__Part__Amount_Initial(2))
        .WillRepeatedly(Return(Part_2_Initial_Amount));
        
        EXPECT_CALL(Int_Rep, Get_EIR__Part__Amount_Initial(3))
        .WillRepeatedly(Return(Part_3_Initial_Amount));
        
        
        
        //Actions
        EXPECT_CALL(Int_Rep, Get_EIR__Action__ID_Maximal())
            .Times(AtLeast(1))
            .WillRepeatedly(Return(2));
        
		std::vector<E::Part_ID> temp;
		temp.push_back(0);
		temp.push_back(1);
		temp.push_back(2);
        EXPECT_CALL(Int_Rep, Get_EIR__Action__AffectedBy_Part__ID(0))
            .Times(AtLeast(1))
            .WillRepeatedly(Return(std::vector<E::Part_ID>(temp)));
        
		temp.clear();
		temp.push_back(2);
		temp.push_back(3);
        EXPECT_CALL(Int_Rep, Get_EIR__Action__AffectedBy_Part__ID(1))
            .Times(AtLeast(1))
            .WillRepeatedly(Return(std::vector<E::Part_ID>(temp)));
        
        //params = (Action_ID, Part_ID)
        EXPECT_CALL(Int_Rep,
                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, 0))
                    .Times(1)
                    .WillOnce(Return(-1));
        
        EXPECT_CALL(Int_Rep,
                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, 1))
                    .Times(1)
                    .WillOnce(Return(-1));
        
        EXPECT_CALL(Int_Rep,
                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, 2))
                    .Times(1)
                    .WillOnce(Return(2));
        
        EXPECT_CALL(Int_Rep,
                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(1, 2))
                    .Times(1)
                    .WillOnce(Return(-2));
        
        EXPECT_CALL(Int_Rep,
                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(1, 3))
                    .Times(1)
                    .WillOnce(Return(1));
        
        Tau_Leap_Sim.Initialize(Int_Rep);
        
        std::vector<std::pair<std::string, std::string>> All_Prop_Funcs;
        All_Prop_Funcs.push_back(std::make_pair<>(Action_0_Func,
                                                  Action_0_Func));
        All_Prop_Funcs.push_back(std::make_pair<>(Action_1_Func,
                                                  Action_1_Func));
        
        Tau_Leap_Sim.Set_All_Propensity_Functions(All_Prop_Funcs, Memo_IDs);
    }
    
    const double Part_0_Initial_Amount;
    const double Part_1_Initial_Amount;
    const double Part_2_Initial_Amount;
    const double Part_3_Initial_Amount;
    
    const std::string Action_0_Func;
    const std::string Action_1_Func;
    
    std::vector<std::string> Memo_IDs;
    
    EMA::Tau_Leap Tau_Leap_Sim;
};

class Quest_Tests : public ::testing::Test {
protected:
    //SetUp puts the Evolvix Quest file path into Quest_Path_Stream
    //the name of the current test dictates which Quest file is chosen
    virtual void SetUp() {
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
        << Build_Dir
        << "/Quest_Files/"
        << ::testing::UnitTest::GetInstance()->current_test_info()->name()
        << ".epb";
        
        EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
        std::ifstream Quest_Stream(Quest_Path_Stream.str().c_str(),
                                   std::ios::in | std::ios::binary);
        if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
            //ELOG(CRITICAL) << "Could not parse the Quest file " << Quest_Path_Stream.str();
            FAIL();
        }
        EIR::Interface_Transformer Quest_Transform(Internal_Rep_ptr);
        IntRep.Set_Internal_Rep(Internal_Rep_ptr);
        Quest_Transform.Expand_Representation();
        IntRep.Set_EIR__Simulation__Simulation_ID(0);
        TSM.Initialize(IntRep);
    }
    
    EIR::Interface_Output IntRep;
    E::Query::TimeSeries_Amounts_Manager TSM;
    EMA::Tau_Leap Tau_Leap_Sim;
};

TEST_F(Tau_Leap_Example_Model, Initialization) {
    EXPECT_EQ(0, Tau_Leap_Sim.Get_Current_Time());
    
    std::pair<double, double> Part_0_Amount =
        std::make_pair<>(Part_0_Initial_Amount,
                         Part_0_Initial_Amount);
    EXPECT_EQ(Part_0_Amount, Tau_Leap_Sim.Get_Part_Amounts(0));
    
    std::pair<double, double> Part_1_Amount =
        std::make_pair<>(Part_1_Initial_Amount,
                         Part_1_Initial_Amount);
    EXPECT_EQ(Part_1_Amount, Tau_Leap_Sim.Get_Part_Amounts(1));
    
    std::pair<double, double> Part_2_Amount =
        std::make_pair<>(Part_2_Initial_Amount,
                         Part_2_Initial_Amount);
    EXPECT_EQ(Part_2_Amount, Tau_Leap_Sim.Get_Part_Amounts(2));
    
    std::pair<double, double> Part_3_Amount =
        std::make_pair<>(Part_3_Initial_Amount,
                         Part_3_Initial_Amount);
    EXPECT_EQ(Part_3_Amount, Tau_Leap_Sim.Get_Part_Amounts(2));
    
    //take one step forward, see what is consumed and when
    //compare the step time to known mockRNG output
    //test Get_Current_Time after stepping forward
}

TEST_F(Tau_Leap_Example_Model, Run_Tau_Leap_Example_Model) {
    double Last_Event_Time = 0;
    
    //only 10 reactions can happen
    for(size_t i = 0; i < 10; ++i) {
        double Next_Event_Time = Tau_Leap_Sim.Get_Time_Of_Next_Event();
        EXPECT_GE(Next_Event_Time, Last_Event_Time);

        Tau_Leap_Sim.Step_Forward_In_Time();
        EXPECT_FLOAT_EQ(Next_Event_Time, Tau_Leap_Sim.Get_Current_Time());
        
        Last_Event_Time = Next_Event_Time;
    }
    
    //no more reactions can occur
    EXPECT_EQ(std::numeric_limits<double>::infinity(),
              Tau_Leap_Sim.Get_Time_Of_Next_Event());
    
    EXPECT_THROW(Tau_Leap_Sim.Step_Forward_In_Time(),
                 E::Worker_Exception);
    
    //check that the Part amounts are correct
    EXPECT_EQ(5, Tau_Leap_Sim.Get_Part_Amounts(0).first);
    EXPECT_EQ(0, Tau_Leap_Sim.Get_Part_Amounts(1).first);
    EXPECT_EQ(0, Tau_Leap_Sim.Get_Part_Amounts(2).first);
    EXPECT_EQ(5, Tau_Leap_Sim.Get_Part_Amounts(3).first);
    
    EXPECT_EQ(5, Tau_Leap_Sim.Get_Part_Amounts(0).second);
    EXPECT_EQ(0, Tau_Leap_Sim.Get_Part_Amounts(1).second);
    EXPECT_EQ(0, Tau_Leap_Sim.Get_Part_Amounts(2).second);
    EXPECT_EQ(5, Tau_Leap_Sim.Get_Part_Amounts(3).second);
}