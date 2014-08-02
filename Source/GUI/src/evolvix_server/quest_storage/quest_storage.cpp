#include <mlmc/quest_storage.hpp>

using namespace evolvix;
namespace bfs = boost::filesystem;

QuestStorage::QuestStorage()
: db(nullptr), generator(SEED), distribution(0, CHAR_SPACE-1) {
    assert(CHAR_SPACE > 0);  

	try {
		//no error if it exists already
		bfs::create_directory(QUESTS_DIR);
		if(!bfs::exists("quest_index.db")) {
			LOG(INFO) << "No quest index found. Creating a new one.";
			int err = system("sqlite3 quest_index.db < quest_index.sql");
			if(err) throw MLMCExcept("could not create the quest index");
		}
	} catch(const bfs::filesystem_error& ex) {
		throw MLMCExcept(ex.what());
	}

    int err = sqlite3_open(DB_NAME.c_str(), &db);
    if(err != SQLITE_OK || db == nullptr) {
        if(db) sqlite3_close(db);
        throwDatabaseExcept("failed to open the quest storage");
    }
	LOG(INFO) << "connected to the quest database";

    err = sqlite3_exec(db, "PRAGMA foreign_keys=ON", nullptr, nullptr, nullptr);
    if(err != SQLITE_OK) {
        throwDatabaseExcept("failed to enable foreign key support");
    }

    const std::string addQuestCmd = "INSERT INTO Quests ('ReadKey','WriteKey','UserName','QuestName','Dir')"
                                    "VALUES(?1,?2,?3,?4,?5)";
	err = sqlite3_prepare_v2(db, addQuestCmd.c_str(), -1, &insertQuestStmt, nullptr);
	if(err != SQLITE_OK) throwDatabaseExcept("could not prepare the insert quest statement");

    const std::string getQuestWriteCmd = "SELECT Dir, QuestName FROM Quests WHERE readKey=?1 AND writeKey=?2";
    err = sqlite3_prepare_v2(db, getQuestWriteCmd.c_str(), -1, &getQuestWriteStmt, nullptr);
	if(err != SQLITE_OK) throwDatabaseExcept("could not prepare the save quest statement");

    err = sqlite3_prepare_v2(db, "SELECT Dir, QuestName FROM Quests WHERE readKey=?1", -1, &getQuestReadStmt, nullptr);
	if(err != SQLITE_OK) throwDatabaseExcept("could not prepare the save quest statement");

    err = sqlite3_prepare_v2(db, "INSERT INTO Runs (ReadKey) VALUES(?1)", -1, &addRunStmt, nullptr);
	if(err != SQLITE_OK) throwDatabaseExcept("could not prepare the add quest runs statement");
}

QuestStorage::~QuestStorage() {
	int err = sqlite3_finalize(insertQuestStmt);
	if(err != SQLITE_OK) throwDatabaseExcept("failed to finalize the insert quest statement");

	err = sqlite3_finalize(getQuestWriteStmt);
	if(err != SQLITE_OK) throwDatabaseExcept("failed to finalize the insert quest statement");

	err = sqlite3_finalize(getQuestReadStmt);
	if(err != SQLITE_OK) throwDatabaseExcept("failed to finalize the get quest statement");
    
	err = sqlite3_finalize(addRunStmt);
	if(err != SQLITE_OK) throwDatabaseExcept("failed to finalize the add quest run statement");

    err = sqlite3_close(db);
	if(err != SQLITE_OK) throwDatabaseExcept("failed to close the quest storage");
}

QuestSecurityToken QuestStorage::createQuest(const std::string& userName, const std::string& questName) {
	if(!isNameValid(userName)) throw MLMCExcept("invalid user name");
	if(!isNameValid(questName)) throw MLMCExcept("invalid quest name");

	const std::string readKey = generateKey();
	const std::string writeKey = generateKey();

	createQuestOnFilesystem(userName, questName, readKey, writeKey);

	try {
		createQuestInDB(userName, questName, readKey, writeKey);
	} catch(const MLMCExcept& ex) {
		try{
			bfs::remove_all(getQuestDir(userName, questName, readKey));
		} catch(const bfs::filesystem_error& ex) {
			std::ostringstream stream;
			stream << "Failed to rollback and delete " << questName << " from the filesystem."
					  " Details: " << ex.what();
			throw MLMCExcept(stream.str().c_str());	
		}
		throw ex;
	}

	return QuestSecurityToken(readKey, writeKey);
}

bool QuestStorage::isNameValid(const std::string& name) const {
    static const size_t MAX_NAME_SIZE = 50;

	static const std::regex nameRegex("[0-9a-zA-Z_]+");
	if(std::regex_match(name, nameRegex) && name.size() <= MAX_NAME_SIZE) return true;
  	return false;	
}

std::string QuestStorage::generateKey() {
    static const size_t KEY_BIT_STRENGTH = 128; 
    static const std::string BASE_32_CHARS = "abcdefghijklmnopqrstuvwxyz234567";

    size_t length = ceil(KEY_BIT_STRENGTH / 5.0);
    std::string key(length, '_');
    for(auto& character : key) {
        character = BASE_32_CHARS[distribution(generator)]; 
    }
    return key;
}

void QuestStorage::createQuestOnFilesystem(const std::string& userName,
										   const std::string& questName,
										   const std::string& readKey,
										   const std::string& writeKey) const {
	const std::string questDir = getQuestDir(userName, questName, readKey);
	try { 
        bfs::create_directories(questDir / bfs::path("runs"));
        bfs::create_directories(questDir / bfs::path("src"));
		std::ofstream questFile(questDir + "/src/" + questName + ".txt");
		std::ofstream keyFile(questDir + "/" + "keys.ini");
		keyFile << "readKey=" << readKey << std::endl
				<< "writeKey=" << writeKey << std::endl;
	} catch(const std::exception& ex) {
        std::ostringstream stream;
        stream << "Could not create the quest on the filesystem. Details: " << ex.what();
		throw MLMCExcept(stream.str().c_str());	
	}
}

void QuestStorage::createQuestInDB(const std::string& userName,
                                   const std::string& questName,
								   const std::string& readKey,
                                   const std::string& writeKey) {
	const std::string questDir = getQuestDir(userName, questName, readKey);

	bindString(insertQuestStmt, 1, readKey);
	bindString(insertQuestStmt, 2, writeKey);
	bindString(insertQuestStmt, 3, userName);
	bindString(insertQuestStmt, 4, questName);
	bindString(insertQuestStmt, 5, questDir);

    int err = sqlite3_step(insertQuestStmt);
    cleanupStmt(insertQuestStmt);

    if(err != SQLITE_DONE) {
        throwDatabaseExcept("Could not run the insert quest statement.");
    }
}

std::string QuestStorage::getQuestDir(const std::string& userName,
                                      const std::string& questName,
                                      const std::string& readKey) const {	
	const static std::string& delim = "-";
	std::ostringstream path;
	path << QUESTS_DIR << "/"
		 << userName << delim
		 << questName << delim
		 << readKey;
	return path.str();
}

void QuestStorage::updateQuest(const QuestSecurityToken& token, const std::string& questContent) {
    std::pair<std::string,std::string> path = getQuestPath(token);
    try {
        bfs::rename(path.second, path.second + "_");
        std::ofstream newFile(path.second, std::ios::out | std::ios::binary);
        newFile << questContent;
        bfs::remove(path.second + "_"); 
    } catch(const std::exception& ex) {
        try {
            bfs::remove(path.second + "_"); 
            std::ostringstream stream;
            stream << "Failed to save quest. Details: " << ex.what(); 
            throw MLMCExcept(stream.str().c_str());
        } catch(bfs::filesystem_error& ex) {
            std::ostringstream stream;
            stream << "Failed to save quest. Details: " << ex.what(); 
            throw MLMCExcept(stream.str().c_str());
        }
    }
}

std::string QuestStorage::getQuest(const QuestSecurityToken& token) {
   std::pair<std::string,std::string> path = getQuestPath(token, false);
   try {
        std::ifstream file(path.second, std::ios::in | std::ios::binary);
        std::ostringstream content;
        content << file.rdbuf();
        return content.str();
    } catch(const std::exception& ex) {
        std::ostringstream stream;
        stream << "Failed to get quest. Details: " << ex.what(); 
        throw MLMCExcept(stream.str().c_str());
    }
}

std::string QuestStorage::addRun(const QuestSecurityToken& token) {
	assert(db != nullptr);
    int err = sqlite3_exec(db, "BEGIN", nullptr, nullptr, nullptr);
    if(err) throwDatabaseExcept("could not begin transaction");

    std::pair<std::string,std::string> questPath;
        
    try {
        questPath = getQuestPath(token); 
    } catch(const MLMCExcept& ex) {
		sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
        throw MLMCExcept("bad read or write key");
    }

    bindString(addRunStmt, 1, token.getReadKey());

    err = sqlite3_step(addRunStmt);
    cleanupStmt(addRunStmt);

    if(err != SQLITE_DONE) {
		sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
        throw MLMCExcept("Could not add the quest run to the database.");
    }

    try {
        const std::string runID = "1";
        std::ostringstream snapshotPathStream;
        snapshotPathStream << questPath.first << "/runs/" << runID << "/src";
        bfs::path snapshotPath(snapshotPathStream.str());
        bfs::create_directories(snapshotPath);

        //copy each file from quest_dir/src to snapshot_dir/src
        for(bfs::directory_iterator end, dir(questPath.first + "/src"); dir != end; ++dir) {
            bfs::copy(dir->path(), snapshotPath / dir->path().filename());
        }
    } catch(const std::exception& ex) {
        sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr); 
        throw MLMCExcept(ex.what());
    }

    err = sqlite3_exec(db, "COMMIT", nullptr, nullptr, nullptr);
    if(err) throw MLMCExcept("could not end transaction");
    return "myrunid";
}

std::pair<std::string, std::string> QuestStorage::getQuestPath(const QuestSecurityToken& token, const bool writePerm) {
    sqlite3_stmt* stmt = nullptr;
    if(writePerm) {
        stmt = getQuestWriteStmt; 
        bindString(stmt, 2, token.getWriteKey());
    } else {
        stmt = getQuestReadStmt; 
    }
    bindString(stmt, 1, token.getReadKey());

    int err = sqlite3_step(stmt);
    assert(sqlite3_column_count(stmt) == 0 || sqlite3_column_count(stmt) == 2);

    if(err != SQLITE_ROW) {
        cleanupStmt(stmt);
        throw MLMCExcept("Could not find the quest.");
    }

    const std::string dir((char*)sqlite3_column_text(stmt, 0));
    const std::string questName((char*)sqlite3_column_text(stmt, 1));
    cleanupStmt(stmt);

    std::ostringstream filePath;
    filePath << dir << "/src/" << questName << ".txt";
    return std::make_pair(dir, filePath.str());
}

void QuestStorage::bindString(sqlite3_stmt* stmt, int position, const std::string& str) {
	int err = sqlite3_bind_text(stmt, position, str.c_str(), -1, SQLITE_STATIC);
	if(err != SQLITE_OK) throwDatabaseExcept("Error while binding SQL parameter.");
}

void QuestStorage::bindNull(sqlite3_stmt* stmt, int position) {
	int err = sqlite3_bind_null(stmt, position);
	if(err != SQLITE_OK) throwDatabaseExcept("Error while binding SQL parameter.");
}

void QuestStorage::cleanupStmt(sqlite3_stmt* stmt) {
    int err = sqlite3_reset(stmt);
    if(err != SQLITE_OK) throwDatabaseExcept("Could not reset the SQL statement.");

    err = sqlite3_clear_bindings(stmt);
    if(err != SQLITE_OK) throwDatabaseExcept("Could not clear the SQL statement bindings.");
}

void QuestStorage::throwDatabaseExcept(const std::string& description) const {
    std::ostringstream stream;
    stream << description << " Details: " << sqlite3_errmsg(db);
    throw MLMCExcept(stream.str().c_str());
}
