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
		assert(!system(wipeDBCmd.c_str()));
	}

	void TearDown() {
//		assert(!system(wipeDBCmd.c_str()));
		bfs::remove_all("./quests");	
		bfs::create_directory("./quests");
	}

    QuestStorage storage;

private:
	const std::string wipeDBCmd = "[ -f quest_index.db ] && rm quest_index.db;"
                                  "sqlite3 quest_index.db < quest_index.sql";//>> /dev/null 2>&1";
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

TEST_F(QuestStorageTests, SaveQuestWithBadToken) {
    QuestSecurityToken badToken("badReadKey;", "badWriteKey;");
    EXPECT_THROW(storage.updateQuest(badToken, "quest content"), MLMCExcept);
}

TEST_F(QuestStorageTests, GetQuest) {
    QuestSecurityToken token = storage.createQuest("myUserName", "myQuestName");
	storage.updateQuest(token, "quest content");
	EXPECT_STREQ(storage.getQuest(token).c_str(), "quest content");
    //test for exception if the file doesn't actually exist on the filesystem
}

TEST_F(QuestStorageTests, GetQuestWithBadToken) {
    QuestSecurityToken badToken("badReadKey;", "");
    EXPECT_THROW(storage.getQuest(badToken), MLMCExcept);
}

TEST_F(QuestStorageTests, addQuestRun) {
    QuestSecurityToken token = storage.createQuest("My_User_Nam3", "My_1_Quest_Name");
    storage.addQuestRun(token);   
    //check run info
}
