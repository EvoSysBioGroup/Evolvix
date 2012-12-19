//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#define BOOST_TEST_MODULE SDM_Test
#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE/ODE_CVODE.h"
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include <boost/test/included/unit_test.hpp>


 struct TSM_Test_Fixture {
 public:
 TSM_Test_Fixture() {}
 
 ~TSM_Test_Fixture() {}
 
 ODE_CVode CVode;
 Evolvix_Internal_Representation Evolvix_Internal_Represenation;
 TS_set TS_Container;
 TimeSeries_Counts_Manager TSM;
 };
 
 BOOST_FIXTURE_TEST_SUITE(TimeSeriesManager_Test_Suite, TSM_Test_Fixture)

BOOST_AUTO_TEST_CASE(CrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CrossingTimes_A",    // Part_UserName
                     
        "0.0.1",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         0,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "20,30,50,60",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);
    
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);
}


BOOST_AUTO_TEST_CASE(CrossingCounts) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CrossingCounts_B",    // Part_UserName
                     
        "0.0.2",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "5,20,32,40",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);
    
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);
}


BOOST_AUTO_TEST_CASE(CrossingCountsTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CrossingCountsTimes_C",    // Part_UserName
                     
        "0.1.1",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,          // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "15,20,25,60",         // Record_Counts_When_Crossing_Times
         
         "2,5,20,32,40",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);
    
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);
}


BOOST_AUTO_TEST_CASE(StepTest) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountStep_A",    // Part_UserName
                     
        "1.0.1",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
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

    
    
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);
}

BOOST_AUTO_TEST_CASE(BaseTest_CrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountStepCrossingTimes_B",// Part_UserName
                     
         "1.0.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "40,80,100,30,150",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(NoCountStepCrossingCounts) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountStepCrossingCounts_C",// Part_UserName
                     
         "1.0.3",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "2,5,20,32,40",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(IntervalTime) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountInterval_C",// Part_UserName
         
         "1.1.1",     //  Part_UserIndex
                     
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(IntervalTime_CrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountIntervalCrossingTimes_D",// Part_UserName
                     
         "1.1.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "15.6,102,40.5",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(IntervalTime_CrossingCounts) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "NoCountIntervalCrossingCounts_D",// Part_UserName
                     
         "1.1.3",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         10,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "2,5,20,32,40",          // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}


BOOST_AUTO_TEST_CASE(CountLimits) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountStep_E",// Part_UserName
                     
         "2.0.1",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         12,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountLimits_CrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountStep_CrossingTimes_F",// Part_UserName
                     
         "2.0.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         12,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "20,120,40.5,172",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountLimits_Interval) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountInterval_G",// Part_UserName
                     
         "2.1.1",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         12,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountIntervalCrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountIntervalCrossingTimes_H",// Part_UserName
                     
         "2.1.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         160,        // EndTime
         
         12,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "12,24,32,45.6,66,88,131,144",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountTime) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountTime_I",// Part_UserName
                     
         "3.0.1",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         40,          // StartTime
         
         140,        // EndTime
         
         11,          // LowerLimit_Value
         
         39,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}


BOOST_AUTO_TEST_CASE(CountTimeCrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountTimeCrossingTimes_J",// Part_UserName
                     
         "3.0.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         40,          // StartTime
         
         140,        // EndTime
         
         11,          // LowerLimit_Value
         
         39,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "12,24,32,45.6,66,88,131,144",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountTimeInterval) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountTimeInterval_J",// Part_UserName
                     
         "3.1.1",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         40,          // StartTime
         
         140,        // EndTime
         
         10,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

BOOST_AUTO_TEST_CASE(CountTimeIntervalCrossingTimes) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
                     
        "CountTimeIntervalCrossingTimes_K",// Part_UserName
                     
         "3.1.2",     //  Part_UserIndex
         
         0,          // TS_ID
         
         1,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         40,          // StartTime
         
         140,        // EndTime
         
         10,          // LowerLimit_Value
         
         30,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         5,          // ReportingTime_Interval
         
         "12,24,32,45.6",         // Record_Counts_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

        
    //initialize the CVODE Simulator
    CVode.Initialize();
    TSM.Initialize(CVode, TS_Container);
    CVode.Start(TSM);

}

 BOOST_AUTO_TEST_SUITE_END()
 
