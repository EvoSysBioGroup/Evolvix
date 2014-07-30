#include <mlmc/message.hpp>

using namespace evolvix;

Message::Message() : sock(nullptr) {}

Message::Message(zmq::socket_t* sock_,
				 const std::string& clientID_par,
				 const std::string& transactionID_par,
				 const std::string& functionID_par)
: sock(sock_),
  transactionID(transactionID_par),
  functionID(functionID_par),	  
  clientID(clientID_par) {}

Message::~Message() {}

void Message::load(zmq::socket_t* sock_) {
	sock = sock_;
	clientID = recvStr(*sock);
	transactionID = recvStr(*sock, true);
	functionID = recvStr(*sock, true);
	data.ParseFromString(recvStr(*sock, true));

	if(areMoreMessageParts(*sock)) {
		throw MLMCExcept("too many message parts");	
	}		

	LOG(DEBUGGING) << "received message:" << std::endl << toString();
}

const std::string& Message::getFunctionID() const {
	return functionID;
}

Message Message::constructReply() const {
	return Message(sock, clientID, transactionID, functionID);
}

void Message::addData(const std::string& key, const std::string& val) {
	ProtoDict_KeyValuePairs* pair = data.add_keyvaluepairs();
	pair->set_key(key);
	pair->set_type("str");
	pair->set_str(val);
}

void Message::addData(const std::string& key, double val) {
	ProtoDict_KeyValuePairs* pair = data.add_keyvaluepairs();
	pair->set_key(key);
	pair->set_type("dbl");
	pair->set_dbl(val);
}

std::string Message::getString(const std::string& key) const {
	for(auto pair : data.keyvaluepairs()) {
		if(pair.key() == key && pair.type() == "str") {
			return pair.str();
		}
	}
	throw MLMCExcept("key not found in the message data");
}

double Message::getDouble(const std::string& key) const {
	for(auto pair : data.keyvaluepairs()) {
		if(pair.key() == key && pair.type() == "dbl") {
			return pair.dbl();
		}
	}
	throw MLMCExcept("key not found in the message data");
}

void Message::send() {
	LOG(DEBUGGING) << "sending message:" << std::endl << toString();
		
	sendStr(*sock, clientID, true);
	sendStr(*sock, transactionID, true);
	sendStr(*sock, functionID, true);

	std::string serializedData;
	data.SerializeToString(&serializedData);
	sendStr(*sock, serializedData, false);
}

std::string Message::toString() const {
	std::ostringstream stream;
	stream << "clientID=" << clientID << std::endl
		   << "transactionID=" << transactionID << std::endl
		   << "functionID=" << functionID << std::endl
		   << "data=" << data.DebugString();
	return stream.str();
}

