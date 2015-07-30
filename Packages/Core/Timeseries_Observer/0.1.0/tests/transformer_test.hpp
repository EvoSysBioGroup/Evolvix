//
//  filters_test.h
//  TimeSeries
//
//  Created by Iratxo on 4/23/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_excluders_test_h
#define TimeSeries_excluders_test_h

class TransformerTest : public ::testing::Test{
public:
    
    TransformerTest(){}
    
    virtual void SetUp(){}
    virtual void TearDown(){}
    
    std::default_random_engine generator;
    
    size_t         numofdatapoints;
    DatapointQueue output;
    DatapointQueue input;
    
    DatapointQueue createIncrementalSeries(Datapoint start, size_t number_of_entries){
        std::uniform_real_distribution<double> distribution(0,1);
        DatapointQueue entries;
        for(;entries.size() < number_of_entries; start.time++, start.value++){
            entries.report(start);
        }
        return entries;
    }
    
    DatapointQueue CreateSinoidalSeries(Datapoint start, size_t number_of_entries){
        DatapointQueue entries;
        for(;entries.size() < number_of_entries;){
            entries.report(Datapoint(start.time, sin(start.time)));
            start.time += 10e-2;
        }
        return entries;
    }
    
    DatapointQueue createVariableStepSeries(Datapoint start, size_t number_of_entries) {
        std::uniform_real_distribution<double> distribution(0.0,2);
        DatapointQueue entries;
        //entries.report(start);
        for(;entries.size() < number_of_entries;){
            entries.report(start);
            start.time += distribution(generator);
        }
        return entries;
    }
    
    DatapointQueue createVariableValueSeries(Datapoint start, size_t number_of_entries) {
        std::uniform_real_distribution<double> distribution(-2,2);
        DatapointQueue entries;
        entries.report(start);
        for(;entries.size() < number_of_entries;){
            start.time++;
            start.value += distribution(generator);
            entries.report(start);
        }
        return entries;
    }
    double calcDisNumber(double number){ return (number >= 1) ? number + calcDisNumber(number-1) : 0;}
    double calcLinNumber(double number){ return (number >= 1) ? number + 0.5 + calcLinNumber(number-1) : 0.5;}
};

/*
TEST_F(TransformerTest, FirstOrderDerivativeCase){
    size_t order = 1;
    size_t queue_size = 2;
    Derivative derivative(order, queue_size);

    numofdatapoints = 10;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    auto transfer = input;
    
    while(!transfer.isEmpty()) derivative.update(transfer.printNext(), output);
    
    EXPECT_EQ(input.size() - order, output.size());
    while(!output.isEmpty()){
        auto previous_time = input.printNext().time;
        auto time = previous_time + (input.peekNext().time - previous_time)/2;
        
        EXPECT_EQ(time, output.peekNext().time);
        EXPECT_EQ(1, output.printNext().value);
    }
}


TEST_F(TransformerTest, SecondOrderDerivativeCase){
    size_t order = 4;
    size_t queue_size = 2;
    Derivative derivative(order, queue_size);
    
    numofdatapoints = 100;
    input = CreateSinoidalSeries(Datapoint(0,0), numofdatapoints);
    auto transfer = input;
    
    while(order != 2){
        input.printNext();
        order--;
    }
    
    while(!transfer.isEmpty()) derivative.update(transfer.printNext(), output);
    
    EXPECT_EQ(input.size()-2, output.size());
    while(!output.isEmpty()){
      //  EXPECT_EQ(input.peekNext().time, output.peekNext().time);
       // EXPECT_EQ(input.printNext().value, output.printNext().value);
        EXPECT_EQ(input.printNext().time, output.printNext().time);
    }
}

TEST_F(TransformerTest, ZeroDerivativeCase){
    size_t order = 10;
    size_t queue_size = 2;
    Derivative derivative(order, queue_size);
    
    numofdatapoints = 100;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    auto transfer = input;

    while(!transfer.isEmpty()) derivative.update(transfer.printNext(), output);
    auto cut = order/2;
    
    while(cut != 0){
        input.printNext();
        order--;
    }
    
    EXPECT_EQ(input.size()-order, output.size());
    while(!output.isEmpty()){
        auto previous_time = input.printNext().time;
        auto time = previous_time + (input.peekNext().time - previous_time)/2;
        
        EXPECT_EQ(time, output.peekNext().time);
        EXPECT_EQ(0, output.printNext().value);
    }
}
*/

TEST_F(TransformerTest, IntegralDiscreteCase){
    IntegralDiscrete integral;
    numofdatapoints = 10;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    auto transfer = input;
    
    while(!transfer.isEmpty()){ integral.update(transfer.printNext(), output);}
    EXPECT_EQ(input.size()-1, output.size());
    while(!output.isEmpty()){
        auto output_value = output.printNext().value;
        auto input_value = input.printNext().value;
        if(output_value != 0) EXPECT_EQ(calcDisNumber(input_value), output_value);
    }
}

TEST_F(TransformerTest, IntegralContinuousCase){
    IntegralContinuous integral;
    numofdatapoints = 10;
    input = createIncrementalSeries(Datapoint(0,0), numofdatapoints);
    auto transfer = input;
    
    while(!transfer.isEmpty()){ integral.update(transfer.printNext(), output);}
    EXPECT_EQ(input.size()-1, output.size());
    while(!output.isEmpty()){
        auto output_value = output.printNext().value;
        auto input_value = input.printNext().value;
        if(output_value != 0) EXPECT_EQ(calcLinNumber(input_value), output_value);
    }
}
#endif
