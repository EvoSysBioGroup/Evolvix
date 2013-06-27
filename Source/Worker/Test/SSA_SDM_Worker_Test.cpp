
#define BOOST_TEST_MODULE "SSA_SDM_Worker_Tests"

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker/Worker.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"
#include <vector>
#include <string>
#include <map>

#include "boost/test/unit_test.hpp"

struct SSA_Fixture {
    Evolvix::Internal_Rep::Interface InterData;
    Evolvix::Worker Worker_SSA;
    Mock_Internal_Rep EIR;
    
    size_t NumberOfParts;                                       // Number of parts
    std::vector<double> Initial_Amounts;                         // Initial y components
    double Time_Start;                                          // Initial Time
    double Time_Stop;                                           // Stop Time
    std::vector<std::map<size_t, double> > ActionsPartsTable;   // AffectedActions and Net Chang
    std::vector<std::string> Part_Memo_IDs;                     // Part Memo IDs
    std::vector<std::string> PropensityFunctions;               // Propensity Functions
    
};

BOOST_FIXTURE_TEST_SUITE(SSA_SDM_Test_Suite, SSA_Fixture)

BOOST_AUTO_TEST_CASE(Predator_Prey_Model) {
    /*
    NumberOfParts = 2;

    Initial_Amounts.push_back(15);
    Initial_Amounts.push_back(4);
    
    Time_Start = 0;
    Time_Stop = 50;
    
    Part_Memo_IDs.push_back("Rabbits");
    Part_Memo_IDs.push_back("Foxes");
    
    EIR.Task_input(0,        // Task_ID,
                   1,        // Max Number of Tasks
                   true,     // Valid Task
                   0);       // Model_Analyzer_ID_vpar (SSA_SDM = 0, DAE_IDAS = 1)
    
    //PROPENSITY AND ACTIONSPARTABLE GO HERE
    
    EIR.SDM_Input_Index(
                        NumberOfParts,
                        Initial_Amounts,
                        Time_Start,
                        Time_Stop,
                        ActionsPartsTable,
                        Part_Memo_IDs,
                        PropensityFunctions
                        );
    
    EIR.TimeSeries_input(
                          1,          // Part_ID
                          
                          "Rabbits",    // Part_Memo_ID
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
                          0,          // Time_Start
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    
    EIR.TimeSeries_input(
                          2,          // Part_ID
                          
                          "Foxes",    // Part_Memo_ID
                          
                          "0.0.2",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
                          0,          // Time_Start
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    ////////////////////////////////////////////////////////////////////////////////
    
    InterData.Link(EIR);
    Worker_SSA.Initialize(InterData);
    Worker_SSA.Start();
*/
}

BOOST_AUTO_TEST_SUITE_END()

 