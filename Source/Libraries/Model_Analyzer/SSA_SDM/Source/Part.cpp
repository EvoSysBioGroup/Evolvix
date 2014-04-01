/// 
///  @file  Part.cpp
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

#include <Evolvix_Headers/Model_Analyzer/SSA_SDM/Part.hpp>

namespace EMA = ::Evolvix::Model_Analyzer;
namespace E   = ::Evolvix;

EMA::Part::Part() {
    throw E::Worker_Exception("Attempted to create a Part with the default constructor.");
}

EMA::Part::Part(const E::Part_ID ID_vpar,
                const double Lazy_Update_Tol_vpar) {
    Amount = 0;
    Previous_Amount = 0;
    ID = ID_vpar;
    Lazy_Update_Tol = Lazy_Update_Tol_vpar;
    Amount_At_Last_Propensity_Update = 0;
    Num_Skipped_Updates = 0;
    Num_Lazy_Updates = 0;
    Num_Immediate_Updates = 0;
    Num_Immediate_ExtraLoop_Updates = 0;
}

EMA::Part::~Part() {}

void EMA::Part::Change_Amount(const double Difference_vpar) {
    Amount += Difference_vpar;
}

void EMA::Part::Update_Previous_Amount() {
    Previous_Amount = Amount;
}

void EMA::Part::Set_Amount(double Amount_vpar) {
    Amount = Amount_vpar;
    Amount_At_Last_Propensity_Update = Amount;
}

double EMA::Part::Get_Amount() const {
    return Amount;
}

double* EMA::Part::Get_Amount_ptr() {
    return &Amount;
}

double EMA::Part::Get_Previous_Amount() const {
    return Previous_Amount;
}

E::Part_ID EMA::Part::Get_ID() const {
    return ID;
}

bool EMA::Part::Lazy_Update_Is_Enabled() const {
    if(Lazy_Update_Tol > 0) return true;
    return false;
}

bool EMA::Part::Must_Update_Propensities_Immediately() {
    if( Lazy_Update_Is_Enabled()   == false ) {
        // No Lazy updating => must update propensities immedately
        ++Num_Immediate_Updates;
        return true;
    
        // Hot Bugfix:
        // This did "return false;" before ... which led to really strange Lazy Updating speedups...
        // as it triggered massive propensity updates in parts that should be lazy....
        // ... well maybe that was the cause. IÄm not sure this change has fixed it...
    }
    if(fabs(1.0 - Amount_At_Last_Propensity_Update / Amount) > Lazy_Update_Tol) {
        Amount_At_Last_Propensity_Update = Amount;
        ++Num_Lazy_Updates;
        return true;
    }
    ++Num_Skipped_Updates;
    return false;
}