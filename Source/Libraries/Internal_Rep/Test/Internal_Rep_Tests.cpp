/// 
///  @file  Interface_For_Input_Tests---.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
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

#define BOOST_TEST_MODULE "Interface_For_Input_Tests"

#include "boost/test/unit_test.hpp"

#include "Evolvix_Protobuf_Full.pb.h"
#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Output.hpp"

namespace EPB = Evolvix::Internal_Rep::Protobuf;
namespace EIR = Evolvix::Internal_Rep;

struct Internal_Rep_Input_Output {
    EPB::Quest Internal_Rep;
    EIR::Interface_Input Interface_In;
    EIR::Interface_Output Interface_Out;
    
    Internal_Rep_Input_Output() : Interface_In(&Internal_Rep),
                                  Interface_Out(&Internal_Rep) {}
    
    ~Internal_Rep_Input_Output() {}
};

BOOST_FIXTURE_TEST_SUITE(Test_Internal_Rep_Protobuf, Internal_Rep_Input_Output)

BOOST_AUTO_TEST_CASE(Add_New_Actions) {
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__ID_Maximal(),1);
    
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(), 1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__ID_Maximal(),2);
}

BOOST_AUTO_TEST_CASE(Add_Affected_Parts) {
    
    Evolvix::Action_ID ActionID = Interface_In.Get_Action_ID();
    Interface_In.Add_Affected_Part(ActionID, 0);
    Interface_In.Add_Affected_Part(ActionID, 1);
    
    std::vector<Evolvix::Part_ID> Affected_Parts = Interface_Out.Get_EIR__Action__AffectedBy_Part__ID(0);
    BOOST_REQUIRE_EQUAL(Affected_Parts.size(), 2);
    BOOST_CHECK_EQUAL(Affected_Parts[0], 0);
    BOOST_CHECK_EQUAL(Affected_Parts[1], 1);
     
}

BOOST_AUTO_TEST_CASE(Add_Part) {
    Interface_In.Add_Part("15", "Rabbits", "0.0.1");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__ID_Maximal(),1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__Memo_ID(0), "Rabbits");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__User_Index(0),"0.0.1");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__Amount_Initial(0), 15);

}

BOOST_AUTO_TEST_CASE(Add_TimeSeries) {
    Interface_In.Add_TimeSeries(
                            "0",        // Part_ID
                            
                            "5",        // Time_Start
                            
                            "50",       // EndTime
                            
                            "",         // LowerLimit_Value
                            
                            "",         // UpperLimit_Value
                            
                            "",         // Accuracy
                            
                            "",         // AcurracyTolerance
                            
                            "",         // AcurracyTolerance_2
                            
                            "10",       // ReportingTime_Interval
                            
                            "",         // Crossing_Times
                            
                            "",         // Crossing_values
                            
                            "");        // File_Name
    
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Part_ID(0), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Start(0), 5);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Stop(0), 50);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Measure(0), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Limit_1(0), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Limit_2(0), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval(0), 10);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(0), "");
}

BOOST_AUTO_TEST_CASE(Add_New_SimulationDAE) {
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__ID_Maximal(),1);
    
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(), 1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__ID_Maximal(),2);
}

BOOST_AUTO_TEST_SUITE_END()