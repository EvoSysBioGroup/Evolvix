/// 
///  @file  RandomNumberGenerator.hpp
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

#ifndef SSA_SDM_Tests_RandomNumberGenerator_hpp
#define SSA_SDM_Tests_RandomNumberGenerator_hpp

#include "boost/random/mersenne_twister.hpp"
#include "boost/random/variate_generator.hpp"

namespace Evolvix {
namespace Model_Analyzer {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Can be used to generate pseudorandom numbers.  Use in conjunction with a boost random variable distribution, such as boost::random::uniform_real_distribution.
    ///  @details Wraps a pseudorandom number generator; for example, boost::random::mt19937.
    ////////////////////////////////////////////////////////////////////////////////
    class RandomNumberGenerator {
    public:
        typedef boost::random::mt19937::result_type result_type; ///< At the time of writing, it is a uint32_t.
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor
        ///
        RandomNumberGenerator();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor      ￼
        ///
        virtual ~RandomNumberGenerator();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   The number returned by this function should be given to a boost distribution, such as boost::random::uniform_real_distribution.
        ///  @return    ￼A pseudorandom number, which is provided by the underlying generator.￼
        ///
        virtual result_type operator()();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Seed the generator.
        ///  @param     uint32_t seed
        ///
        virtual void Seed(uint32_t);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Returns the smallest possible pseudorandom number, which is defined by the underlying generator.
        ///
        result_type min() BOOST_PREVENT_MACRO_SUBSTITUTION {
            return MT_Gen.min();
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Returns the largest possible pseudorandom number, which is defined by the underlying generator.
        ///
        result_type max() BOOST_PREVENT_MACRO_SUBSTITUTION {
            return MT_Gen.max();
        }
        
    private:
        boost::random::mt19937 MT_Gen; ///< The generator wrapped by this RandomNumberGenerator class.
    };
}}

#endif