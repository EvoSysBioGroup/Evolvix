#ifndef QUEST_STORAGE_HPP
#define QUEST_STORAGE_HPP

#include <mlmc/quest_security_token.hpp>
#include <math.h>
#include <random>
#include <regex>
#include <fstream>
#include <sqlite3.h>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/filesystem.hpp>

namespace evolvix {
class QuestStorage {
public:
    QuestStorage();

    ~QuestStorage();

    QuestSecurityToken createQuest(const std::string& userName, const std::string& questName);

    void updateQuest(const QuestSecurityToken& token, const std::string& questContent);

    std::string getQuest(const QuestSecurityToken& token);

    std::string addQuestRun(const QuestSecurityToken& token);

private:
	const std::string QUESTS_DIR = "./quests";

    const std::string DB_NAME = "quest_index.db";

    const size_t CHAR_SPACE = 32;

    const int SEED = 0;

    sqlite3* db;

	sqlite3_stmt* insertQuestStmt;
    
	sqlite3_stmt* getQuestWriteStmt;

	sqlite3_stmt* getQuestReadStmt;

	sqlite3_stmt* addQuestRunStmt;

    std::mt19937 generator;

    std::uniform_int_distribution<int> distribution;

	bool isNameValid(const std::string& name) const;

	void createQuestOnFilesystem(const std::string& questDir,
								 const std::string& questName,
								 const std::string& readKey,
								 const std::string& writeKey) const;

	void createQuestInDB(const std::string& userName,
                         const std::string& questName,
                         const std::string& readKey,
                         const std::string& writeKey);

        
	void bindString(sqlite3_stmt* stmt, int position, const std::string& str);

	void bindNull(sqlite3_stmt* stmt, int position);

    std::string generateKey();

	std::string getQuestDir(const std::string& userName,
							const std::string& questName,
							const std::string& readKey) const;

    std::string getQuestFilePath(const QuestSecurityToken& token, const bool writePermission = true);

    void throwDatabaseExcept(const std::string& description) const;
};
}

#endif //QUEST_STORAGE_HPP
