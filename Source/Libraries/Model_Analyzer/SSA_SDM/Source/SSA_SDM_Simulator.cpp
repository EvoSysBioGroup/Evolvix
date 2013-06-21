/// 
///  @file  SSA_SDM_Simulator.cpp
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
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM_Simulator.hpp"

namespace EMA = Evolvix::Model_Analyzer;

EMA::SSA_SDM_Simulator::SSA_SDM_Simulator() {
    RNG = RandomNumberGenerator();
}

EMA::SSA_SDM_Simulator::~SSA_SDM_Simulator() {}

void EMA::SSA_SDM_Simulator::Initialize() {
    Total_Propensity = 3;
    Time_Current = 0;
    Time_End = 10000;
}

void EMA::SSA_SDM_Simulator::Start() {
    while(Step_Forward());
}

bool EMA::SSA_SDM_Simulator::Step_Forward() {
    Exponential_Distribution.param(1./3.);
    
    double Total = 0;
    for(size_t i = 0; i < 1000; i++) {
        Total += Exponential_Distribution(RNG);
    }
    std::cout << Total / 1001;
    
    Time_Current += Exponential_Distribution(RNG);
    
    if(Time_Current < Time_End) {
        return true;
    } else {
        return false;
    }
}

void EMA::SSA_SDM_Simulator::Set_RandomNumberGenerator(RandomNumberGenerator& RNG_rpar) {
    RNG = RNG_rpar;
}

double EMA::SSA_SDM_Simulator::Get_Time_Current() const {
    return Time_Current;
}

double EMA::SSA_SDM_Simulator::Get_Part_Count(const Part_ID) const {
    return 0;
}

double EMA::SSA_SDM_Simulator::Get_Part_Count_PreviousTimeStep(const Part_ID) const {
    return 0;
}