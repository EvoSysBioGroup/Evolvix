//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#define BOOST_TEST_MODULE SDM_Test
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Simulator.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.h"
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include <boost/test/included/unit_test.hpp>


 struct TSM_Test_Fixture {
 public:
 TSM_Test_Fixture() {}
 
 ~TSM_Test_Fixture() {}
 
 Simulator SSA_Sim;
 Evolvix_Internal_Representation Evolvix_Internal_Represenation;
 TS_set TS_Container;
 TimeSeries_Counts_Manager TSM;
 };
 
 BOOST_FIXTURE_TEST_SUITE(TimeSeriesManager_Test_Suite, TSM_Test_Fixture)
 
 BOOST_AUTO_TEST_CASE(SimpleTest) {
     //create your own query here and put it into TSSet
     TS_Container.insert(
        TimeSeries_input(
            1,          // Part_ID

            0,          // TS_ID

            1,          // TS_type 0:No_CountLimits 1:Count_Limits

            0,          // StartTime

            200,        // EndTime

            10,          // LowerLimit_Value

            30,          // UpperLimit_Value

            0,          // ChangesExceeding_Measure

            0,          // ChangesExceeding Limit_1

            0,          // ChangesExceeding Limit_2

            0,          // ReportingTime_Interval

            "20",         // Record_Values_When_Crossing_Times

            "",         // Record_Times_When_Crossing_values

            0,          // File_Type

            "/Users/Kurt/Desktop/Data_Stuff.txt")// File_Name
    );       
 
     TSM.Initialize(SSA_Sim, TS_Container);

     SSA_Sim.Start(TSM);
 }
 
 BOOST_AUTO_TEST_SUITE_END()
 
