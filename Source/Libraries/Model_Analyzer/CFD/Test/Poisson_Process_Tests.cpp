/// 
///  @file  Poisson_Process_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 9/24/13  Authors and contributors as listed in the corresponding 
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

#include <Evolvix_Headers/Model_Analyzer/CFD/Poisson_Process.hpp>
#include <Evolvix_Headers/Tool/Mock_Random_Number_Generator.hpp>
#include <Evolvix_Headers/Tool/Random_Number_Generator.hpp>
#include <Evolvix_Headers/Types.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <boost/make_shared.hpp>
#include <boost/shared_ptr.hpp>

namespace E = ::Evolvix;
namespace EMA = ::Evolvix::Model_Analyzer;

using ::testing::InvokeWithoutArgs;
using ::testing::Return;

typedef E::Random_Number_Generator::result_type result_type;

class Poisson_Process_Tests : public ::testing::Test {
protected:
    typedef E::Mock_Random_Number_Generator Mock_RNG_t;
    
    Poisson_Process_Tests() : RNG_ptr(boost::make_shared<Mock_RNG_t>()),
                              Po_Proc(RNG_ptr) {}
    
    static result_type Next_RN;
    
    static result_type Increment_Return() {
        return Next_RN++;
    }
    
    virtual void SetUp() {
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
    }
    
    boost::shared_ptr<Mock_RNG_t> RNG_ptr;
        
    EMA::Poisson_Process Po_Proc;
};

result_type Poisson_Process_Tests::Next_RN = 1;

TEST_F(Poisson_Process_Tests, Default_Constructor_Throws) {
    EXPECT_THROW(EMA::Poisson_Process(), E::Worker_Exception);
}

TEST_F(Poisson_Process_Tests, Poisson_Processes_Share_Single_RNG) {
    EMA::Poisson_Process Po_Proc1(RNG_ptr);
    EMA::Poisson_Process Po_Proc2(RNG_ptr);
    
    double Current_Time = 0;
    
    Po_Proc1.Update_Next_Event_Time(1, Current_Time);
    Po_Proc2.Update_Next_Event_Time(1, Current_Time);
    
    //check that they are using different numbers from the RNG
    //if they are using copies of the RNG, then the numbers are the same
    EXPECT_NE(Po_Proc1.Get_Next_Event_Time(), Po_Proc2.Get_Next_Event_Time());
}

TEST_F(Poisson_Process_Tests, Update_Event_Time_INVALID_Propensity) {
    typedef std::numeric_limits<double> num_limits;
    
    EXPECT_DEATH(Po_Proc.Update_Next_Event_Time(-1, 0),
                 "New_Propensity_vpar >= 0");
    
    EXPECT_DEATH(Po_Proc.Update_Next_Event_Time(num_limits::quiet_NaN(), 0),
                 "boost::math::isfinite");
    
    EXPECT_DEATH(Po_Proc.Update_Next_Event_Time(num_limits::signaling_NaN(), 0),
                 "boost::math::isfinite");
    
    EXPECT_DEATH(Po_Proc.Update_Next_Event_Time(num_limits::infinity(), 0),
                 "boost::math::isfinite");
}

TEST_F(Poisson_Process_Tests, Update_Event_Time_VALID_Propensity) {
    double Old_Prop = 1;
    double New_Prop = 2;
    
    Po_Proc.Update_Next_Event_Time(1, 0);
    double Next_Event_Time = Po_Proc.Get_Next_Event_Time();
    
    ASSERT_GT(Next_Event_Time, 0);
    
    Po_Proc.Update_Next_Event_Time(2, Next_Event_Time / 2);
    
    EXPECT_DOUBLE_EQ(Old_Prop / New_Prop *
                        (Next_Event_Time - Next_Event_Time / 2)
                        + Next_Event_Time / 2,
                    Po_Proc.Get_Next_Event_Time());
}

TEST_F(Poisson_Process_Tests, Update_Event_Time_ZERO_Propensity) {
    Po_Proc.Update_Next_Event_Time(1, 0);
    ASSERT_GT(Po_Proc.Get_Next_Event_Time(), 0);
    
    Po_Proc.Update_Next_Event_Time(0, 0);
    EXPECT_EQ(Po_Proc.Get_Next_Event_Time(),
              std::numeric_limits<double>::infinity());
}

TEST_F(Poisson_Process_Tests, Go_To_Next_Event_Update_Propensity) {
    Po_Proc.Update_Next_Event_Time(1, 0);
    double First_Event_Time = Po_Proc.Get_Next_Event_Time();
    Po_Proc.Go_To_Next_Event();
    EXPECT_GT(Po_Proc.Get_Next_Event_Time(), First_Event_Time);
    
    double Second_Event_Time_Before_Update = Po_Proc.Get_Next_Event_Time();
    Po_Proc.Update_Next_Event_Time(.5, First_Event_Time);
    EXPECT_GT(Po_Proc.Get_Next_Event_Time(), Second_Event_Time_Before_Update);
    
    Po_Proc.Update_Next_Event_Time(1.5, First_Event_Time);
    EXPECT_LT(Po_Proc.Get_Next_Event_Time(), Second_Event_Time_Before_Update);
}




