/*
 * File:   DAE_IDAS_Dense_Test.cpp
 * Author: Iratxo Flores-Lorca
 *
 * Created on Jan 8, 2013, 12:22 PM
 */

#define BOOST_TEST_MODULE DAE_IDAS_Dense_Test
#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"

#include <boost/test/included/unit_test.hpp>

#include <vector>
#include <string>

struct DAE_IDAS_Dense_Test_Fixture {
public:
    DAE_IDAS_Dense_Test_Fixture() {}
    
    ~DAE_IDAS_Dense_Test_Fixture() {}

    Interface Parsed_Data;
    TimeSeries_Counts_Manager TSM;
    
    size_t NumberOfEquations;                // number of equations
    std::vector<double> Initial_Counts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Initial_Time;                     // Initial Time
    double Time_Stop;                        // Stop Time
    std::vector<std::string> muVariables;
    std::vector<std::string> muEquations;
};

BOOST_FIXTURE_TEST_SUITE(DAE_IDAS_Dense_Test_Suite, DAE_IDAS_Dense_Test_Fixture)

BOOST_AUTO_TEST_CASE(Roberts_dns_Test) {

    NumberOfEquations = 3;
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(0.0);
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(-0.04);
    Initial_Counts.push_back(0.04);
    Initial_Counts.push_back(0.0);
    
    Absolute_Tolerance.push_back(1.0e-8);
    Absolute_Tolerance.push_back(1.0e-14);
    Absolute_Tolerance.push_back(1.0e-6);
    Relative_Tolerance = 1.0e-4;
    Initial_Time = 0.0;
    Time_Stop = 1.e6;
    
    muVariables.push_back("ya1");
    muVariables.push_back("ya2");
    muVariables.push_back("ya3");
    muVariables.push_back("yd1");
    muVariables.push_back("yd2");
    muVariables.push_back("yd3");
    
    muEquations.push_back("- yd1 - 0.04*ya1 + 1.0e4*ya2*ya3");
    muEquations.push_back("- yd2 + 0.04*ya1 - 1.0e4*ya2*ya3 - 3.0e7*ya2*ya2");
    muEquations.push_back("- yd3 + 3.0e7*ya2*ya2");
    muEquations.push_back("ya1 + ya2 + ya3 - 1");
    /*
    ODE_Input_Index Input_container(
                    NumberOfEquations,
                    Initial_Counts,
                    Absolute_Tolerance,
                    Relative_Tolerance,
                    Initial_Time,
                    Time_Stop,
                    muVariables,
                    muEquations
    );
    
    TS_Container.push_back(
    TimeSeries_input(
         1,          // Part_ID
                     
        "Mol_A",    // Part_UserName
                     
        "0.0.1",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         1,          // StartTime
         
         4.e10,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);
    
        TS_Container.push_back(
    TimeSeries_input(
         2,          // Part_ID
                     
        "Mol_B",    // Part_UserName
                     
        "0.0.2",     //  Part_UserIndex
                     
         1,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         1,          // StartTime
         
         4.e10,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
                            
);    TS_Container.push_back(
    TimeSeries_input(
         3,          // Part_ID
                     
        "Mol_C",    // Part_UserName
                     
        "0.0.2",     //  Part_UserIndex
                     
         2,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         1,          // StartTime
         
         4.e10,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "500,5000,50000,100000",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);
    */
    
 //   IDAS_solver.Initialize(Input_container);
 //   TSM.Initialize(IDAS_solver, TS_Container);
 //   IDAS_solver.Start(TSM);
    
}

BOOST_AUTO_TEST_SUITE_END()

