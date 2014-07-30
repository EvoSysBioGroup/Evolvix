#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mlmc/message.hpp>

using namespace evolvix;
using namespace ::testing;

TEST(MessageTests, AddThenGetString) {
	::evolvix::Message message;	
	message.addData("myKey", "myVal");
	EXPECT_STREQ("myVal",  message.getString("myKey").c_str());
	//test adding and getting a double
}

TEST(MessageTests, AddThenGetDouble) {
	::evolvix::Message message;	
	message.addData("myKey", 1);
	EXPECT_EQ(1,  message.getDouble("myKey"));
}

TEST(MessageTests, BadKey) {
	//test for a thrown exception when
	//the message's data is and isn't empty
	::evolvix::Message message;	
	EXPECT_THROW(message.getDouble("badKey"), MLMCExcept);
	message.addData("myKey", 1);
	EXPECT_THROW(message.getDouble("badKey"), MLMCExcept);
}
