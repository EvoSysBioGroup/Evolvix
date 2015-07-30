//
//  valuelimiter_test.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/28/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_valuelimiter_test_hpp
#define TimeSeries_valuelimiter_test_hpp

TEST_F(LimiterTest, ValueRangeCase){
    size_t numofdatapoints = 30;
    
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    Limits limits({5.5,20.2});
    
    ValueRange value_range(limits);
    
    while(!input.isEmpty()) value_range.update(input.printNext(), output);
    
    EXPECT_LT(limits.min, output.peekNext().value);
    EXPECT_EQ(output.peekNext().value, 6);
    Datapoint datapoint;
    while(1){
        datapoint = output.printNext();
        if(output.isEmpty()) break;
        EXPECT_TRUE(datapoint < output.peekNext());
    }
    EXPECT_EQ(datapoint.value, 20);
    EXPECT_GT(limits.max, datapoint.value);
}

TEST_F(LimiterTest, ValueLimiterCase){
    size_t numofdatapoints = 30;
    
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    Limits limits({5.5,20.2});
    
    ValueLimiter<InterpolatorContinuous> value_limiter(limits);
    
    while(!input.isEmpty()) value_limiter.update(input.printNext(), output);
    
    EXPECT_EQ(limits.min, output.peekNext().value);
    
    Datapoint datapoint;
    
    while(1){
        datapoint = output.printNext();
        if(output.isEmpty()) break;
        EXPECT_TRUE(datapoint < output.peekNext());
    }
    EXPECT_EQ(limits.max, datapoint.value);
}

TEST_F(LimiterTest, ValueFixCase){
    size_t numofdatapoints = 30;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    std::vector<double> fixed_values({5.2, 12.2, 7.2, 8.2, 16.2});
    
    ValueSet value_set;
    TimeQueue timequeue;
    for(auto value : fixed_values){
        value_set.insert(value);
        timequeue.push(value);
    }
    
    ValueFix<InterpolatorContinuous> value_fix(value_set);
    
    while(!input.isEmpty()) value_fix.update(input.printNext(), output);
    
    for(auto& value : value_set){
        EXPECT_TRUE(equalTime(timequeue.top(), output.peekNext()));
        EXPECT_TRUE(equalValue(value, output.printNext()));
        timequeue.pop();
    }
}

TEST_F(LimiterTest, ValueGetterCase){
    size_t numofdatapoints = 30;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    std::vector<double> fixed_values({5.2, 12.2, 7.2, 8.2, 16.2});
    
    ValueSet value_set;
    for(auto value : fixed_values) value_set.insert(value);
    
    auto transfered = input;
    for(auto value : value_set) input.report(Datapoint(value, value));
    
    ValueGetter<InterpolatorContinuous> value_getter(value_set);
    while(!transfered.isEmpty()) value_getter.update(transfered.printNext(), output);
    
    EXPECT_EQ(input.size(), output.size());
    while(!input.isEmpty()) EXPECT_EQ(input.printNext(), output.printNext());
}

#endif
