//
//  nodetypes.hpp
//  Unified
//
//  Created by Iratxo on 6/12/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_blocks_test_hpp
#define TimeSeries_blocks_test_hpp

class BlockTest : public ::testing::Test {
public:
    
    BlockTest():
    block(nullptr),
    distribution(0.0,20){}
    
    Block_ptr block;
    
    virtual void SetUp(){}
    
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
    void compare(DatapointHub output_hub){
        EXPECT_TRUE(!output_hub.isEmpty());
        while(!output_hub.isEmpty()){
            auto outputline = output_hub.getNextDatapoints();
            Datapoint output_compare = outputline.begin()->second;
            for(auto& output : outputline) EXPECT_EQ(output_compare.time, output.second.time);
        }
    }
    
};

TEST_F(BlockTest, HeadBlock){
    size_t numofdatapoints = 10;
    auto symbol = memory["One"];
    
    DatapointQueue input  = createSeries(Datapoint(0,1), numofdatapoints);
    DatapointQueue output;
    auto source = std::make_shared<MockSource>(symbol, input);
    
    block = std::make_shared<HeadBlock>(symbol, source->getTime());
    block->blocks.push_back(std::make_shared<TestBlock>(output));
    
    while(!source->stop()){
        block->evaluate();
		source->next();
    }
    compare(input, output);
}

TEST_F(BlockTest, TerminalBlock){
    size_t numofdatapoints = 10;
    auto symbol = memory["One"];
    DatapointQueue input  = createSeries(Datapoint(0,1), numofdatapoints);
    DatapointQueue output;
    
    DatapointQueue transfered = input;
    DatapointHub output_hub;
    auto drain = std::make_shared<MockDrain>(output_hub);
    drain_static = drain;
    
    block = std::make_shared<TerminalBlock>("MyTS", symbol);
    
    while(!transfered.isEmpty()){
        block->apply(symbol, transfered.printNext());
        block->evaluate();
    }
    compare(input, output_hub[symbol]);
}

TEST_F(BlockTest, OperationBlock){
    size_t numofdatapoints = 10;
    auto symbol = memory["One"];
    
    DatapointQueue input      = createSeries(Datapoint(0,1), numofdatapoints);
    DatapointQueue transfered = input;
    DatapointQueue output;
    
    block = std::make_shared<OperationBlock<Dummy>>(symbol);
    block->blocks.push_back(std::make_shared<TestBlock>(output));
    
    while(!transfered.isEmpty()){
        block->apply(symbol, transfered.printNext());
        block->evaluate();
    }
    compare(input, output);
}

TEST_F(BlockTest, AccBlock){
    size_t numofdatapoints = 12;
    auto symbol = memory["One"];
    
    DatapointQueue input      = createSeries(Datapoint(0,1), numofdatapoints);
    DatapointQueue transfered = input;
    DatapointQueue output;
    
    block = std::make_shared<OperationBlock<Accumulator, size_t>>(symbol, 2);
    block->blocks.push_back(std::make_shared<TestBlock>(output));
    
    while(!transfered.isEmpty()){
        block->apply(symbol, transfered.printNext());
        block->evaluate();
    }
    compare(input, output);
}

TEST_F(BlockTest, OperationMultiInputBlock){
    size_t numofdatapoints = 10;
    DatapointHub input_hub;
    auto One   = memory["One"];
    auto Two   = memory["Two"];
    auto Three = memory["Three"];
    
    input_hub[One]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Two]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Three] = createSeries(Datapoint(0,1), numofdatapoints);
    
    DatapointHub transfered = input_hub;
    DatapointQueue output;
    DatapointQueue expected;
    
    
    block = std::make_shared<OperationMultiInputBlock<Dummy>>(memory["Output"], input_hub.size());
    block->blocks.push_back(std::make_shared<TestBlock>(output));
    
    while(!transfered.isEmpty()){
        Datapoint a   = transfered[One].printNext();
        Datapoint b   = transfered[Two].printNext();
        Datapoint c   = transfered[Three].printNext();
        Datapoint tot = a;
        
        tot.value = a.value + b.value + c.value;
        expected.report(tot);
        
        block->apply(One,a);
        block->apply(Two, b);
        block->apply(Three, c);
        
        block->evaluate();
    }
    compare(expected, output);
}

TEST_F(BlockTest, OperationSyncBlockAllPass){
    size_t numofdatapoints = 10;
    DatapointHub input_hub;
    auto One   = memory["One"];
    auto Two   = memory["Two"];
    auto Three = memory["Three"];
    
    input_hub[One]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Two]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Three] = createSeries(Datapoint(0,1), numofdatapoints);
    
    DatapointHub transfered = input_hub;
    DatapointHub output_hub;
    std::vector<Symbol_ptr> input_names({One, Two, Three});
    
    block = std::make_shared<OperationSyncBlock<Dummy>>(input_names);
    
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[One]));
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[Two]));
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[Three]));
    
    while(!transfered.isEmpty()){
        block->apply(One, transfered[One].printNext());
        block->apply(Two, transfered[Two].printNext());
        block->apply(Three, transfered[Three].printNext());
        
        block->evaluate();
    }
    for(auto& input : input_hub) compare(input.second, output_hub[input.first]);
}

TEST_F(BlockTest, OperationSyncBlockSomeFail){
    size_t numofdatapoints = 10;
    DatapointHub input_hub;
    auto One   = memory["One"];
    auto Two   = memory["Two"];
    auto Three = memory["Three"];
    
    input_hub[One]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Two]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub[Three] = createSeries(Datapoint(0,1), numofdatapoints);
    
    DatapointHub output_hub;
    std::vector<Symbol_ptr> input_names({One, Two, Three});
    
    block = std::make_shared<OperationSyncBlock<FirstOrderPredictor<Absolute>, double>>(input_names, 6.0);
    
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[One]));
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[Two]));
    block->blocks.push_back(std::make_shared<TestBlock>(output_hub[Three]));
    
    while(!input_hub.isEmpty()){
        block->apply(One, input_hub[One].printNext());
        block->apply(Two, input_hub[Two].printNext());
        block->apply(Three, input_hub[Three].printNext());
        
        block->evaluate();
    }
    compare(output_hub);
}

#endif
