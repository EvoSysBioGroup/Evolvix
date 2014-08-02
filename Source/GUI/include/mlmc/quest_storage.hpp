#ifndef QUEST_STORAGE_HPP
#define QUEST_STORAGE_HPP

#include <mlmc/quest_security_token.hpp>
#include <math.h>
#include <random>
#include <utility>
#include <regex>
#include <fstream>
#include <sqlite3.h>

//fixes linker error for boost's copy_file
#define BOOST_NO_CXX11_SCOPED_ENUMS
#include <boost/filesystem.hpp>
#undef BOOST_NO_CXX11_SCOPED_ENUMS

namespace evolvix {
class QuestStorage {
public:
    QuestStorage();

    ~QuestStorage();

    QuestSecurityToken createQuest(const std::string& userName, const std::string& questName);

    void updateQuest(const QuestSecurityToken& token, const std::string& questContent);

    std::string getQuest(const QuestSecurityToken& token);

    std::string addRun(const QuestSecurityToken& token);

private:
	const std::string QUESTS_DIR = "./quests";

    const std::string DB_NAME = "quest_index.db";

    const size_t CHAR_SPACE = 32;

    const int SEED = 0;

    sqlite3* db;

	sqlite3_stmt* insertQuestStmt;
    
	sqlite3_stmt* getQuestWriteStmt;

	sqlite3_stmt* getQuestReadStmt;

	sqlite3_stmt* addRunStmt;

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

    std::string generateKey();

    std::string getQuestDir(const std::string& userName,
                            const std::string& questName,
                            const std::string& readKey) const;

    std::pair<std::string, std::string> getQuestPath(const QuestSecurityToken& token, const bool writePerm = true);

	void bindString(sqlite3_stmt* stmt, int position, const std::string& str);

	void bindNull(sqlite3_stmt* stmt, int position);

	void cleanupStmt(sqlite3_stmt* stmt);
    
    void throwDatabaseExcept(const std::string& description) const;
};
}

#endif //QUEST_STORAGE_HPP
