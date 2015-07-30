//
//  separatelines.h
//  Unified
//
//  Created by Iratxo on 6/12/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Unified_separatelines_h
#define Unified_separatelines_h

class QueryTest : public ::testing::Test {
public:
    
    QueryTest() :
    distribution(0.0,20),
    process("MyTS"){}
    
    std::uniform_real_distribution<double> distribution;
    std::default_random_engine generator;
    
    Query process;
    size_t  numofdatapoints;
    
    std::shared_ptr<MockSourceHub> source;
    std::shared_ptr<MockDrain>     drain;
    
    DatapointHub input_hub;
    DatapointHub output_hub;
    
    std::vector<Symbol> ids;
    virtual void SetUp(){
        numofdatapoints = 10;
        SymbolID id = 1;
        ids.emplace_back("One", id);
        ids.emplace_back("Two", ++id);
        ids.emplace_back("Three", ++id);
        
        input_hub["One"]   = createSeries(Datapoint(0,1), numofdatapoints);
        input_hub["Two"]   = createSeries(Datapoint(0,1), numofdatapoints);
        input_hub["Three"] = createSeries(Datapoint(0,1), numofdatapoints);
        
        source = std::make_shared<MockSourceHub>(input_hub);
        drain = std::make_shared<MockDrain>(output_hub);
        
        source_static = source;
        drain_static = drain;
    }
    
    virtual void TearDown(){}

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
    void compareTime(DatapointQueue input, DatapointQueue output){
        EXPECT_EQ(input.size(), output.size());
        while(!input.isEmpty() && !output.isEmpty()){
            EXPECT_EQ(input.printNext().time, output.printNext().time);
        }
    }
};

TEST_F(QueryTest, ThreetoThreeProcess){

    process.insertHead(ids);
    process.insertTail({"One", "Two", "Three"});
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["One"], output_hub["One"]);
    compare(input_hub["Two"], output_hub["Two"]);
    compare(input_hub["Three"], output_hub["Three"]);
    
}

TEST_F(QueryTest, TwoInputOneOutputProcess){
    
    process.insertHead(ids);
    process.insertTail({"One"});
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["One"], output_hub["One"]);
    
    EXPECT_NE(input_hub["Two"].size(), output_hub["Two"].size());
    EXPECT_NE(input_hub["Three"].size(), output_hub["Three"].size());
}

TEST_F(QueryTest, OperationBranchProcess){
    
    process.insertHead(ids);
    OutputName output = "Four";
    InputName  input  = "One";
    process.insertOperation<IntegralDiscrete>(output, input);
    process.insertTail({"One", "Two", "Three", "Four"});
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["One"], output_hub["One"]);
    compare(input_hub["Two"], output_hub["Two"]);
    compare(input_hub["Three"], output_hub["Three"]);
    
    EXPECT_EQ(input_hub["One"].size()-1, output_hub["Four"].size());
}

TEST_F(QueryTest, OperationSubstituteProcess){
    
    process.insertHead(ids);
    OutputName output = "One";
    process.insertOperation<IntegralDiscrete>(output);
    process.insertTail({"One", "Two", "Three"});
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["Two"], output_hub["Two"]);
    compare(input_hub["Three"], output_hub["Three"]);
    
    EXPECT_EQ(input_hub["One"].size()-1, output_hub["One"].size());
}

TEST_F(QueryTest, FourtoTwoOperationBranchProcess){
    
    process.insertHead(ids);
    OutputName output = "Four";
    InputName  input  = "One";
    process.insertOperation<IntegralDiscrete>(output, input);
    process.insertTail({"One", "Four"});
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["One"], output_hub["One"]);
    
    EXPECT_EQ(input_hub["One"].size()-1, output_hub["Four"].size());
}

TEST_F(QueryTest, ThreetoFourMultiInputBranchProcess){
    DatapointHub transfered = input_hub;
    OutputName output = "Four";
    
    std::vector<InputName> input_names;
    mu::Parser muexpression;
    muexpression.SetExpr("One + Two + Three");
    mu::varmap_type used_variables = muexpression.GetUsedVar();
    for(auto& used_var : used_variables){input_names.push_back(used_var.first);}
    
    process.insertHead(ids);
    process.insertMultiInputOperation<Arithmetic>(output, input_names, muexpression);
    process.insertTail({"One", "Two", "Three", "Four"});
    
    DatapointQueue sum;
    while(!transfered.isEmpty()){
        Datapoint a   = transfered["One"].printNext();
        Datapoint b   = transfered["Two"].printNext();
        Datapoint c   = transfered["Three"].printNext();
        Datapoint tot = a;
        
        tot.value = a.value + b.value + c.value;
        sum.report(tot);
    }
    
    while(!source->stop()) process.execute();
    
    compare(input_hub["One"], output_hub["One"]);
    compare(input_hub["Two"], output_hub["Two"]);
    compare(input_hub["Three"], output_hub["Three"]);
    compare(sum, output_hub["Four"]);
}

TEST_F(QueryTest, SyncBasicProcess){

    process.insertHead(ids);
    process.insertSyncOperation<Absolute>(9);
    process.insertTail({"One", "Two", "Three"});
    
    while(!source->stop()) process.execute();
    
    EXPECT_EQ(output_hub["One"].size(), output_hub["Two"].size());
    EXPECT_EQ(output_hub["One"].size(), output_hub["Three"].size());

    compareTime(output_hub["One"], output_hub["Two"]);
    compareTime(output_hub["One"], output_hub["Three"]);
}

TEST_F(QueryTest, MultiSyncProcess){
    
    process.insertHead(ids);
    process.insertSyncOperation<Absolute>(9);
    process.insertAllOperation<IntegralContinuous>();
    process.insertSyncOperation<Relative>(80);
    process.insertTail({"One", "Two", "Three"});
    
    while(!source->stop()) process.execute();
    
    EXPECT_EQ(output_hub["One"].size(), output_hub["Two"].size());
    EXPECT_EQ(output_hub["One"].size(), output_hub["Three"].size());
    
    compareTime(output_hub["One"], output_hub["Two"]);
    compareTime(output_hub["One"], output_hub["Three"]);
}

TEST_F(QueryTest, AllOperationProcess){
    
    process.insertHead(ids);
    process.insertAllOperation<Absolute>(9);
    process.insertTail({"One", "Two", "Three"});
    
    while(!source->stop()) process.execute();
    
    EXPECT_LT(output_hub["One"].size(), input_hub["One"].size());
    EXPECT_LT(output_hub["Two"].size(), input_hub["Two"].size());
    EXPECT_LT(output_hub["Three"].size(), input_hub["Three"].size());
}

#endif
