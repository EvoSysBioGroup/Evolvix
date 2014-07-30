#ifndef QUEST_SECURITY_TOKEN_HPP
#define QUEST_SECURITY_TOKEN_HPP

#include <string>
#include <mlmc/message.hpp>

namespace evolvix {
class QuestSecurityToken {
public:
    QuestSecurityToken();

	QuestSecurityToken(std::string readKey, std::string writeKey);

    ~QuestSecurityToken();

    void serialize(Message* message) const;

    void deserialize(const Message& message);

    const std::string& getReadKey() const;

    const std::string& getWriteKey() const;

private:
    std::string readKey;

    std::string writeKey;
};
}

#endif //QUEST_SECURITY_TOKEN_HPP
