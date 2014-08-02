#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mlmc/quest_storage.hpp>

using namespace evolvix;
namespace bfs = boost::filesystem;

class QuestStorageTests : public ::testing::Test {
protected:
    QuestStorageTests() {}

    ~QuestStorageTests() {}

	void SetUp() {
        assert(!system("./clear_quest_storage.sh"));
	}

	void TearDown() {}

    QuestStorage storage;
};

TEST_F(QuestStorageTests, CreateQuest) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
}

TEST_F(QuestStorageTests, BadCharUserName) {
	EXPECT_THROW(storage.createQuest(";badName", "myQuestName"), MLMCExcept);
}

TEST_F(QuestStorageTests, BadCharQuestName) {
	EXPECT_THROW(storage.createQuest("myUserName", "badName!"), MLMCExcept);
}

TEST_F(QuestStorageTests, UserNameTooLong) {
    //userName is 51 characters
    std::string userName = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
	EXPECT_THROW(storage.createQuest(userName, "questName"), MLMCExcept);
}

TEST_F(QuestStorageTests, QuestNameTooLong) {
    //questName is 110 characters
    std::ostringstream questName;
    for(size_t i = 0; i < 11; ++i) {
        questName << "aaaaaaaaaa";
    }
	EXPECT_THROW(storage.createQuest("myUserName", questName.str()), MLMCExcept);
}

TEST_F(QuestStorageTests, DatabaseFailureDuringCreate) {
	bfs::remove("./quest_index.db");
	EXPECT_THROW(storage.createQuest("myName", "myQuest"), MLMCExcept);

	std::regex questRegex("myName-myQuest");
	bfs::directory_iterator end;
	for(bfs::directory_iterator it("./quests"); it != end; ++it) {
		EXPECT_FALSE(std::regex_search(it->path().string(), questRegex));
	}
}

TEST_F(QuestStorageTests, FilesystemFailureDuringCreate) {
	bfs::permissions("./quests", bfs::remove_perms | bfs::owner_all);
	EXPECT_THROW(storage.createQuest("myName", "myQuest"), MLMCExcept);
	bfs::permissions("./quests", bfs::owner_all);

	//check that the quest is not in the db
	//try to get the quest and check that the error message
	//reads something like "no such quest" as opposed to a corruption error
}

TEST_F(QuestStorageTests, UpdateAndGetQuest) {
    QuestSecurityToken token = storage.createQuest("myUserName", "myQuestName");
	storage.updateQuest(token, "quest content");
	EXPECT_STREQ("quest content", storage.getQuest(token).c_str());
    //test for exception if the file doesn't actually exist on the filesystem
}

TEST_F(QuestStorageTests, UpdateQuestWithBadReadKey) {
    QuestSecurityToken token = storage.createQuest("myName", "questName");
    QuestSecurityToken badToken("badReadKey", token.getWriteKey());
    EXPECT_THROW(storage.updateQuest(badToken, "quest content"), MLMCExcept);
}

TEST_F(QuestStorageTests, UpdateQuestWithBadWriteKey) {
    QuestSecurityToken token = storage.createQuest("myName", "questName");
    QuestSecurityToken badToken(token.getReadKey(), "badWriteKey");
    EXPECT_THROW(storage.updateQuest(badToken, "quest content"), MLMCExcept);
}

TEST_F(QuestStorageTests, GetQuestWithBadReadKey) {
    QuestSecurityToken token = storage.createQuest("myName", "myQuestName");
    QuestSecurityToken badToken("badReadKey", token.getWriteKey());
    EXPECT_THROW(storage.getQuest(badToken), MLMCExcept);
}

TEST_F(QuestStorageTests, GetQuestWithBadWriteKey) {
    QuestSecurityToken token = storage.createQuest("myName", "myQuestName");
	storage.updateQuest(token, "quest content");
    QuestSecurityToken badToken(token.getReadKey(), "badWriteKey");
    EXPECT_STREQ(storage.getQuest(badToken).c_str(), "quest content");
}

TEST_F(QuestStorageTests, AddRun) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    storage.addRun(token);
}

TEST_F(QuestStorageTests, AddRunBadReadKey) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    EXPECT_THROW(storage.addRun(QuestSecurityToken("badReadKey", token.getWriteKey())), MLMCExcept);
}

TEST_F(QuestStorageTests, AddRunBadWriteKey) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    EXPECT_THROW(storage.addRun(QuestSecurityToken(token.getReadKey(), "badWriteKey")), MLMCExcept);
}

TEST_F(QuestStorageTests, GetSnapshot) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    storage.addRun(token);
    //storage.getSnapshot();
}
/*
TEST_F(QuestStorageTests, UniqueRunIDs) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    EXPECT_STNE(storage.addRun(token).c_str(), storage.addRun();
    //check run info
}*/
