//
//  limiters.hpp
//  Unified
//
//  Created by Iratxo on 6/12/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Unified_timelimiter_test_hpp
#define Unified_timelimiter_test_hpp

class LimiterTest : public ::testing::Test {
public:
    LimiterTest():
    distribution(0.0,20){}

    std::default_random_engine generator;
    std::uniform_real_distribution<double> distribution;
    
    DatapointQueue createIncrementalSeries(Datapoint start, size_t number_of_entries){
        DatapointQueue entries;
        for(;entries.size() < number_of_entries; start.time++, start.value++){
            entries.report(start);
        }
        return entries;
    }
    
    DatapointQueue CreateSinoidalSeries(double start_time,  double stop_time){
        DatapointQueue entries;
        while(start_time <= stop_time){
            start_time += 10e-2;
            entries.report(Datapoint(start_time, sin(start_time)));
        }
        return entries;
    }
    
    DatapointQueue output;
    DatapointQueue input;
};


TEST_F(LimiterTest, TimeRangeCase){
    size_t numofdatapoints = 30;
    
    input = createIncrementalSeries(Datapoint(0,1), numofdatapoints);
    Limits limits({5.5,20.2});
    
    TimeRange time_range(limits);
    
    while(!input.isEmpty()) time_range.update(input.printNext(), output);
    
    EXPECT_LT(limits.min, output.peekNext().time);
    EXPECT_EQ(output.peekNext().time, 6);
    Datapoint datapoint;
    while(1){
        datapoint = output.printNext();
        if(output.isEmpty()) break;
        EXPECT_TRUE(datapoint < output.peekNext());
    }
    EXPECT_EQ(datapoint.time, 20);
    EXPECT_GT(limits.max, datapoint.time);
}

TEST_F(LimiterTest, TimeLimiterCase){
    size_t numofdatapoints = 30;
    
    input = createIncrementalSeries(Datapoint(0,1), numofdatapoints);
    Limits limits({5.5,20.2});
    
    TimeLimiter<InterpolatorContinuous> time_limiter(limits);
    
    while(!input.isEmpty()) time_limiter.update(input.printNext(), output);
    
    EXPECT_EQ(limits.min, output.peekNext().time);
    
    Datapoint datapoint;
    
    while(1){
        datapoint = output.printNext();
        if(output.isEmpty()) break;
        EXPECT_TRUE(datapoint < output.peekNext());
    }
    EXPECT_EQ(limits.max, datapoint.time);
}

TEST_F(LimiterTest, TimeFixCase){
    std::vector<double> fixed_times({5, 12, 7, 8, 16});
    std::vector<double> values({sin(5), sin(7), sin(8), sin(12), sin(16)});
    input = CreateSinoidalSeries(0, 150);
    
    TimeQueue timequeue;
    for(auto time : fixed_times) timequeue.push(time);

    TimeFix<InterpolatorContinuous> time_fix(timequeue);
    
    while(!input.isEmpty()) time_fix.update(input.printNext(), output);
    
    for(int i = 0; i < fixed_times.size(); i++){
        EXPECT_TRUE(equalTime(timequeue.top(), output.peekNext()));
        EXPECT_TRUE(equalValue(values[i], output.printNext()));
        
        timequeue.pop();
    }
}

TEST_F(LimiterTest, TimeGetterCase){
    std::vector<double> fixed_times({5.2, 12.1, 7.3, 8.2, 16.5});
    std::vector<double> values({sin(5.2), sin(7.3), sin(8.2), sin(12.1), sin(16.5)});
    input = CreateSinoidalSeries(0, 150);
    
    TimeQueue timequeue;
    for(auto time : fixed_times) timequeue.push(time);
    
    TimeGetter<InterpolatorContinuous> time_getter(timequeue);

    auto transfered = input;
    for(auto value : values){
        input.report(Datapoint(timequeue.top(), value));
        timequeue.pop();
    }
    
    while(!transfered.isEmpty()) time_getter.update(transfered.printNext(), output);
    
    EXPECT_EQ(input.size(), output.size());
    while(!input.isEmpty()) EXPECT_EQ(input.printNext(), output.printNext());
}

#endif
