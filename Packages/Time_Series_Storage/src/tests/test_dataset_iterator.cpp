#include <gtest/gtest.h>
#include <time_series_storage/mock_data_proxy.hpp>

using namespace evolvix;
using ::testing::Return;
using ::testing::_;

class DatasetIteratorTests : public ::testing::Test {
public:
    DatasetIteratorTests()
    : Data_Proxy_ptr(new Mock_Data_Proxy<double>()),
      Beg_it(nullptr, 0),
      End_it(nullptr, 0) {}

    ~DatasetIteratorTests() {
        delete Data_Proxy_ptr;
    }

    virtual void SetUp() {
        EXPECT_CALL(*Data_Proxy_ptr, Size())
        .WillRepeatedly(Return(3));
        
        EXPECT_CALL(*Data_Proxy_ptr, begin())
        .WillRepeatedly(Return(Iterator_t(Data_Proxy_ptr, 0)));
        
        EXPECT_CALL(*Data_Proxy_ptr, end())
        .WillRepeatedly(Return(Iterator_t(Data_Proxy_ptr, Data_Proxy_ptr->Size())));
        
        //give Data_Proxy data of [1, 2, 3]
        EXPECT_CALL(*Data_Proxy_ptr, Bracket_Operator(0))
        .WillRepeatedly(Return(1));
        
        EXPECT_CALL(*Data_Proxy_ptr, Bracket_Operator(1))
        .WillRepeatedly(Return(2));
        
        EXPECT_CALL(*Data_Proxy_ptr, Bracket_Operator(2))
        .WillRepeatedly(Return(3));
        
        Beg_it = Data_Proxy_ptr->begin();
        End_it = Data_Proxy_ptr->end();
    }
    
protected:
    const Mock_Data_Proxy<double>* Data_Proxy_ptr;
    
    typedef Data_Proxy<double>::Dataset_Iterator Iterator_t;
    
    Iterator_t Beg_it;
    
    Iterator_t End_it;
};

TEST_F(DatasetIteratorTests, DefaultConstructor) {
    EXPECT_THROW(Data_Proxy<double>::Dataset_Iterator it, MLMCExcept);
}
               
TEST_F(DatasetIteratorTests, NonDefaultConstructor) {    
    EXPECT_THROW(Data_Proxy<double>::Dataset_Iterator it(Data_Proxy_ptr, 4),
                 MLMCExcept);
}

TEST_F(DatasetIteratorTests, Dereference) {
    EXPECT_EQ(1, *Beg_it);
    EXPECT_THROW(*End_it, MLMCExcept);
}

TEST_F(DatasetIteratorTests, DereferenceNullIterator) {
    Data_Proxy<double>::Dataset_Iterator it(nullptr, 0);
    EXPECT_THROW(*it, MLMCExcept);
}

TEST_F(DatasetIteratorTests, ConvertToBool) {
    Data_Proxy<double>::Dataset_Iterator Null_it(nullptr, 0);
    
    EXPECT_TRUE(Beg_it);
    EXPECT_FALSE(Null_it);
}

TEST_F(DatasetIteratorTests, EqualityOperator) {
    EXPECT_FALSE(Beg_it == End_it);
    
    Data_Proxy<double>::Dataset_Iterator Other_it(Data_Proxy_ptr, 0);
    EXPECT_TRUE(Beg_it == Other_it);
}

TEST_F(DatasetIteratorTests, EqualityOfCopies) {
    EXPECT_TRUE(Beg_it == Data_Proxy<double>::Dataset_Iterator(Beg_it));
    EXPECT_FALSE(Beg_it != Data_Proxy<double>::Dataset_Iterator(Beg_it));
    
    EXPECT_TRUE(Beg_it != Data_Proxy<double>::Dataset_Iterator(End_it));
    EXPECT_FALSE(Beg_it == Data_Proxy<double>::Dataset_Iterator(End_it));
}

TEST_F(DatasetIteratorTests, NotEqualOperator) {
    EXPECT_TRUE(Beg_it != End_it);
    EXPECT_FALSE(Beg_it != Beg_it);
    
    Mock_Data_Proxy<double>* Other_Data_ptr = new Mock_Data_Proxy<double>;
    
    EXPECT_CALL(*Other_Data_ptr, Size())
    .WillRepeatedly(Return(0));
    
    //same index as Beg_it, but a different Data_Proxy
    Data_Proxy<double>::Dataset_Iterator Other_it(Other_Data_ptr, 0);
    EXPECT_TRUE(Beg_it != Other_it);
    
    delete Other_Data_ptr;
}

TEST_F(DatasetIteratorTests, PreIncrementThenDereference) {
    EXPECT_EQ(2, *(++Beg_it));
}

TEST_F(DatasetIteratorTests, OutOfBoundsPreIncrement) {
    EXPECT_THROW(++End_it, MLMCExcept);
}

TEST_F(DatasetIteratorTests, OutOfBoundsPostIncrement) {
    EXPECT_THROW(End_it++, MLMCExcept);
}

TEST_F(DatasetIteratorTests, EqualityAfterPreIncrementing) {
    ++Beg_it;
    ++Beg_it;
    ++Beg_it;
    EXPECT_TRUE(Beg_it == End_it);
}

TEST_F(DatasetIteratorTests, PreDecrementThenDereference) {
    EXPECT_EQ(3, *(--End_it));
}

TEST_F(DatasetIteratorTests, OutOfBoundsPreDecrement) {
    EXPECT_THROW(--Beg_it, MLMCExcept);
}

TEST_F(DatasetIteratorTests, OutOfBoundsPostDecrement) {
    EXPECT_THROW(Beg_it--, MLMCExcept);
}

TEST_F(DatasetIteratorTests, EqualityAfterPreDecrementing) {
    --End_it;
    --End_it;
    --End_it;
    EXPECT_TRUE(Beg_it == End_it);
}

TEST_F(DatasetIteratorTests, BracketOperator) {
    EXPECT_EQ(1, Beg_it[0]);
    ++Beg_it;
    EXPECT_EQ(2, Beg_it[0]);
    EXPECT_EQ(3, Beg_it[1]);
    EXPECT_EQ(1, Beg_it[-1]);
}

TEST_F(DatasetIteratorTests, BracketOperatorOutOfBounds) {
    EXPECT_THROW(Beg_it[3], MLMCExcept);
    EXPECT_THROW(End_it[1], MLMCExcept);
    EXPECT_THROW(End_it[-4], MLMCExcept);
}

TEST_F(DatasetIteratorTests, BracketOperatorNullIterator) {
    Iterator_t it(nullptr, 0);
    EXPECT_THROW(it[0], MLMCExcept);
}

TEST_F(DatasetIteratorTests, RangeBasedForLoop) {
    std::vector<double> Returned_Times;
    
    for(auto Time : *Data_Proxy_ptr) {
        Returned_Times.push_back(Time);
    }
    
    EXPECT_THAT(Returned_Times, ::testing::ElementsAre(1, 2, 3));
}

//todo
//test inequality operators, throw exception if they are not pointing to the same dataset
//make sure that if two iterators are not pointing to the same dataset, all the operators
//make sense
