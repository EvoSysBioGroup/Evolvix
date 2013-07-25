/// 
///  @file  nCr_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 7/1/13  Authors and contributors as listed in the corresponding 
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

#include "gtest/gtest.h"
#include "Evolvix_Headers/Model_Analyzer/nCr.hpp"
#include "Evolvix_Headers/Types.hpp"

namespace EMA = Evolvix::Model_Analyzer;

TEST(nCr, NZeroChoose1) {
    EXPECT_EQ(EMA::nCr(0,1),0);

}

TEST(nCr, N1Choose1) {
    EXPECT_EQ(1, EMA::nCr(1,1));
}

TEST(nCr, VariousParameters) {
    EXPECT_EQ(50,         EMA::nCr(50,1));
    EXPECT_EQ(15,         EMA::nCr(6,2));
    EXPECT_EQ(1,          EMA::nCr(3,3));
    EXPECT_EQ(1140,       EMA::nCr(20,3));
    EXPECT_EQ(1249975000, EMA::nCr(50000, 2));
    EXPECT_EQ(2573031125, EMA::nCr(500, 4));
    
    double Expected_Answer = 202432507874625006000.0;
    EXPECT_EQ(Expected_Answer, EMA::nCr(30000, 5));
    
    Expected_Answer = 21694879210030382895825000.0;
    EXPECT_EQ(Expected_Answer, EMA::nCr(50000, 6));
}