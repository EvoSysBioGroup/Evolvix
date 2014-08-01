#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mlmc/quest_security_token.hpp>

using namespace evolvix;

class QuestSecurityTokenTests : public ::testing::Test {
protected:
    QuestSecurityTokenTests() : token("myReadKey", "myWriteKey") {}

    ~QuestSecurityTokenTests() {}

    QuestSecurityToken token;
};

TEST_F(QuestSecurityTokenTests, SerializeToken) {
    Message message;
    token.serialize(&message);
    EXPECT_EQ("myReadKey", message.getString("readKey"));
    EXPECT_EQ("myWriteKey", message.getString("writeKey"));
}
