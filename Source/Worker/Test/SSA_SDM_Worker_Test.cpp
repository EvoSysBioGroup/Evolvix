
#define BOOST_TEST_MODULE "SSA_SDM_Worker_Tests"

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker.hpp"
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
    
    size_t NumberOfParts;                                       // Number of Parts
    std::vector<double> Initial_Amounts;                        // Initial y components
    double Time_Start;                                          // Initial Time
    double Time_Stop;                                           // Stop Time
    
    //vector: index = action ID, map: key=partID, value=net change
    std::vector<std::map<size_t, double> > ActionsPartsTable;   // AffectedActions and Net Chang
    std::vector<std::string> Part_Memo_IDs;                     // Part Memo IDs
    std::vector<std::string> PropensityFunctions;               // Propensity Functions
    
};

BOOST_FIXTURE_TEST_SUITE(SSA_SDM_Test_Suite, SSA_Fixture)

BOOST_AUTO_TEST_CASE(Exp_Pop_Growth) {
    /*
    NumberOfParts = 1;
    Initial_Amounts.push_back(10);
    Time_Start = 0;
    Time_Stop = 10;

    //insert action 0
    std::map<size_t, double> Zeroth_Action_Affected_Parts_And_Net_Change;
    Zeroth_Action_Affected_Parts_And_Net_Change[0] = 1;
    ActionsPartsTable.push_back(Zeroth_Action_Affected_Parts_And_Net_Change);
    
    Part_Memo_IDs.push_back("Rabbits");
    
    PropensityFunctions.push_back("0.1*Rabbits");
    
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
                          0,          // Part_ID
                          
                          "Rabbits",    // Part_Memo_ID
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
                          0,          // Time_Start
                          
                          10,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          1,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    ////////////////////////////////////////////////////////////////////////////////
    
    InterData.Link(EIR, "Prototest");
    Worker_SSA.Initialize(InterData);
    Worker_SSA.Start();
    */
}
    /*
BOOST_AUTO_TEST_CASE(Predator_Prey) {

    NumberOfParts = 2;
    Initial_Amounts.push_back(100);
    Initial_Amounts.push_back(15);
    Time_Start = 0;
    Time_Stop = 30;
    
    std::map<size_t, double> Action_Zero;
    Action_Zero[0] = 1;
    ActionsPartsTable.push_back(Action_Zero);
    
    std::map<size_t, double> Action_One;
    Action_One[0] = -1;
    ActionsPartsTable.push_back(Action_One);
    
    std::map<size_t, double> Action_Two;
    Action_Two[0] = -1;
    Action_Two[1] = 1;
    ActionsPartsTable.push_back(Action_Two);
    
    std::map<size_t, double> Action_Three;
    Action_Three[1] = -1;
    ActionsPartsTable.push_back(Action_Three);
    
    EIR.Task_input(0,        // Task_ID,
                   1,        // Max Number of Tasks
                   true,     // Valid Task
                   0);       // Model_Analyzer_ID_vpar (SSA_SDM = 0, DAE_IDAS = 1)
    
    Part_Memo_IDs.push_back("Rabbits");
    Part_Memo_IDs.push_back("Foxes");
    
    PropensityFunctions.push_back(".8 * Rabbits");
    //need to use nCr function
    PropensityFunctions.push_back(".008 * Rabbits * Foxes");
    PropensityFunctions.push_back(".005 * Rabbits * Foxes");
    PropensityFunctions.push_back(".6 * Foxes");
    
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
                         0,          // Part_ID
                         
                         "Rabbits",    // Part_Memo_ID
                         
                         "0.0.1",     //  Part_UserIndex
                         
                         0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                         
                         0,          // Time_Start
                         
                         30,          // EndTime
                         
                         0,          // LowerLimit_Value
                         
                         0,          // UpperLimit_Value
                         
                         1,          // ChangesExceeding_Measure
                         
                         1,          // ChangesExceeding Limit_1
                         
                         0,          // ChangesExceeding Limit_2
                         
                         0,          // ReportingTime_Interval
                         
                         "",         // Record_Amounts_When_Crossing_Times
                         
                         "",         // Record_Times_When_Crossing_values
                         
                         0,          // File_Type
                         
                         "");// File_Name
    
    EIR.TimeSeries_input(
                         1,          // Part_ID
                         
                         "Foxes",    // Part_Memo_ID
                         
                         "0.0.1",     //  Part_UserIndex
                         
                         0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                         
                         0,          // Time_Start
                         
                         30,          // EndTime
                         
                         0,          // LowerLimit_Value
                         
                         0,          // UpperLimit_Value
                         
                         1,          // ChangesExceeding_Measure
                         
                         1,          // ChangesExceeding Limit_1
                         
                         0,          // ChangesExceeding Limit_2
                         
                         0,          // ReportingTime_Interval
                         
                         "",         // Record_Amounts_When_Crossing_Times
                         
                         "",         // Record_Times_When_Crossing_values
                         
                         0,          // File_Type
                         
                         "");// File_Name
    
    ////////////////////////////////////////////////////////////////////////////////
    
    InterData.Link(EIR, "ProtoTest");
    Worker_SSA.Initialize(InterData);
    Worker_SSA.Start();
     
}*/

BOOST_AUTO_TEST_SUITE_END()

