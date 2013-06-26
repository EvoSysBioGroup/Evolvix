
#include "boost/test/unit_test.hpp"

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker/Worker.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"
#include <vector>
#include <string>

struct DAE_Fixture {
    Evolvix::Internal_Rep::Interface InterData;
    Evolvix::Worker Worker_DAE;
    Mock_Internal_Rep EIR;
    
    size_t NumberOfParts;                    // number of parts
    std::vector<double> Initial_Counts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Time_Start;                     // Initial Time
    double Time_Stop;                        // Stop Time
    double InitialStepsize;                  // Initial Stepsize
    std::vector<std::string> Part_Memo_IDs;
    std::vector<std::string> muEquations;
};

BOOST_FIXTURE_TEST_SUITE(DAE_IDAS_Dense_Test_Suite, DAE_Fixture)


BOOST_AUTO_TEST_CASE(Predator_Prey_Model) {
    
    Absolute_Tolerance.push_back(1.0e-8);
    Absolute_Tolerance.push_back(1.0e-14);
    Absolute_Tolerance.push_back(1.0e-6);
    Relative_Tolerance = 1.0e-4;
    Time_Start = 0.0;
    
    ////////////////////////////////////////////////////////////////////////////////
    //PREDATOR-PREY MODEL
    
    InitialStepsize = 1;
    Time_Stop = 50;
    NumberOfParts = 2;
    Initial_Counts.push_back(15);
    Initial_Counts.push_back(4);
    Initial_Counts.push_back(0);
    Initial_Counts.push_back(0);
    
    Part_Memo_IDs.push_back("Rabbits");
    Part_Memo_IDs.push_back("Foxes");
    Part_Memo_IDs.push_back("xd");
    Part_Memo_IDs.push_back("yd");
    
    muEquations.push_back("-xd + 0.65*Rabbits - 0.10*Rabbits*Foxes");
    muEquations.push_back("-yd + 0.06*Rabbits*Foxes - 0.32*Foxes");
    
    EIR.TimeSeries_input(
                          0,          // Part_ID
                          
                          "Rabbits",    // Part_Memo_ID
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_CountLimits 1:Count_Limits
                          
                          0,          // Time_Start
                          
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
    
    
    EIR.TimeSeries_input(
                          1,          // Part_ID
                          
                          "Foxes",    // Part_Memo_ID
                          
                          "0.0.2",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_CountLimits 1:Count_Limits
                          
                          0,          // Time_Start
                          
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
    
    EIR.Task_input(0,
                    1,
                    true,
                    1);
    
    EIR.DAE_Input_Index(
                         NumberOfParts,
                         Initial_Counts,
                         Absolute_Tolerance,
                         Relative_Tolerance,
                         Time_Start,
                         Time_Stop,
                         InitialStepsize,
                         Part_Memo_IDs,
                         muEquations
                         );
    
    
    InterData.Link(EIR);
    Worker_DAE.Initialize(InterData);
    Worker_DAE.Start();
}
BOOST_AUTO_TEST_CASE(Roberts_Model) {
    
    ////////////////////////////////////////////////////////////////////////////////
    //ROBERTS MODEL
    Time_Stop = 1.e6;
    InitialStepsize = .04;
    NumberOfParts = 3;
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(0.0);
    Initial_Counts.push_back(1.0);
    Initial_Counts.push_back(-0.04);
    Initial_Counts.push_back(0.04);
    Initial_Counts.push_back(0.0);
    
    Part_Memo_IDs.push_back("Mol_A");
    Part_Memo_IDs.push_back("Mol_B");
    Part_Memo_IDs.push_back("Mol_C");
    Part_Memo_IDs.push_back("yd1");
    Part_Memo_IDs.push_back("yd2");
    Part_Memo_IDs.push_back("yd3");
    
    muEquations.push_back("- yd1 - 0.04*Mol_A + 1.0e4*Mol_B*Mol_C");
    muEquations.push_back("- yd2 + 0.04*Mol_A - 1.0e4*Mol_B*Mol_C - 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("- yd3 + 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("Mol_A + Mol_B + Mol_C - 1");
    
     EIR.TimeSeries_input(
     1,          // Part_ID
     
     "Mol_A",    // Part_Memo_ID
     
     "0.0.1",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // Time_Start
     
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
     
     
     EIR.TimeSeries_input(
     2,          // Part_ID
     
     "Mol_B",    // Part_Memo_ID
     
     "0.0.2",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // Time_Start
     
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
     
     
     EIR.TimeSeries_input(
     3,          // Part_ID
     
     "Mol_C",    // Part_Memo_ID
     
     "0.0.3",     //  Part_UserIndex
     
     0,          // TS_type 0:No_CountLimits 1:Count_Limits
     
     1,          // Time_Start
     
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
}


BOOST_AUTO_TEST_SUITE_END()
