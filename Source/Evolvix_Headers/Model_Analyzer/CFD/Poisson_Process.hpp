/// 
///  @file  Poisson_Process.hpp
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

#ifndef Evolvix_Poisson_Process_hpp
#define Evolvix_Poisson_Process_hpp

#include <Evolvix_Headers/Workers/Worker_Exception.hpp>
#include <Evolvix_Headers/Tool/Random_Number_Generator.hpp>

#include <limits>

#include <boost/math/special_functions/fpclassify.hpp>
#include <boost/random/exponential_distribution.hpp>
#include <boost/smart_ptr/shared_ptr.hpp>

namespace Evolvix {
namespace Model_Analyzer {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Simulates a Poisson process by storing the next event time.
    ///  @details Based on Gibson, M. A. & Bruck, J. Efficient Exact Stochastic
    ///           Simulation of Chemical Systems with Many Species and Many
    ///           Channels. J. Phys. Chem. A 104, 1876–1889 (2000).
    ////////////////////////////////////////////////////////////////////////////////
    class Poisson_Process {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor should not be used.
        ///  @exception Worker_Exception, which is thrown is this is used
        ///
        Poisson_Process();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor that sets the Random Number Generator.
        ///  @param     Random_Number_Generator that will be used.
        ///
        Poisson_Process(boost::shared_ptr
                        <::Evolvix::Random_Number_Generator>
                        RNG_ptr_vpar);

        ~Poisson_Process();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     resets the Poisson process by setting the Propensity
        ///             to zero and the Next_Event_Time to infinity.
        ///
        void Reset();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    double that is the time till the next event.
        ///
        double Get_Next_Event_Time() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Goes to the time of the next event.
        ///  @details   Draws a new Time_Till_Next_Event.
        ///
        void Go_To_Next_Event();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates the propensity (AKA intensity) of the Poisson process.
        ///  @details   Adjusts the time according to Gibson and Bruck's method.
        ///  @param     double that is the new propensity.
        ///
        void Update_Next_Event_Time(double New_Propensity_vpar,
                               double Current_Global_Time_vpar);
        
    private:
        double Next_Event_Time;
        
        double Propensity; ///< Parameter for the exponential distribution of Time_Till_Next_Event
        
        boost::shared_ptr<::Evolvix::Random_Number_Generator> RNG_ptr;
        
        boost::random::exponential_distribution<> Exp_Dist;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets Next_Event_Time to an exponentially-distributed
        ///             random variate, where the parameter is the Propensity.
        ///
        void Draw_Next_Event_Time(double Current_Global_Time_vpar);
    };
}}



#endif
