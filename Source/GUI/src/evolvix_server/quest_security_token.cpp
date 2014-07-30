#include <mlmc/quest_security_token.hpp>

using namespace evolvix;

QuestSecurityToken::QuestSecurityToken() {}

QuestSecurityToken::QuestSecurityToken(std::string readKey_par, std::string writeKey_par)
: readKey(readKey_par),
  writeKey(writeKey_par) {}

QuestSecurityToken::~QuestSecurityToken() {}

void QuestSecurityToken::serialize(Message* message) const {
    if(readKey == "") throw MLMCExcept("tried to serialize token with empty read key");
    message->addData("readKey", readKey);

    if(writeKey != "") {
        message->addData("writeKey", writeKey);
    }
}

void QuestSecurityToken::deserialize(const Message& message) {
    readKey = message.getString("readKey");
    if(readKey == "") throw MLMCExcept("message contained empty read key");
    
    try {
        writeKey = message.getString("writeKey");
    } catch(const MLMCExcept& ex) {
        writeKey = ""; 
    }
}

const std::string& QuestSecurityToken::getReadKey() const {
    return readKey;
}

const std::string& QuestSecurityToken::getWriteKey() const {
    return writeKey;
}
