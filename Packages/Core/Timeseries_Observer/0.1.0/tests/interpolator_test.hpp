//
//  interpolator_test.h
//  TimeSeries
//
//  Created by Iratxo on 4/23/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_interpolator_test_h
#define TimeSeries_interpolator_test_h

#include "gtest/gtest.h"

TEST(InterpolatorContinuousTest, Gets){
    InterpolatorContinuous interpolator;
    Datapoint entry1(0,1);
    
    interpolator.setInput(entry1);
    EXPECT_EQ(entry1, interpolator.getCurrent());
    
    Datapoint entry2(1,2);
    interpolator.setInput(entry2);
    EXPECT_EQ(entry2, interpolator.getCurrent());
    EXPECT_EQ(entry1, interpolator.getPrevious());
}

TEST(InterpolatorContinuousTest, NormalCases){
    InterpolatorContinuous interpolator;
    Datapoint entry1(0,5);
    Datapoint entry2(1,6);
    interpolator.setInput(entry1);
    interpolator.setInput(entry2);
    
    EXPECT_EQ(0.5, interpolator.interpolateTime(5.5));
    EXPECT_EQ(5.5, interpolator.interpolateValue(0.5));
    
}

TEST(InterpolatorContinuousTest, EdgeCases){
    InterpolatorContinuous interpolator;
    Datapoint entry1(0,5);
    Datapoint entry2(1,6);
    interpolator.setInput(entry1);
    interpolator.setInput(entry2);
    
    EXPECT_EQ(0, interpolator.interpolateTime(5));
    EXPECT_EQ(5, interpolator.interpolateValue(0));
    
    EXPECT_EQ(1, interpolator.interpolateTime(6));
    EXPECT_EQ(6, interpolator.interpolateValue(1));
}

TEST(InterpolatorContinuousTest, ErrorCases){
    InterpolatorContinuous interpolator;
    Datapoint entry1(0,5);
    Datapoint entry2(1,6);
    interpolator.setInput(entry1);
    interpolator.setInput(entry2);
    
    EXPECT_EQ(4, interpolator.interpolateTime(9));
    EXPECT_EQ(7, interpolator.interpolateValue(2));
}
#endif
