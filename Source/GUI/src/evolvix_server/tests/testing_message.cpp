#include <mlmc/testing_message.hpp>

using namespace evolvix;

TestingMessage::TestingMessage() {}

TestingMessage::TestingMessage(zmq::socket_t* sock_,
							   const std::string& transactionID_,
							   const std::string& functionID_) {
	sock = sock_;
	transactionID = transactionID_;
	functionID = functionID_;
}

TestingMessage::~TestingMessage() {}

void TestingMessage::load(zmq::socket_t* sock_) {
	sock = sock_;
	transactionID = recvStr(*sock);
	functionID = recvStr(*sock, true);
	data.ParseFromString(recvStr(*sock, true));
}

Message TestingMessage::constructReply() const {
	assert(false); //unsupported function
}

void TestingMessage::send() { sendStr(*sock, transactionID, true); sendStr(*sock, functionID, true);
	
	std::string seraializedData;
	data.SerializeToString(&seraializedData);
	sendStr(*sock, seraializedData, false);
}

std::string TestingMessage::toString() const {
	std::ostringstream stream;
	stream << "transactionID=" << transactionID << std::endl
		   << "functionID=" << functionID << std::endl
		   << "data=" << data.DebugString();
	return stream.str();
}

std::string TestingMessage::getTransactionID() const {
	return transactionID;
}
