/// 
///  @file  Tau_Leap_Action_Tests.cpp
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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>
#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>
#include <Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap_Action.hpp>
#include <Evolvix_Headers/Model_Analyzer/Tau_Leap/Tau_Leap_Part.hpp>
#include <Evolvix_Headers/Tool/Mock_Random_Number_Generator.hpp>
#include <Evolvix_Headers/Types.hpp>

namespace EMA = ::Evolvix::Model_Analyzer;
namespace E   = ::Evolvix;

using ::testing::Return;
using ::testing::InvokeWithoutArgs;

typedef E::Random_Number_Generator::result_type result_type;

class Tau_Leap_Action_Tests : public ::testing::Test {
protected:
    static result_type Next_RN;
    
    static result_type Increment_Return() {
        return Next_RN++;
    }
    
    Tau_Leap_Action_Tests()
        : RNG_ptr(boost::make_shared<E::Mock_Random_Number_Generator>()),
          Action(0, RNG_ptr),
          Part0_Initial_Amount(10),
          Part1_Initial_Amount(5),
          Part0_Stoich(-1),
          Part1_Stoich(2)
	{
		std::vector<std::string> temp;
		temp.push_back("Part0");
		temp.push_back("Part1");
		Memo_IDs = temp;
	}
    
    virtual void SetUp() {
        EMA::Tau_Leap_Part Part0(0);
        EMA::Tau_Leap_Part Part1(1);
        
        Next_RN = 1;
        EXPECT_CALL(*RNG_ptr, Get_RN())
        .WillRepeatedly(InvokeWithoutArgs(Increment_Return));
        
        EXPECT_CALL(*RNG_ptr, min() BOOST_PREVENT_MACRO_SUBSTITUTION)
        .WillRepeatedly(Return(std::numeric_limits
                               <result_type>
                               ::min()));
        
        EXPECT_CALL(*RNG_ptr, max() BOOST_PREVENT_MACRO_SUBSTITUTION)
        .WillRepeatedly(Return(std::numeric_limits
                               <result_type>
                               ::max()));
        
        Part0.Change_Amount(Part0_Initial_Amount);
        Part1.Change_Amount(Part1_Initial_Amount);
        
        Part0.Update_Previous_Amount();
        Part1.Update_Previous_Amount();
        
        Parts.push_back(std::make_pair(Part0,
                                       EMA::Tau_Leap_Part(Part0)));
        Parts.push_back(std::make_pair(Part1,
                                       EMA::Tau_Leap_Part(Part1)));
        
        Action.Add_Affected_Part(&Parts[0].first,
                                 &Parts[0].second,
                                 Part0_Stoich);
        
        Action.Add_Affected_Part(&Parts[1].first,
                                 &Parts[1].second,
                                 Part1_Stoich);
        
    }
    
    boost::shared_ptr<E::Mock_Random_Number_Generator> RNG_ptr;
    
    EMA::Tau_Leap_Action Action;
    
    double Part0_Initial_Amount;
    double Part1_Initial_Amount;
    
    double Part0_Stoich;
    double Part1_Stoich;
    
    std::vector<std::string> Memo_IDs;
    std::vector<std::pair<EMA::Tau_Leap_Part, EMA::Tau_Leap_Part>> Parts;
};

result_type Tau_Leap_Action_Tests::Next_RN = 1;

TEST(Tau_Leap_Action_Setup_Tests, Nondefault_Constructor) {
    boost::shared_ptr<E::Random_Number_Generator> RNG_ptr =
    boost::make_shared<E::Random_Number_Generator>();
    
    EMA::Tau_Leap_Action MyAction1(0, RNG_ptr);
    EXPECT_EQ(0, MyAction1.Get_ID());
    
    EMA::Tau_Leap_Action MyAction2(5, RNG_ptr);
    EXPECT_EQ(5, MyAction2.Get_ID());
}

TEST(Tau_Leap_Action_Setup_Tests, Add_Affected_Parts) {
    boost::shared_ptr<E::Random_Number_Generator> RNG_ptr =
    boost::make_shared<E::Random_Number_Generator>();
    
    EMA::Tau_Leap_Action Action(0, RNG_ptr);
    
    EMA::Tau_Leap_Part Part0_1(0);
    EMA::Tau_Leap_Part Part0_2(0);
    
    EMA::Tau_Leap_Part Part1_1(1);
    EMA::Tau_Leap_Part Part1_2(1);
    
    EXPECT_EQ(0, Action.Get_Affected_Parts().size());
    
    //add first set of parts
    Action.Add_Affected_Part(&Part0_1,
                              &Part0_2,
                              -1);
    //add second set of parts
    Action.Add_Affected_Part(&Part1_1,
                              &Part1_2,
                              1);
    
    std::vector<::Evolvix::Part_ID> IDs_Of_Affected_Parts =
    Action.Get_Affected_Parts();
    
    //check that both set sof parts were added correctly
    EXPECT_EQ(2, IDs_Of_Affected_Parts.size());
    EXPECT_EQ(0, IDs_Of_Affected_Parts.front());
    EXPECT_EQ(1, IDs_Of_Affected_Parts.back());
}

TEST(Tau_Leap_Action_Setup_DeathTest, Add_Affected_Parts_DiffIDs) {
    boost::shared_ptr<E::Random_Number_Generator> RNG_ptr =
    boost::make_shared<E::Random_Number_Generator>();
    
    EMA::Tau_Leap_Action Action(0, RNG_ptr);
    
    EMA::Tau_Leap_Part Part0(0);
    EMA::Tau_Leap_Part Part1(1);
    
    //add first set of parts
    EXPECT_DEATH(Action.Add_Affected_Part(&Part0, &Part1, 1),
                 "Part_1_ptr_vpar->Get_ID()");
}

TEST(Tau_Leap_Action_DeathTest, Add_Affected_Parts_SamePtr) {
    boost::shared_ptr<E::Random_Number_Generator> RNG_ptr =
    boost::make_shared<E::Random_Number_Generator>();
    
    EMA::Tau_Leap_Action Action(0, RNG_ptr);
    EMA::Tau_Leap_Part Part(0);
    
    //add first set of parts
    EXPECT_DEATH(Action.Add_Affected_Part(&Part, &Part, 1),
                 "Part_1_ptr_vpar");
}

TEST_F(Tau_Leap_Action_Tests, Default_Next_Event_Time) {
    EXPECT_EQ(std::numeric_limits<double>::infinity(),
              Action.Get_Next_Event_Time());
}

TEST_F(Tau_Leap_Action_Tests, Finite_Next_Event_Time) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    
    EXPECT_GT(Action.Get_Next_Event_Time(), 0);
    EXPECT_TRUE(boost::math::isfinite(Action.Get_Next_Event_Time()));
}

TEST_F(Tau_Leap_Action_Tests, Same_Initial_Propensities) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    EXPECT_GT(Action.Get_Next_Event_Time(), 0);
    EXPECT_TRUE(boost::math::isfinite(Action.Get_Next_Event_Time()));
}

TEST_F(Tau_Leap_Action_Tests, Execution_Same_Propensities) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Next_Event_Time = Action.Get_Next_Event_Time();
    
    //check that the initial amount of Part0 is correct
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].second.Get_Amount());
    
    //check that the initial amount of Part1 is correct
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].second.Get_Amount());
    
    Action.Execute();
    
    //check that the action consumed/produced the correct Parts
    EXPECT_EQ(Part0_Initial_Amount + Part0_Stoich,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount + Part0_Stoich,
              Parts[0].second.Get_Amount());

    EXPECT_EQ(Part1_Initial_Amount + Part1_Stoich,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount + Part1_Stoich,
              Parts[1].second.Get_Amount());
}

TEST_F(Tau_Leap_Action_Tests, Execution_Diff_Propensities_1) {
    Action.Set_Propensity_Functions("200*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Next_Event_Time = Action.Get_Next_Event_Time();
    
    //check that the initial amount of Part0 is correct
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].second.Get_Amount());
    
    //check that the initial amount of Part1 is correct
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].second.Get_Amount());
    
    Action.Execute();
    
    //check that the action consumed/produced the correct Parts
    EXPECT_EQ(Part0_Initial_Amount + Part0_Stoich,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].second.Get_Amount());
    
    EXPECT_EQ(Part1_Initial_Amount + Part1_Stoich,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].second.Get_Amount());
}

TEST_F(Tau_Leap_Action_Tests, Execution_Diff_Propensities_2) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "200*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Next_Event_Time = Action.Get_Next_Event_Time();
    
    //check that the initial amount of Part0 is correct
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].second.Get_Amount());
    
    //check that the initial amount of Part1 is correct
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].second.Get_Amount());
    
    Action.Execute();
    
    //check that the action consumed/produced the correct Parts
    EXPECT_EQ(Part0_Initial_Amount,
              Parts[0].first.Get_Amount());
    EXPECT_EQ(Part0_Initial_Amount + Part0_Stoich,
              Parts[0].second.Get_Amount());
    
    EXPECT_EQ(Part1_Initial_Amount,
              Parts[1].first.Get_Amount());
    EXPECT_EQ(Part1_Initial_Amount + Part1_Stoich,
              Parts[1].second.Get_Amount());
}

TEST_F(Tau_Leap_Action_Tests, Update_Event_Times_LargerMin) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    
    Parts[0].first.Change_Amount(Part0_Stoich);
    Parts[0].first.Change_Amount(Part0_Stoich);
    Action.Update_Event_Times(0);
    EXPECT_GT(Action.Get_Next_Event_Time(), Old_Event_Time);
}

TEST_F(Tau_Leap_Action_Tests, Update_Event_Times_SmallerMin) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    
    Parts[0].first.Change_Amount(1);
    Parts[0].second.Change_Amount(1);
    Action.Update_Event_Times(0);
    EXPECT_LT(Action.Get_Next_Event_Time(), Old_Event_Time);
}

TEST_F(Tau_Leap_Action_Tests, Update_Event_Times_SameMin) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    
    Parts[0].first.Change_Amount(1);
    Action.Update_Event_Times(0);
    EXPECT_EQ(Action.Get_Next_Event_Time(), Old_Event_Time);
    
    Parts[0].first.Change_Amount(-1);
    Parts[0].second.Change_Amount(1);
    Action.Update_Event_Times(0);
    EXPECT_EQ(Action.Get_Next_Event_Time(), Old_Event_Time);
    
    Parts[1].first.Change_Amount(10);
    Parts[1].second.Change_Amount(10);
    Action.Update_Event_Times(0);
    EXPECT_EQ(Action.Get_Next_Event_Time(), Old_Event_Time);
}

TEST_F(Tau_Leap_Action_Tests, Update_Event_Times_NewGlobalTime_1) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    Action.Update_Event_Times(Old_Event_Time * 0.5);
    EXPECT_FLOAT_EQ(Old_Event_Time,
                    Action.Get_Next_Event_Time());
}

TEST_F(Tau_Leap_Action_Tests, Update_Event_Times_New_Global_Time_2) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    
    Parts[0].first.Change_Amount(1);
    Parts[0].second.Change_Amount(1);
    Action.Update_Event_Times(Old_Event_Time / 2);
    EXPECT_LT(Action.Get_Next_Event_Time(), Old_Event_Time);
}

TEST_F(Tau_Leap_Action_Tests, Execute_Then_Check_New_Event_Time) {
    Action.Set_Propensity_Functions("0.2*Part0",
                                    "0.2*Part0",
                                    Parts,
                                    Memo_IDs);
    Action.Update_Event_Times(0);
    double Old_Event_Time = Action.Get_Next_Event_Time();
    Action.Execute();
    EXPECT_GT(Action.Get_Next_Event_Time(), Old_Event_Time);
}
