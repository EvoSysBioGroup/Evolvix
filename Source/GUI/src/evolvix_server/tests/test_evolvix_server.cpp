#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <zmq.hpp>
#include <mlmc/testing_message.hpp>
#include <mlmc/quest_security_token.hpp>
#include <ProtoDict.pb.h>
#include <boost/filesystem.hpp>
#include <thread>
#include <future>
#include <chrono>

using namespace evolvix;
using namespace testing;
namespace bfs = boost::filesystem;

class EvolvixServerTests : public ::testing::Test {
public:
	EvolvixServerTests()
	: context(1), //1 is number of io threads
	  sock(context, ZMQ_DEALER) {}

	virtual ~EvolvixServerTests() {}

	virtual void SetUp() {
		assert(!system("[ -f quest_index.db ] && rm quest_index.db;"
                       "sqlite3 quest_index.db < quest_index.sql"));
		bfs::remove_all("./quests");
		bfs::create_directory("./quests");

		int timeout = 200;
		int linger = 0;
		sock.setsockopt(ZMQ_RCVTIMEO, &timeout, sizeof(int));
		sock.setsockopt(ZMQ_SNDTIMEO, &timeout, sizeof(int));
		sock.setsockopt(ZMQ_LINGER, &linger, sizeof(int));
		sock.connect("tcp://localhost:5555");
	}

	virtual void TearDown() {
		//check that the test didn't crash the server
		sendStr(sock, "transactionID", true);
		sendStr(sock, "ping", true);
		sendStr(sock, "", false);

		ASSERT_THAT(recvStr(sock), StrEq("transactionID"));
		ASSERT_THAT(recvStr(sock, true), StrEq("ping"));
		ASSERT_THAT(recvStr(sock, true), StrEq(""));
	}

protected:
	zmq::context_t context;
	zmq::socket_t sock;

	void sendMessage(const std::string& functionID,
					 const std::string& data,
					 const std::string& transactionID = "transactionID") {
		sendStr(sock, transactionID, true);
		sendStr(sock, functionID, true);
		sendStr(sock, data, false);
	}

	void checkReply(const std::string& functionID,
					 const std::string& data,
					 const std::string& transactionID = "transactionID") {
		ASSERT_THAT(recvStr(sock), StrEq(transactionID));
		ASSERT_THAT(recvStr(sock, true), StrEq(functionID));
		ASSERT_THAT(recvStr(sock, true), StrEq(data));
	}

	void expectErr(const std::string& functionID,
	               const std::string& transactionID = "transactionID") {
		TestingMessage recvMsg;
		recvMsg.load(&sock);
		EXPECT_STREQ(recvMsg.getFunctionID().c_str(), functionID.c_str());
		EXPECT_STREQ(recvMsg.getTransactionID().c_str(), transactionID.c_str());
		EXPECT_NO_THROW(recvMsg.getString("err"));
	}
    
    QuestSecurityToken createQuest() {
        TestingMessage sentMsg(&sock, "transactionID", "createQuest");
        sentMsg.addData("userName", "My_User_Name");
        sentMsg.addData("questName", "My_Quest_Name");
        sentMsg.send();
        
	    TestingMessage createMsgReply;
	    createMsgReply.load(&sock);

        EXPECT_THROW(createMsgReply.getString("err"), MLMCExcept);
        EXPECT_THAT(createMsgReply.getString("readKey"), MatchesRegex("[0-9a-zA-Z]+"));
        EXPECT_THAT(createMsgReply.getString("writeKey"), MatchesRegex("[0-9a-zA-Z]+"));

        QuestSecurityToken token;
        token.deserialize(createMsgReply);
        return token;
    }

    void updateQuest(const QuestSecurityToken& token) {
        TestingMessage updateMsg(&sock, "transactionID", "updateQuest");
	    token.serialize(&updateMsg);
	    updateMsg.addData("content", "herp the derp!");
	    updateMsg.send();

	    TestingMessage updateMsgReply;
	    updateMsgReply.load(&sock);

        EXPECT_THROW(updateMsgReply.getString("err"), MLMCExcept);
    }

    std::string runQuest(const QuestSecurityToken& token) {
        TestingMessage runMsg(&sock, "transactionID", "runQuest");
	    token.serialize(&runMsg);
	    runMsg.send();

	    TestingMessage runMsgReply;
	    runMsgReply.load(&sock);

        EXPECT_THROW(runMsgReply.getString("err"), MLMCExcept);
        return runMsgReply.getString("runID");
    }
};

TEST_F(EvolvixServerTests, Connect) {
	TestingMessage sentMsg(&sock, "transactionID", "conn");
	sentMsg.send();

	TestingMessage recvMsg;
	recvMsg.load(&sock);
	EXPECT_STREQ(recvMsg.getFunctionID().c_str(), "conn");
}

TEST_F(EvolvixServerTests, BadMessageType) {
	TestingMessage sentMsg(&sock, "transactionID", "not_a_function");
	sentMsg.send();
	expectErr("not_a_function");
}

TEST_F(EvolvixServerTests, OnlyOnePart) {
	sendStr(sock, "transactionID", false);
	expectErr("");
}

TEST_F(EvolvixServerTests, OnlyTwoParts) {
	sendStr(sock, "transactionID", true);
	sendStr(sock, "conn", false);
	expectErr("conn");
}

TEST_F(EvolvixServerTests, TooManyMessageParts) {
	sendStr(sock, "transactionID", true);
	sendStr(sock, "conn", true);
	sendStr(sock, "", true);
	sendStr(sock, "extraPart", false);
	expectErr("conn");
}

TEST_F(EvolvixServerTests, ConsecutiveBadMessages) {
	//server used to think that the 2nd message  was the 1st message's functionID
	sendStr(sock, "transactionID", false);
	sendStr(sock, "not_a_function_id", false);
	expectErr("");
	expectErr("", "not_a_function_id");
}

TEST_F(EvolvixServerTests, CreateQuest) {
	createQuest();
}

TEST_F(EvolvixServerTests, UpdateQuest) {
    updateQuest(createQuest());
}

TEST_F(EvolvixServerTests, getQuest) {
    QuestSecurityToken token = createQuest();
    updateQuest(token);
    
    TestingMessage getQuestMsg(&sock, "transactionID", "getQuest");
    token.serialize(&getQuestMsg);
    getQuestMsg.send();

    TestingMessage getMsgReply;
    getMsgReply.load(&sock);

    // check for error before checking for content
    EXPECT_THROW(getMsgReply.getString("err"), MLMCExcept);
    EXPECT_STREQ(getMsgReply.getString("content").c_str(), "herp the derp!");
}

TEST_F(EvolvixServerTests, runQuest) {
    QuestSecurityToken token = createQuest();
    runQuest(token);
}

TEST_F(EvolvixServerTests, uniqueRunIDs) {
    QuestSecurityToken token = createQuest();
    EXPECT_STRNE(runQuest(token).c_str(), runQuest(token).c_str());
}
