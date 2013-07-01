/// 
///  @file  Random_Number_Generator_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/20/13  Authors and contributors as listed in the corresponding 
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

#include "boost/test/unit_test.hpp"
#include "boost/random/uniform_real_distribution.hpp"

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/Random_Number_Generator.hpp"

namespace EMA = Evolvix::Model_Analyzer;

struct Generator_Fixture {
    boost::random::uniform_real_distribution<> U01;
    EMA::Random_Number_Generator RNG_1;
    EMA::Random_Number_Generator RNG_2;
};

BOOST_FIXTURE_TEST_SUITE(Random_Number_Generator_Test_Suite, Generator_Fixture)

BOOST_AUTO_TEST_CASE(DefaultConstructor) {
    boost::random::uniform_real_distribution<> U01;
    EMA::Random_Number_Generator RNG_1;
    EMA::Random_Number_Generator RNG_2;
    for(size_t i = 0; i < 10; ++i) {
        BOOST_CHECK_EQUAL(U01(RNG_1), U01(RNG_2));
    }
}

BOOST_AUTO_TEST_CASE(DifferentSeeds) {
    boost::random::uniform_real_distribution<> U01;
    EMA::Random_Number_Generator RNG_1;
    EMA::Random_Number_Generator RNG_2;
    RNG_1.Seed(0);
    RNG_2.Seed(1);
    for(size_t i = 0; i < 10; ++i) {
        BOOST_CHECK_NE(U01(RNG_1), U01(RNG_2));
    }
}

BOOST_AUTO_TEST_SUITE_END()