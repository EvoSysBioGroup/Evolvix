#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <time_series_storage/redis_ts_means_dataset.hpp>

using namespace evolvix;

class RedisMeansDatasetTests : public ::testing::Test {
public:
    RedisMeansDatasetTests() : Dataset_ptr(new Redis_TS_Means_Dataset) {}

    virtual ~RedisMeansDatasetTests() {}

    virtual void SetUp() {
		//Dataset_ptr->clear();
	}

	virtual void TearDown() {
		//Dataset_ptr->clear();
	}

protected:
    const std::unique_ptr<TS_Dataset> Dataset_ptr;
	const std::string Quest_ID = "quest0";
};

/*
TEST_F(RedisMeansDatasetTests, Speed) {
 
    for(size_t i = 0; i < 10000; ++i) {
        Dataset_ptr->Add_Data(Quest_ID, "X", 0.0000001, i);
        Dataset_ptr->New_TS();
    }
}*/


//Add_Data tests

TEST_F(RedisMeansDatasetTests, DISABLED_AddDataInvalidData) {
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", -1, 5), MLMCExcept);
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "", 10, 1), MLMCExcept);
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", 0, -1), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_AddDataInvalidTimeAfterNewTSCalled) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    Dataset_ptr->New_TS();
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_AddDataForgotToCallNewTS) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", 0, 1), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_AddDataTooFewTimes) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    Dataset_ptr->Add_Data(Quest_ID, "Y", 1, 0);
    
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 10);
    EXPECT_THROW(Dataset_ptr->New_TS(), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_AddDataRepeatedTimes) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", 0, 1), MLMCExcept);
}


//general Data_Proxy tests

TEST_F(RedisMeansDatasetTests, DISABLED_DataProxyDefaultConstructor) {
    EXPECT_THROW(Redis_Data_Proxy<double> Proxy, MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_DataProxyNullReply) {
    Redis_Data_Proxy<double> Proxy(nullptr);
    EXPECT_THROW(Proxy.Size(), MLMCExcept);
    EXPECT_THROW(Proxy[0], MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_DataProxyBracketOperatorOutOfBounds) {
    //time = 1, amount=0
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    
    const Data_Proxy<double>* Data_Proxy_ptr = Dataset_ptr->Get_Times(Quest_ID, "X", 0);
    EXPECT_THROW((*Data_Proxy_ptr)[1], MLMCExcept);
    
    delete Data_Proxy_ptr;
}


//Get_Times tests

TEST_F(RedisMeansDatasetTests, DISABLED_GetTimesBeforeDataAdded) {
    EXPECT_THROW(Dataset_ptr->Get_Times(Quest_ID, "X", 0), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_GetTimesWhenTSIDTooLarge) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    EXPECT_THROW(Dataset_ptr->Get_Times(Quest_ID, "X", 1), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_GetTimesForMultipleTSIDs) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    Dataset_ptr->Add_Data(Quest_ID, "X", 2, 1);
    
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 10);
    Dataset_ptr->Add_Data(Quest_ID, "X", 2, 20);
    
    const auto Times_Proxy_ptr_0 = Dataset_ptr->Get_Times(Quest_ID, "X", 0);
    const auto Times_Proxy_ptr_1 = Dataset_ptr->Get_Times(Quest_ID, "X", 1);
    
    std::vector<double> Times_0;
    std::vector<double> Times_1;
    
    for(const auto Time : *Times_Proxy_ptr_0) {
        Times_0.push_back(Time);
    }
    
    for(const auto Time : *Times_Proxy_ptr_1) {
        Times_1.push_back(Time);
    }
    
    EXPECT_THAT(Times_0, ::testing::UnorderedElementsAre(1, 2));
    EXPECT_THAT(Times_1, ::testing::UnorderedElementsAre(1, 2));
}


//Get_Amounts tests

TEST_F(RedisMeansDatasetTests, DISABLED_GetAmountsBeforeDataAdded) {
    EXPECT_THROW(Dataset_ptr->Get_Amounts_At_Time(Quest_ID, "X", 0), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_GetAmountsForWrongTime) {
    //time = 1, amount=0
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    EXPECT_THROW(Dataset_ptr->Get_Amounts_At_Time(Quest_ID, "X", 2), MLMCExcept);
}

TEST_F(RedisMeansDatasetTests, DISABLED_GetAmounts) {
    //time = 0, amount=2
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 1);
    
    //time = 0, amount=2
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 2);
    
    //time = 0, amount=3
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 3);
    
    const Data_Proxy<double>* Amounts_Data_ptr
    = Dataset_ptr->Get_Amounts_At_Time(Quest_ID, "X", 0);
    
    std::vector<double> Returned_Amounts;
    for(double Time : *Amounts_Data_ptr) {
        Returned_Amounts.push_back(Time);
    }
    
    EXPECT_THAT(Returned_Amounts, ::testing::ElementsAre(1, 2, 3));
    
    delete Amounts_Data_ptr;
}


//Get_Part_Names tests

TEST_F(RedisMeansDatasetTests, DISABLED_GetPartNames) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    Dataset_ptr->Add_Data(Quest_ID, "Y", 0, 0);
    Dataset_ptr->Add_Data(Quest_ID, "Z", 0, 0);
    
    const Data_Proxy<std::string>* Names_Data_ptr
        = Dataset_ptr->Get_Part_Names(Quest_ID);
    
    std::vector<std::string> Returned_Names;
    for(std::string Name : *Names_Data_ptr) {
        Returned_Names.push_back(Name);
    }
    
    EXPECT_THAT(Returned_Names, ::testing::UnorderedElementsAre("X", "Y", "Z"));
    
    delete Names_Data_ptr;
}