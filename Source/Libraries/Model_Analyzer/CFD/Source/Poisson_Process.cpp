/// 
///  @file  Poisson_Process.cpp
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

namespace EMA = ::Evolvix::Model_Analyzer;
namespace E   = ::Evolvix;

EMA::Poisson_Process::Poisson_Process() {
    throw Worker_Exception("Attemped to use Poisson_Process default constructor.");
}

EMA::Poisson_Process::Poisson_Process(boost::shared_ptr
                                      <E::Random_Number_Generator>
                                      RNG_ptr_vpar)
: RNG_ptr(RNG_ptr_vpar) {
    Reset();
}

EMA::Poisson_Process::~Poisson_Process() {}

void EMA::Poisson_Process::Reset() {
    Next_Event_Time = std::numeric_limits<double>::infinity();
    Propensity = 0;
}

double EMA::Poisson_Process::Get_Next_Event_Time() const {
    return Next_Event_Time;
}

void EMA::Poisson_Process::Go_To_Next_Event() {
    //the Poisson process's event occured,
    //so we know the Current_Global_Time = Next_Event_Time
    Draw_Next_Event_Time(Next_Event_Time);
}

void EMA::Poisson_Process::Update_Next_Event_Time(double New_Propensity_vpar,
                                                  double Current_Global_Time_vpar) {
    assert(New_Propensity_vpar >= 0 &&
           boost::math::isfinite(New_Propensity_vpar));
    
    //two main cases:
    //1) New_Propensity_var = 0
    //2) Propensity = 0
           
    if(New_Propensity_vpar > 0) {
        if(Propensity > 0) {
            Next_Event_Time =
            (Propensity / New_Propensity_vpar) *
            (Next_Event_Time - Current_Global_Time_vpar)
            + Current_Global_Time_vpar;
            Propensity = New_Propensity_vpar;
        } else { //Propensity is 0 and New_Propensity_vpar > 0
            Propensity = New_Propensity_vpar;
            Draw_Next_Event_Time(Current_Global_Time_vpar);
        }
    } else { //New_Propensity_vpar is 0
        Propensity = 0;
        Next_Event_Time = std::numeric_limits<double>::infinity();
    }
}

void EMA::Poisson_Process::Draw_Next_Event_Time(double Current_Global_Time_vpar) {
    assert(Propensity > 0 &&
           boost::math::isfinite(Propensity));
    
    Exp_Dist.param(Propensity);
    Next_Event_Time = Exp_Dist(*RNG_ptr) + Current_Global_Time_vpar;
}