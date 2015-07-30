//
//  excluder_test.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/7/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_excluder_test_hpp
#define TimeSeries_excluder_test_hpp

TEST(ExcluderTest, AbsoluteCase){
    Absolute absolute(5);
    Datapoint entry(0,1);
    DatapointQueue output;
    
    absolute.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 3;
    entry.time++;
    absolute.update(entry,output);
    EXPECT_TRUE(output.isEmpty());
    
    entry.value = 10;
    entry.time++;
    absolute.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 12;
    entry.time++;
    absolute.update(entry, output);
    EXPECT_TRUE(output.isEmpty());
    absolute.forceUpdate(entry, output);
    EXPECT_EQ(entry, output.printNext());
}

TEST(ExcluderTest, RelativeCase){
    Relative relative(50);
    Datapoint entry(0,10);
    DatapointQueue output;
    
    relative.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 12;
    entry.time++;
    relative.update(entry,output);
    EXPECT_TRUE(output.isEmpty());
    
    entry.value = 15;
    entry.time++;
    relative.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 12;
    entry.time++;
    relative.update(entry, output);
    EXPECT_TRUE(output.isEmpty());
    relative.forceUpdate(entry, output);
    EXPECT_EQ(entry, output.printNext());
}

TEST(ExcluderTest, MagnitudinalCase){
    Magnitudinal magnitudinal(.5);
    Datapoint entry(0,1);
    DatapointQueue output;
    
    magnitudinal.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 3;
    entry.time++;
    magnitudinal.update(entry,output);
    EXPECT_TRUE(output.isEmpty());
    
    entry.value = 10;
    entry.time++;
    magnitudinal.update(entry, output);
    EXPECT_EQ(entry, output.printNext());
    
    entry.value = 12;
    entry.time++;
    magnitudinal.update(entry, output);
    EXPECT_TRUE(output.isEmpty());
    magnitudinal.forceUpdate(entry, output);
    EXPECT_EQ(entry, output.printNext());
}


#endif
