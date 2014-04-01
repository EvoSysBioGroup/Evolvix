/// 
///  @file  Part.hpp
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

#ifndef SSA_SDM_Part_hpp
#define SSA_SDM_Part_hpp

#include <Evolvix_Headers/Workers/Worker_Exception.hpp>
#include <Evolvix_Headers/Evolvix.hpp>
#include <cmath>

namespace Evolvix {
namespace Model_Analyzer {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Stores information about a Part.
    ////////////////////////////////////////////////////////////////////////////////
    class Part {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor
        ///
        Part();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor
        ///  @param     Part_ID parameter is used to set the Part's ID
        ///  @param     Set to true if Lazy Updating should be enabled.
        ///
        Part(const Evolvix::Part_ID ID_vpar,
             const double Lazy_Update_Tol_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor
        ///
        ~Part();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Changes the amount of the Part.
        ///  @param     How much to change the Part's amount by
        ///
        void Change_Amount(const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Assigns Amount to Previous_Amount.
        ///
        void Update_Previous_Amount();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param    amount of the Part
        ///
        void Set_Amount(double Amount_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    The amount of the Part.
        ///
        double Get_Amount() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Used to initialize the muParser propensity functions in the actions.
        ///  @return    double* which points to the Part's amount
        ///
        double* Get_Amount_ptr();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Previous_Amount
        ///
        double Get_Previous_Amount() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Part_ID of the part.
        ///
        Evolvix::Part_ID Get_ID() const;
        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    true if Lazy Update is enabled.
        ///
        bool Lazy_Update_Is_Enabled() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    true if it is time to update dependent propensities.
        ///
        bool Must_Update_Propensities_Immediately();
        
        size_t Num_Skipped_Updates;
        
        size_t Num_Lazy_Updates;
        
        size_t Num_Immediate_ExtraLoop_Updates;

        size_t Num_Immediate_Updates;

        
        
    private:
        double Amount; ///< The current amount of the Part
        
        double Previous_Amount; ///< Amount of the Part at the previous time step.
        
        Evolvix::Part_ID ID; ///< The Part's unique ID
        
        double Lazy_Update_Tol;
        
        double Amount_At_Last_Propensity_Update;
    };
}}

#endif
