//
//  line.hpp
//  Unified
//
//  Created by Iratxo on 6/9/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_thread_test_hpp
#define TimeSeries_thread_test_hpp

#include <random>
#include <fstream>

class LineTest : public ::testing::Test {
public:
    
    LineTest() :
    distribution(0.0,20){}
    
    virtual void TearDown(){}
    virtual void SetUp(){}
    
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
        while(!output_hub.isEmpty()){
            auto outputline = output_hub.getNextDatapoints();
            Datapoint output_compare = outputline.begin()->second;
            for(auto& output : outputline) EXPECT_EQ(output_compare.time, output.second.time);
        }
    }
};

TEST_F(LineTest, LineFlow){
    size_t numofdatapoints = 10;
	
	auto symbol = memory["One"];
	DatapointQueue input = createSeries(Datapoint(0, 1), numofdatapoints);
	auto source = std::make_shared<MockSource>(symbol, input);
    
    DatapointHub output_hub;
    auto drain = std::make_shared<MockDrain>(output_hub);
    drain_static = drain;
    
    Line_ptr thread = std::make_shared<Line>(std::make_shared<HeadBlock>(symbol, source->getTime()));
    
    thread->addOperation(std::make_shared<OperationBlock<Dummy>>(symbol));
	thread->addOperation(std::make_shared<OperationBlock<Dummy>>(symbol));
	thread->addOperation(std::make_shared<OperationBlock<Dummy>>(symbol));
	thread->addOperation(std::make_shared<TerminalBlock>("MyTS", symbol));

	while (!source->stop()){
		thread->execute();
		source->next();
	}

    compare(input, output_hub[symbol]);
}
/*
TEST_F(LineTest, LinePauseFlow){
    size_t numofdatapoints = 10;
    DatapointHub input_hub;
    input_hub["One"]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub["Two"]   = createSeries(Datapoint(0,1), numofdatapoints);
    input_hub["Three"] = createSeries(Datapoint(0,1), numofdatapoints);
    
    auto source = std::make_shared<MockSourceHub>(input_hub);
    source_static = source;
    
    DatapointHub output_hub;
    auto drain = std::make_shared<MockDrain>(output_hub);
    drain_static = drain;
    
    Line_ptr thread_one   = std::make_shared<Line>(std::make_shared<HeadBlock>("One", 1));
    Line_ptr thread_two   = std::make_shared<Line>(std::make_shared<HeadBlock>("Two", 2));
    Line_ptr thread_three = std::make_shared<Line>(std::make_shared<HeadBlock>("Three", 3));
    
    std::vector<SymbolName> inputs({"One", "Two", "Three"});
    Block_ptr control_block  = std::make_shared<OperationSyncBlock<Absolute, double>>(inputs, 3);
    Line_ptr thread_control = std::make_shared<Line>(control_block);
    
    thread_one->setControl(control_block);
    thread_two->setControl(control_block);
    thread_three->setControl(control_block);
    
    thread_one->addOperation(std::make_shared<TerminalBlock>("MyTS", "One"));
    thread_two->addOperation(std::make_shared<TerminalBlock>("MyTS", "Two"));
    thread_three->addOperation(std::make_shared<TerminalBlock>("MyTS", "Three"));
    
    while(!source->stop()){
        thread_one->execute();
        thread_two->execute();
        thread_three->execute();
        thread_control->execute();
        thread_one->execute();
        thread_two->execute();
        thread_three->execute();
    }
    
    EXPECT_EQ(output_hub["One"].size(), output_hub["Two"].size());
    EXPECT_EQ(output_hub["One"].size(), output_hub["Three"].size());
}

TEST_F(LineTest, BranchFlowReportTwo){
    size_t numofdatapoints = 10;
    
    DatapointQueue input = createSeries(Datapoint(0,1), numofdatapoints);
    auto source = std::make_shared<MockSource>(input);
    source_static = source;
    
    DatapointQueue output_one;
    Block_ptr block_one = std::make_shared<HeadBlock>("One", 1);
    Line_ptr thread_one = std::make_shared<Line>(block_one);
    
    DatapointQueue output_two;
    Block_ptr block_two = std::make_shared<TestBlock>(output_two);
    
    thread_one->setOutput(block_two);
    thread_one->addOperation(std::make_shared<TestBlock>(output_one));
    
    while(!source->stop()) thread_one->execute();
    
    compare(input, output_one);
    compare(input, output_two);
}

TEST_F(LineTest, BranchFlowReportOne){
    size_t numofdatapoints = 10;
    
    DatapointQueue input = createSeries(Datapoint(0,1), numofdatapoints);
    auto source = std::make_shared<MockSource>(input);
    source_static = source;
    
    Line_ptr thread = std::make_shared<Line>(std::make_shared<HeadBlock>("One", 1));
    
    DatapointQueue output_branch;
    Block_ptr branch_block = std::make_shared<TestBlock>(output_branch);
    
    thread->setOutput(branch_block);
    
    while(!source->stop()) thread->execute();
    
    compare(input, output_branch);
}

TEST_F(LineTest, DirectFlow){
    size_t numofdatapoints = 10;
    
    DatapointQueue input = createSeries(Datapoint(0,1), numofdatapoints);
    auto source = std::make_shared<MockSource>(input);
    source_static = source;
    
    DatapointHub output_hub;
    auto drain = std::make_shared<MockDrain>(output_hub);
    drain_static = drain;
    
    Line_ptr thread = std::make_shared<Line>(std::make_shared<HeadBlock>("One", 1));
    thread->addOperation(std::make_shared<TerminalBlock>("MyTS", "One"));
    
    while(!source->stop()) thread->execute();
    
    compare(input, output_hub["One"]);
}

TEST_F(LineTest, AccFlow){
    size_t numofdatapoints = 15;
    
    DatapointQueue input = createSeries(Datapoint(0,1), numofdatapoints);
    auto source = std::make_shared<MockSource>(input);
    source_static = source;
    
    DatapointHub output_hub;
    auto drain = std::make_shared<MockDrain>(output_hub);
    drain_static = drain;
    
    Line_ptr thread = std::make_shared<Line>(std::make_shared<HeadBlock>("One", 1));
    
    thread->addOperation(std::make_shared<OperationBlock<Dummy>>("One"));
    thread->addOperation(std::make_shared<OperationBlock<Accumulator, size_t>>("One", 4));
    thread->addOperation(std::make_shared<OperationBlock<Dummy>>("One"));
    thread->addOperation(std::make_shared<OperationBlock<Accumulator, size_t>>("One", 2));
    thread->addOperation(std::make_shared<OperationBlock<Accumulator, size_t>>("One", 2));
    thread->addOperation(std::make_shared<TerminalBlock>("MyTS", "One"));
    
    while(!source->stop()) thread->execute();
    
    compare(input, output_hub["One"]);
}

TEST_F(LineTest, NoTerminalErrorCase){
    size_t numofdatapoints = 10;
    
    DatapointQueue input = createSeries(Datapoint(0,1), numofdatapoints);
    auto source = std::make_shared<MockSource>(input);
    source_static = source;
    
    Line_ptr thread = std::make_shared<Line>(std::make_shared<HeadBlock>("One", 1));
    while(!source->stop()) thread->execute();
}
*/
#endif
