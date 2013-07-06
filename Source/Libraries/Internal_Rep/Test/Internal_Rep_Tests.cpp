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
#include "Evolvix_Headers/Internal_Rep/Interface_Transformer.hpp"

namespace EPB = Evolvix::Internal_Rep::Protobuf;
namespace EIR = Evolvix::Internal_Rep;

struct Internal_Rep_Input_Output {
    EPB::Quest Internal_Rep;
    EIR::Interface_Input Interface_In;
    EIR::Interface_Output Interface_Out;
    
    Evolvix::Item_ID NamespaceID = 0;
    std::string UserIndex = "1";
    std::string SubCatName = "SubCatName";
    Evolvix::Item_ID SubCatID = 0;
    std::string AmountForPropensity = "0";
    
    Internal_Rep_Input_Output() : Interface_In(&Internal_Rep),
                                  Interface_Out(&Internal_Rep) {}
    
    ~Internal_Rep_Input_Output() {}
};

BOOST_FIXTURE_TEST_SUITE(Test_Internal_Rep_Protobuf, Internal_Rep_Input_Output)

BOOST_AUTO_TEST_CASE(Add_Part) {
    
    Evolvix::Part_ID PT_ID = Interface_In.Get_Part_ID(NamespaceID, "Rabbits", UserIndex, SubCatName, SubCatID);
    Interface_In.Set_EIR__Part__Amount_Initial(PT_ID, "15");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__ID_Maximal(), 1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__Memo_ID(PT_ID), "Part_0");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__User_Name(PT_ID),"Rabbits");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__User_Index(PT_ID),"1");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__Amount_Initial(PT_ID), 15);
    
}

//does not test to see if I set the UserName correctly
BOOST_AUTO_TEST_CASE(Add_And_Retrieve_Parts) {
    //add new Parts
    Interface_In.Get_Part_ID(NamespaceID, "A", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "B", UserIndex, SubCatName, SubCatID);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Part__ID_Maximal(),2);
    
    //get IDs of the Parts after they are already inserted into the Internal_Rep
    BOOST_CHECK_EQUAL(Interface_In.Get_Part_ID(NamespaceID, "A", UserIndex, SubCatName, SubCatID), 0);
    BOOST_CHECK_EQUAL(Interface_In.Get_Part_ID(NamespaceID, "B", UserIndex, SubCatName, SubCatID), 1);
    
    BOOST_CHECK(Interface_Out.Get_EIR__Part__Exists(0));
    BOOST_CHECK(Interface_Out.Get_EIR__Part__Exists(1));
}

BOOST_AUTO_TEST_CASE(Add_New_Actions) {
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(NamespaceID, "myAction0", UserIndex, SubCatName, SubCatID), 0);
    BOOST_CHECK_EQUAL(Interface_In.Get_Action_ID(NamespaceID, "myAction1", UserIndex, SubCatName, SubCatID), 1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__ID_Maximal(),2);
    BOOST_CHECK(Interface_Out.Get_EIR__Action__Exists(0));
    BOOST_CHECK(Interface_Out.Get_EIR__Action__Exists(1));
}

BOOST_AUTO_TEST_CASE(Add_Consumed_Produced_Modifying_Parts) {
    Evolvix::Part_ID ID_A = Interface_In.Get_Part_ID(NamespaceID, "A", UserIndex, SubCatName, SubCatID);
    Evolvix::Part_ID ID_B = Interface_In.Get_Part_ID(NamespaceID, "B", UserIndex, SubCatName, SubCatID);
                            Interface_In.Get_Part_ID(NamespaceID, "C", UserIndex, SubCatName, SubCatID);
    
    std::string Change_A = "-2";
    std::string Sign_A = "-1";
    
    std::string Change_B = "1";
    std::string Sign_B = "1";
    
    std::string Change_C = "0";
    std::string Sign_C = "0";
    
    Evolvix::Action_ID ActionID = Interface_In.Get_Action_ID(NamespaceID, "myAction0", UserIndex, SubCatName, SubCatID);
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "A", Sign_A, Change_A, AmountForPropensity, "Consumed");
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "B", Sign_B, Change_B, AmountForPropensity, "Produced");
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "C", Sign_C,Change_C, AmountForPropensity, "Modifying");
    
    std::vector<Evolvix::Part_ID> Affected_Parts = Interface_Out.Get_EIR__Action__AffectedBy_Part__ID(ActionID);
    BOOST_REQUIRE_EQUAL(Affected_Parts.size(), 2);
    BOOST_CHECK_EQUAL(Affected_Parts[0], ID_A);
    BOOST_CHECK_EQUAL(Affected_Parts[1], ID_B);
     
}

BOOST_AUTO_TEST_CASE(Construct_muParser_String) {
    Evolvix::Action_ID ActionID;
    std::string Change_A;
    std::string Sign_A;
    std::string Change_B;
    std::string Sign_B;
    
    Interface_In.Get_Part_ID(NamespaceID, "Rabbits", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "Foxes", UserIndex, SubCatName, SubCatID);

    
   // BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Action__PropensityFunction_MuParserString(ActionID), "5*nCr(Part_0,2)*Part_1");
}

BOOST_AUTO_TEST_CASE(Construct_muParser_DAE) {
    Evolvix::Action_ID ActionID;
    std::string Change_A;
    std::string Sign_A;
    std::string Change_B;
    std::string Sign_B;
    
    Interface_In.Get_Part_ID(NamespaceID, "Rabbits", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "Foxes", UserIndex, SubCatName, SubCatID);
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "RabbitsBreeding", UserIndex, SubCatName, SubCatID);
    std::string Rate = "0.65";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_A = "1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Rabbits", Sign_A, Change_A, AmountForPropensity, "Consumed");
    Change_A = "2";
    Sign_A = "1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Rabbits", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "FoxesBreeding", UserIndex, SubCatName, SubCatID);
    Rate = "0.06";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_B = "1";
    Sign_B = "-1";
    Change_A = "1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Foxes", Sign_B, Change_B, AmountForPropensity, "Consumed");
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Rabbits", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_B = "2";
    Sign_B = "1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Foxes", Sign_B, Change_B, AmountForPropensity, "Produced");
    
    
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "FoxesDying", UserIndex, SubCatName, SubCatID);
    Rate = "0.32";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_B = "1";
    Sign_B = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Foxes", Sign_B, Change_B, AmountForPropensity, "Consumed");
    
    
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "RabbitsGettingEaten", UserIndex, SubCatName, SubCatID);
    Rate = "0.10";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_A = "1";
    Sign_A = "-1";
    Change_B = "1";
    Sign_B = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Rabbits", Sign_A, Change_A, AmountForPropensity, "Consumed");
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Foxes", Sign_B, Change_B, AmountForPropensity, "Consumed");
    Change_B = "1";
    Sign_B = "1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "Foxes", Sign_B, Change_B, AmountForPropensity, "Produced");
    
    
    EIR::Interface_Transformer Transformer(&Internal_Rep);
    Transformer.Construct_muParser_Expressions_DAE();
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(0) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(1) << std::endl;
    
    //BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(0), "");
    //BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(1), "");
    
}

BOOST_AUTO_TEST_CASE(Construct_muParser_DAE_RabbitsandFoxes) {
    Evolvix::Action_ID ActionID;
    std::string Change_A;
    std::string Sign_A;
    
    Interface_In.Get_Part_ID(NamespaceID, "A", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "B", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "C", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "D", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "E", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "F", UserIndex, SubCatName, SubCatID);
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "Hetero1", UserIndex, SubCatName, SubCatID);
    std::string Rate = "k1";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_A = "+1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "A", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_A = "+1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "B", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_A = "+2";
    Sign_A = "+1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "C", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "Hetero2", UserIndex, SubCatName, SubCatID);
    Rate = "k2";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);

    
    Change_A = "+1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "A", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_A = "+1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "C", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_A = "+1";
    Sign_A = "1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "D", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "Unary", UserIndex, SubCatName, SubCatID);
    Rate = "k3";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_A = "+1";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "C", Sign_A, Change_A, AmountForPropensity, "Consumed");
    
    Change_A = "+1";
    Sign_A = "1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "E", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    Change_A = "+1";
    Sign_A = "+1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "F", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    
    ActionID = Interface_In.Get_Action_ID(NamespaceID, "Homeo", UserIndex, SubCatName, SubCatID);
    Rate = "k4";
    Interface_In.Add_Rate(Rate,
                          ActionID,
                          NamespaceID,
                          "myRate",
                          UserIndex,
                          SubCatName,
                          SubCatID);
    Change_A = "+2";
    Sign_A = "-1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "F", Sign_A, Change_A, AmountForPropensity, "Consumed");


    Change_A = "+1";
    Sign_A = "+1";
    Interface_In.Add_Part_Transformation(NamespaceID, ActionID, "B", Sign_A, Change_A, AmountForPropensity, "Produced");
    
    
    EIR::Interface_Transformer Transformer(&Internal_Rep);
    Transformer.Construct_muParser_Expressions_DAE();
    std::cout << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(0) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(1) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(2) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(3) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(4) << std::endl;
    std::cout << Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(5) << std::endl;
    
    //BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(0), "");
    //BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(1), "");

}

BOOST_AUTO_TEST_CASE(Add_TimeSeries) {
    Interface_In.Get_Part_ID(NamespaceID, "Rabbits", UserIndex, SubCatName, SubCatID);
    Interface_In.Get_Part_ID(NamespaceID, "Foxes", UserIndex, SubCatName, SubCatID);
    Evolvix::TimeSeries_ID TS_ID = Interface_In.Add_TimeSeries();
    
    TS_ID = Interface_In.Add_TimeSeries();
    Interface_In.Set_EIR__TimeSeries_Details(
                                             TS_ID,
                                             "Foxes",  // Part_ID
                                             "5",        // Time_Start
                                             "50",       // EndTime
                                             "",         // LowerLimit_Value
                                             "",         // UpperLimit_Value
                                             "",         // Accuracy
                                             "",         // AcurracyTolerance
                                             "",         // AcurracyTolerance_2
                                             "",         // ReportingTime_Interval
                                             "",         // Crossing_Times
                                             "",         // Crossing_values
                                             "");        // File_Name
    
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Part_ID(TS_ID), 1);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Start(TS_ID), 5);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Stop(TS_ID), 50);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Accuracy(TS_ID), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(TS_ID), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(TS_ID), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval(TS_ID), 0);
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(TS_ID), "");
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(), 2);
}

BOOST_AUTO_TEST_CASE(Add_New_SimulationDAE) {
}

BOOST_AUTO_TEST_CASE(Add_New_Simulation_SSA_SDM) {
    Evolvix::Simulation_ID Sim_ID = Interface_In.Add_Simulation();
    Evolvix::int64 Number_Of_Runs = 10;
    Interface_In.Set_EIR__Simulation__SSA_SDM_Details(Sim_ID, Number_Of_Runs);
    
    BOOST_CHECK_EQUAL(Interface_Out.Get_EIR__SSA_SDM_Number_Of_Runs(Sim_ID), 10);
}




BOOST_AUTO_TEST_SUITE_END()

























