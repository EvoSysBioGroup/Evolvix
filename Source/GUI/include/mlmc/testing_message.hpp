#ifndef TESTING_MESSAGE_HPP
#define TESTING_MESSAGE_HPP

#include <mlmc/message.hpp>

namespace evolvix {
class TestingMessage : public Message {
public:
	TestingMessage();

	TestingMessage(zmq::socket_t* sock,
      	   		   const std::string& transactionID,
				   const std::string& functionID);

	virtual ~TestingMessage();

	virtual void load(zmq::socket_t* sock);

	virtual Message constructReply() const;
	
	virtual void send();

	virtual std::string toString() const;

	std::string getTransactionID() const;
};
}

#endif //TESTING_MESSAGE_HPP
