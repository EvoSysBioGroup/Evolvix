//
//  timeseries_test.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/28/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_observer_test_hpp
#define TimeSeries_observer_test_hpp

TEST_F(ObserverTest, BasicCase){
    TS_Name ts_name = "MyTS";
    
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("linear", ids["linear"]);
    parser.addToReports("square", ids["square"]);

    auto instruction = parser.getInstruction();
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
    
    DatapointHub output_hub;
    for(auto reportid : instruction->getReportedIDs()){
        output_hub[reportid.name] = deliverer.getDatapoints(ts_name, reportid.name);
    }
    
    Datapoint datapoint(0,100);

    while(!output_hub["constant"].isEmpty()){
        EXPECT_EQ(datapoint, output_hub["constant"].printNext());
        datapoint.time++;
    }
    datapoint.time  = 0;
    datapoint.value = 0;
    
    while(!output_hub["linear"].isEmpty()){
        EXPECT_EQ(datapoint, output_hub["linear"].printNext());
        datapoint.time++;
        datapoint.value = datapoint.time;
    }
    datapoint.time  = 0;
    datapoint.value = 0;
    
    while(!output_hub["square"].isEmpty()){
        EXPECT_EQ(datapoint, output_hub["square"].printNext());
        datapoint.time++;
        datapoint.value = datapoint.time*datapoint.time;
    }
}

TEST_F(ObserverTest, ExcluderSeparatelyCase){
    TS_Name ts_name = "MyTS";
    
    parser.defineTimeSeries(ts_name, "Independently");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("random", ids["random"]);
    parser.addToReports("square", ids["square"]);
    
    parser.addToOperations(tag::Exclude(), "Absolute", 5);
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, ExcluderSimultaneousCase){
    TS_Name ts_name = "MyTS";
    
    parser.defineTimeSeries(ts_name, "Simultaneously");
    
    parser.addToReports("random", ids["random"]);
    parser.addToReports("random2", ids["random2"]);
    
    parser.addToOperations(tag::Exclude(), "Absolute", 2);
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, LimitersCombinedCase){
    TS_Name ts_name = "MyTS";
    
    parser.defineTimeSeries(ts_name, "Simultaneously");
    
    parser.addToReports("linear", ids["random"]);
    parser.addToReports("random2", ids["random2"]);
    parser.addToReports("square", ids["square"]);
    
    bool include_limits = false;
    std::string limit_type = "Range";
    std::vector<double> time_range({5,90});
    std::vector<double> value_range({5,200});
    
    parser.addToOperations(tag::Limit(), "LimitTime", limit_type, time_range, include_limits, "Continuous");
    parser.addToOperations(tag::Limit(), "LimitValue", limit_type, value_range, include_limits, "Continuous");
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}


TEST_F(ObserverTest, DiscretizeTimeAndDerive){
    TS_Name ts_name = "MyTS";
    
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("random", ids["random"]);
    parser.addToReports("sin", ids["sin"]);
    parser.addToReports("random2", ids["random2"]);
    
    double interval_size = 3.3;
    size_t order = 1;
    size_t queue_size = 2;
    parser.addToOperations(tag::Discretize(), "DiscretizeTime", interval_size, "Continuous");
    parser.addToOperations(tag::Derive(), order, queue_size);
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, DiscretizeValueAndDerive){
    TS_Name ts_name = "MyTS";
    bool is_calculated = true;
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("sin", ids["sin"]);
    parser.addToReports("dersin", is_calculated);

    double interval_size = 3;
    size_t order = 1;
    size_t queue_size = 50;
    parser.addToOperations(tag::Discretize(), "DiscretizeValue", interval_size, "Continuous");
    parser.addToOperations(tag::Derive(), "dersin", "sin", order, queue_size);
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, ExcludeAndIntegrateAndExclude){
    TS_Name ts_name = "MyTS";
    bool is_calculated = true;
    parser.defineTimeSeries(ts_name, "Simultaneously");
    
    parser.addToReports("sin" , ids["sin"]);
    parser.addToReports("intsin", is_calculated);
    
    parser.addToOperations(tag::Exclude(), "Relative", 20);
    parser.addToOperations(tag::Integrate(), "intsin", "sin", "Continuous");
    parser.addToOperations(tag::Exclude(), "Absolute", 5);
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, SinConstantSum){
    TS_Name ts_name = "MyTS";
    bool is_calculated = true;
    parser.defineTimeSeries(ts_name, "Simultaneously");
    
    parser.addToObserves("sin" , ids["sin"]);
    parser.addToObserves("constant" , ids["constant"]);
    parser.addToReports("sum", is_calculated);

    parser.addToOperations(tag::Exclude(), "Relative", 10);
    parser.addToOperations(tag::Calculate(), "sum", "sin + constant");

    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, GetAverageCase){
    TS_Name ts_name = "MyTS";
    bool is_calculated = true;
    parser.defineTimeSeries(ts_name, "Simultaneously");
    
    parser.addToObserves("sin", ids["sin"]);
    parser.addToObserves("constant", ids["constant"]);
    parser.addToObserves("random", ids["random"]);
    parser.addToObserves("random2", ids["random2"]);
    parser.addToReports("sum", is_calculated);
    parser.addToReports("avg", is_calculated);
    
    parser.addToOperations(tag::Exclude(), "Relative", 10);
    parser.addToOperations(tag::Calculate(), "sum", "sin + constant + random + random2");
    parser.addToOperations(tag::Calculate(), "avg", "sum/4");
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, IntegrateCompareSqrFuncCase){
    TS_Name ts_name = "MyTS";
    bool is_calculated = true;
    
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToObserves("square", ids["sin"]);
    parser.addToObserves("linear", ids["sin"]);
    parser.addToReports("intsqr", is_calculated);
    parser.addToReports("intlin", is_calculated);
    
    parser.addToOperations(tag::Integrate(), "Continuous");
    parser.addToOperations(tag::Calculate(), "intsqr", "square*3");
    parser.addToOperations(tag::Calculate(), "intlin", "linear*2");
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
    deliverer.createFiles();
}
#endif
