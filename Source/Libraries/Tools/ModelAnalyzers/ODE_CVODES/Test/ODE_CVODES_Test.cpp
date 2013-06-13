/*
 * File:   ODE_CVODES_Test.cpp
 * Author: Iratxo Flores-Lorca
 *
 * Created on Jan 8, 2013, 12:22 PM
 */

#define BOOST_TEST_MODULE ODE_CVODES_Test
#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODES/ODE_CVODES.h"
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include <boost/test/included/unit_test.hpp>
#include <vector>
#include <string>
struct ODE_CVODES_Test_Fixture {
public:
    ODE_CVODES_Test_Fixture() {}
    
    ~ODE_CVODES_Test_Fixture() {}

    Evolvix_Internal_Representation Parsed_model;
    ODE_CVODES CVODES_solver;
    TS_set TS_Container;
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

BOOST_FIXTURE_TEST_SUITE(ODE_CVODES_Test_Suite, ODE_CVODES_Test_Fixture)

BOOST_AUTO_TEST_CASE(Roberts_dns_Test) {

    NumberOfEquations = 3;
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(0.0);
    Initial_Counts.push_back(1.0);
    Absolute_Tolerance.push_back(1.0e-8);
    Absolute_Tolerance.push_back(1.0e-14);
    Absolute_Tolerance.push_back(1.0e-6);
    Relative_Tolerance = 1.0e-4;
    Initial_Time = 0.0;
    Time_Stop = 1.e6;
    
    muVariables.push_back("y1");
    muVariables.push_back("y2");
    muVariables.push_back("y3");
    
    muEquations.push_back("-0.04*y1 + 1.0e4*y2*y3");
    muEquations.push_back("0.04*y1 - 1.0e4*y2*y3 - 3.0e7*y2*y2");
    muEquations.push_back("3.0e7*y2*y2");
    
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
    
    
    CVODES_solver.Initialize(Input_container);
    TSM.Initialize(CVODES_solver, TS_Container);
    CVODES_solver.Start(TSM);
    
}

BOOST_AUTO_TEST_SUITE_END()

