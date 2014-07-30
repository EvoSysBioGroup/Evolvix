#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <assert.h>
#include <mlmc/message_helpers.hpp>
#include <mlmc/evolvix_logger.hpp>
#include <ProtoDict.pb.h>

namespace evolvix {
class Message {
public:
	Message();

	virtual ~Message();

	virtual void load(zmq::socket_t* sock);

	const std::string& getFunctionID() const;

	virtual Message constructReply() const;
	
	void addData(const std::string& key, const std::string& val);

	void addData(const std::string& key, double val);

	std::string getString(const std::string& key) const;

	double getDouble(const std::string& key) const;

	virtual void send();

	virtual std::string toString() const;
	
protected:
	zmq::socket_t* sock;

	std::string transactionID;

	std::string functionID;

	ProtoDict data;	

private:
	std::string clientID;

	//used for constructing replies
	Message(zmq::socket_t* sock,
			const std::string& clientID,
			const std::string& transactionID,
			const std::string& functionID);
};
}

#endif //MESSAGE_HPP
