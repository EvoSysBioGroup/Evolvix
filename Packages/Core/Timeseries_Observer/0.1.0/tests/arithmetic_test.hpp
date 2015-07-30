//
//  arithmetic_test.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/7/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_arithmetic_test_hpp
#define TimeSeries_arithmetic_test_hpp

class ArithmeticTest : public ::testing::Test {
public:
    
    ArithmeticTest():
    distribution(0.0,20){}
    
    virtual void SetUp(){
        numofdatapoints = 10;
        input_hub[memory["One"]]   = createSeries(Datapoint(0,1), numofdatapoints);
        input_hub[memory["Two"]]   = createSeries(Datapoint(0,1), numofdatapoints);
        input_hub[memory["Three"]] = createSeries(Datapoint(0,1), numofdatapoints);
    }
    virtual void TearDown(){}
    
    std::default_random_engine generator;
    std::uniform_real_distribution<double> distribution;
    
    DatapointQueue createSeries(Datapoint start, size_t number_of_entries) {
        DatapointQueue entries;
        for(;entries.size() < number_of_entries; start.time++){
            start.value = distribution(generator);
            entries.report(start);
        }
        return entries;
    }
    
    void compare(DatapointQueue input, DatapointQueue output){
        EXPECT_EQ(input.size(), output.size());
        while(!input.isEmpty() && !output.isEmpty()){
            EXPECT_EQ(input.printNext(), output.printNext());
        }
    }
    size_t numofdatapoints;
    mu::Parser muexpression;
    DatapointHub input_hub;
};

TEST_F(ArithmeticTest, ArithmeticBasic){
    DatapointHub transfered = input_hub;
    DatapointQueue output;
    DatapointQueue expected;
    
    muexpression.SetExpr("One + Two + Three");
    
    Arithmetic arithmetic(muexpression);

    while(!transfered.isEmpty()){
        Datapoint a   = transfered[memory["One"]].printNext();
        Datapoint b   = transfered[memory["Two"]].printNext();
        Datapoint c   = transfered[memory["Three"]].printNext();
        Datapoint tot = a;
        
        tot.value = a.value + b.value + c.value;
        expected.report(tot);
    }
    
    while(!input_hub.isEmpty()){
        MappedDatapoints symbol_map(input_hub.getNextDatapoints());
        arithmetic.update(symbol_map, output);
    }
    compare(expected, output);
}
#endif
