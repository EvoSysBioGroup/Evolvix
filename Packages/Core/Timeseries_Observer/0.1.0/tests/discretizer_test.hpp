//
//  discretizer_tests.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/28/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_discretizer_test_hpp
#define TimeSeries_discretizer_test_hpp

class DiscretizerTest : public ::testing::Test {
public:
    DiscretizerTest(){}
    
    std::default_random_engine generator;
    
    DatapointQueue createVariableStepSeries(Datapoint start, double time_stop) {
        std::uniform_real_distribution<double> distribution(0.0,2);
        DatapointQueue entries;
        entries.report(start);
        while(start.time <= time_stop){
            start.time += distribution(generator);
            entries.report(start);
        }
        return entries;
    }

    DatapointQueue createVariableValueSeries(Datapoint start, double time_stop) {
        std::uniform_real_distribution<double> distribution(-2,2);
        
        DatapointQueue entries;
        entries.report(start);
        while(start.time <= time_stop){
            start.time++;
            start.value += distribution(generator);
            entries.report(start);
        }
        return entries;
    }
    
    DatapointQueue output;
    DatapointQueue input;
};

TEST_F(DiscretizerTest, TimeDiscretizerCase){
    double time_stop = 30;
    double interval_size = 1;
    
    input = createVariableStepSeries(Datapoint(0,5), time_stop);
    TimeDiscretizer<InterpolatorContinuous> time_discretizer(interval_size);
    
    while(!input.isEmpty()) time_discretizer.update(input.printNext(), output);
    double time = 0;
    
    EXPECT_EQ(time_stop+1 , output.size());
    while(time <= time_stop){
        EXPECT_EQ(time , output.printNext().time);
        time++;
    }
}

TEST_F(DiscretizerTest, ValueDiscretizerCase){
    double time_stop = 30;
    double interval_size = 1;
    
    input = createVariableValueSeries(Datapoint(0,0), time_stop);
    ValueDiscretizer<InterpolatorContinuous> value_discretizer(interval_size);

    while(!input.isEmpty()) value_discretizer.update(input.printNext(), output);
    
    while(1){
        auto current = output.printNext();
        if(output.isEmpty()) break;
        EXPECT_TRUE(fabs(current.value - output.peekNext().value) == 1);
        EXPECT_LT(current.time , output.peekNext().time);
    }
}

#endif
