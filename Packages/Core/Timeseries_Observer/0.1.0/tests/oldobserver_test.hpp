//
//  oldobserver_test.h
//  TimeSeries
//
//  Created by Iratxo on 9/5/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_oldobserver_test_h
#define TimeSeries_oldobserver_test_h

class ObserverTest : public ::testing::Test {
public:
    
    virtual void TearDown(){}
    
    virtual void SetUp(){
        TS.setSourceClass(simulator);
        TS.setDrainClass(deliverer);
        
        ids["constant"] = 0;
        ids["linear"]   = 1;
        ids["square"]   = 2;
        ids["sin"]      = 3;
        ids["exp"]      = 4;
        ids["random"]   = 5;
        ids["random2"]  = 6;
    }
    
    std::default_random_engine generator;
    std::uniform_real_distribution<double> distribution;
    
    std::map<std::string, SymbolID> ids;
    Deliverer deliverer;
    Simulator simulator;
    TimeSeriesObserver::Observer TS;
    cpp_ts::CppInstructionParser parser;
};

TEST_F(ObserverTest, OldTSDefaultCase){
    TS_Name ts_name = "MyTS";
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("linear", ids["linear"]);
    parser.addToReports("square", ids["square"]);
    parser.addToReports("sin", ids["sin"]);
    parser.addToReports("exp", ids["exp"]);
    parser.addToReports("random", ids["random"]);
    parser.addToReports("random2", ids["random2"]);
    
    parser.addToOperations(tag::Exclude(), "Magnitudinal", 0.05);
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, OldTSDynamicFluxCase){
    TS_Name ts_name = "MyTS";
    size_t order = 1;
    size_t queue_size = 2;
    
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("linear", ids["linear"]);
    parser.addToReports("square", ids["square"]);
    parser.addToReports("sin", ids["sin"]);
    parser.addToReports("exp", ids["exp"]);
    parser.addToReports("random", ids["random"]);
    parser.addToReports("random2", ids["random2"]);
    
    parser.addToOperations(tag::Exclude(), "Magnitudinal", 0.05);
    parser.addToOperations(tag::Derive(), order, queue_size);
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

TEST_F(ObserverTest, OldTSStochFluxCase){
    TS_Name ts_name = "MyTS";
    double interval_size = .05;
    size_t order = 1;
    size_t queue_size = 50;
    
    parser.defineTimeSeries(ts_name, "Separately");
    
    parser.addToReports("constant", ids["constant"]);
    parser.addToReports("linear", ids["linear"]);
    parser.addToReports("square", ids["square"]);
    parser.addToReports("sin", ids["sin"]);
    parser.addToReports("exp", ids["exp"]);
    parser.addToReports("random", ids["random"]);
    parser.addToReports("random2", ids["random2"]);
    
    parser.addToOperations(tag::Discretize(), "DiscretizeTime", interval_size, "Continuous");
    parser.addToOperations(tag::Derive(), order, queue_size);
    
    auto instruction = parser.getInstruction();
    
    TS.insertInstruction(instruction);
    
    while(simulator.time <= 100){
        TS.report();
        simulator.next();
    }
}

#endif
