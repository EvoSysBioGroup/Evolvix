#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <time_series_storage/redis_ts_plots_dataset.hpp>

using namespace evolvix;

class RedisPlotsDatasetTests : public ::testing::Test {
public:
    RedisPlotsDatasetTests() : Dataset_ptr(new Redis_TS_Plots_Dataset) {}

    virtual ~RedisPlotsDatasetTests() {}

    virtual void SetUp() {
        Dataset_ptr->clear();
    }
    
    virtual void TearDown() {
        Dataset_ptr->clear();
    }

protected:
    const std::shared_ptr<TS_Dataset> Dataset_ptr;
    
	const std::string Quest_ID = "quest0";
};

//Add_Data tests

TEST_F(RedisPlotsDatasetTests, DISABLED_AddDataForgotToCallNewTS) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    EXPECT_THROW(Dataset_ptr->Add_Data(Quest_ID, "X", 0, 1), MLMCExcept);
}

//Get_Times tests

TEST_F(RedisPlotsDatasetTests, DISABLED_GetTimesBeforeDataAdded) {
    EXPECT_THROW(Dataset_ptr->Get_Times(Quest_ID, "X", 0), MLMCExcept);
}

TEST_F(RedisPlotsDatasetTests, DISABLED_GetTimesWhenTSIDTooLarge) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    EXPECT_THROW(Dataset_ptr->Get_Times(Quest_ID, "X", 1), MLMCExcept);
}

TEST_F(RedisPlotsDatasetTests, DISABLED_GetTimesForMultipleTSIDs) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    Dataset_ptr->Add_Data(Quest_ID, "X", 2, 1);
    
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 3, 10);
    Dataset_ptr->Add_Data(Quest_ID, "X", 4, 20);
    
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
    EXPECT_THAT(Times_1, ::testing::UnorderedElementsAre(3, 4));
}

//Get_Amounts tests

TEST_F(RedisPlotsDatasetTests, DISABLED_GetAmountsBeforeDataAdded) {
    EXPECT_THROW(Dataset_ptr->Get_Amounts_For_TS(Quest_ID, "X", 0), MLMCExcept);
}

TEST_F(RedisPlotsDatasetTests, DISABLED_GetAmountsForWrongTSID) {
    //time = 1, amount=0
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 0);
    EXPECT_THROW(Dataset_ptr->Get_Amounts_For_TS(Quest_ID, "X", 1), MLMCExcept);
}

TEST_F(RedisPlotsDatasetTests, DISABLED_GetAmounts) {
    //time, amount
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 10);
    Dataset_ptr->Add_Data(Quest_ID, "X", 1, 11);
    Dataset_ptr->Add_Data(Quest_ID, "X", 2, 12);
    
    const Data_Proxy<double>* Amounts_Data_ptr
    = Dataset_ptr->Get_Amounts_For_TS(Quest_ID, "X", 0);
    
    std::vector<double> Returned_Amounts;
    for(const double Time : *Amounts_Data_ptr) {
        Returned_Amounts.push_back(Time);
    }
    
    EXPECT_THAT(Returned_Amounts, ::testing::ElementsAre(10, 11, 12));
    
    delete Amounts_Data_ptr;
}

//Get_Part_Names tests

TEST_F(RedisPlotsDatasetTests, DISABLED_GetPartNames) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    Dataset_ptr->Add_Data(Quest_ID, "Y", 0, 0);
    Dataset_ptr->Add_Data(Quest_ID, "Z", 0, 0);
    
    const Data_Proxy<std::string>* Names_Data_ptr
        = Dataset_ptr->Get_Part_Names(Quest_ID);
    
    std::vector<std::string> Returned_Names;
    for(const std::string& Name : *Names_Data_ptr) {
        Returned_Names.push_back(Name);
    }
    
    EXPECT_THAT(Returned_Names, ::testing::UnorderedElementsAre("X", "Y", "Z"));
    
    delete Names_Data_ptr;
}


//Get TS_IDs
TEST_F(RedisPlotsDatasetTests, DISABLED_GetTSIDs) {
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    Dataset_ptr->New_TS();
    Dataset_ptr->Add_Data(Quest_ID, "X", 0, 0);
    
    const Data_Proxy<size_t>* TS_IDs_Data_ptr
        = Dataset_ptr->Get_Max_TS_ID();
    
    std::vector<size_t> Returned_IDs;
    for(const size_t ID : *TS_IDs_Data_ptr) {
        Returned_IDs.push_back(ID);
    }
    
    EXPECT_THAT(Returned_IDs, ::testing::UnorderedElementsAre(1));
    
    delete TS_IDs_Data_ptr;
}
