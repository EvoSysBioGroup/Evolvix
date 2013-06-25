//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#include "boost/test/unit_test.hpp"

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker/Worker.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"
#include <vector>
#include <string>


BOOST_AUTO_TEST_CASE(DAE_IDAS_Dense_Worker_Test) {
    Interface InterData;
    Worker Worker_DAE;
    Mock_Internal_Rep Mock;

    size_t NumberOfEquations;                // number of equations
    std::vector<double> Initial_Counts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Initial_Time;                     // Initial Time
    double Time_Stop;                        // Stop Time
    double InitialStepsize;                  // Initial Stepsize
    std::vector<std::string> muVariables;
    std::vector<std::string> muEquations;
    
    Absolute_Tolerance.push_back(1.0e-8);
    Absolute_Tolerance.push_back(1.0e-14);
    Absolute_Tolerance.push_back(1.0e-6);
    Relative_Tolerance = 1.0e-4;
    Initial_Time = 0.0;
    
    ////////////////////////////////////////////////////////////////////////////////
    //ROBERTS MODEL
    /*
    Time_Stop = 1.e6;
    InitialStepsize = .04;
     NumberOfEquations = 3;
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(0.0);
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(-0.04);
    Initial_Counts.push_back(0.04);
    Initial_Counts.push_back(0.0);
    
    muVariables.push_back("Mol_A");
    muVariables.push_back("Mol_B");
    muVariables.push_back("Mol_C");
    muVariables.push_back("yd1");
    muVariables.push_back("yd2");
    muVariables.push_back("yd3");
    
    muEquations.push_back("- yd1 - 0.04*Mol_A + 1.0e4*Mol_B*Mol_C");
    muEquations.push_back("- yd2 + 0.04*Mol_A - 1.0e4*Mol_B*Mol_C - 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("- yd3 + 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("Mol_A + Mol_B + Mol_C - 1");
    
     Mock.TimeSeries_input(
     1,          // Part_ID
     
     "Mol_A",    // Part_Memo_ID
     
     "0.0.1",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // StartTime
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     1,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "",         // Record_Counts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     
     
     Mock.TimeSeries_input(
     2,          // Part_ID
     
     "Mol_B",    // Part_Memo_ID
     
     "0.0.2",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // StartTime
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     5,          // ReportingTime_Interval
     
     "",         // Record_Counts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     
     
     Mock.TimeSeries_input(
     3,          // Part_ID
     
     "Mol_C",    // Part_Memo_ID
     
     "0.0.3",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // StartTime
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "500,5000,50000,100000",         // Record_Counts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     */
     
     
    ////////////////////////////////////////////////////////////////////////////////
    //PREDATOR-PREY MODEL
    
    InitialStepsize = 1;
    Time_Stop = 50;
    NumberOfEquations = 2;
    Initial_Counts.push_back(15);
    Initial_Counts.push_back(4);
    Initial_Counts.push_back(0);
    Initial_Counts.push_back(0);
    
    muVariables.push_back("Rabbits");
    muVariables.push_back("Foxes");
    muVariables.push_back("xd");
    muVariables.push_back("yd");
    
    muEquations.push_back("-xd + 0.65*Rabbits - 0.10*Rabbits*Foxes");
    muEquations.push_back("-yd + 0.06*Rabbits*Foxes - 0.32*Foxes");
    
    Mock.TimeSeries_input(
                          0,          // Part_ID
                          
                          "Rabbits",    // Part_Memo_ID
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_CountLimits 1:Count_Limits
                          
                          0,          // StartTime
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Counts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    
    Mock.TimeSeries_input(
                          1,          // Part_ID
                          
                          "Foxes",    // Part_Memo_ID
                          
                          "0.0.2",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_CountLimits 1:Count_Limits
                          
                          0,          // StartTime
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Counts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    ////////////////////////////////////////////////////////////////////////////////
    
    Mock.Task_input(0,
                    1,
                    true,
                    1);
    
    Mock.DAE_Input_Index(
                      NumberOfEquations,
                      Initial_Counts,
                      Absolute_Tolerance,
                      Relative_Tolerance,
                      Initial_Time,
                      Time_Stop,
                      InitialStepsize,
                      muVariables,
                      muEquations
                         );
    
    
    InterData.Link(Mock);
    Worker_DAE.Initialize(InterData);
    Worker_DAE.Start();
}



 