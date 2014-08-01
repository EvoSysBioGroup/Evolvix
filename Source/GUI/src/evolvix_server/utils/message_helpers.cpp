#include <mlmc/message_helpers.hpp>

void evolvix::sendStr(zmq::socket_t& sock, const std::string& str, const bool more) {
	zmq::message_t message(str.size());
	memcpy(message.data(), str.data(), str.size());	
	bool success = false;

	try {
		if(more) {
			success = sock.send(message, ZMQ_SNDMORE);
		} else {
			success = sock.send(message);
		}
	} catch(const zmq::error_t& ex) {
		success = false;
	}

	if(!success) {
		std::stringstream stream;
		stream << "Could not send the messge: " << str
			   << ". Errno: " << strerror(errno) << ".";
		throw MLMCExcept(stream.str().c_str());	
	}
}

std::string evolvix::recvStr(zmq::socket_t& sock, const bool isPart) {
	zmq::message_t message;
	bool success = false;

	int64_t more = 0;
	size_t size = sizeof(more);
	sock.getsockopt(ZMQ_RCVMORE, &more, &size);

	if(isPart && !more) {
		throw MLMCExcept("expected another message part");
	} else if(!isPart && more) {
		throw MLMCExcept("did not expect another message part");
	}

	try {
		if(isPart) {
			success = sock.recv(&message, ZMQ_NOBLOCK);
		} else {
			success = sock.recv(&message);
		}
	} catch(const zmq::error_t& ex) {
		success = false;
	}

	if(!success) {
		std::stringstream stream;
		stream << "Could not receive messsage. Errno: " << strerror(errno) << ".";
		throw MLMCExcept(stream.str().c_str());
	}

	std::string message_str = std::string(static_cast<char*>(message.data()), message.size());
	return message_str;
}

bool evolvix::areMoreMessageParts(zmq::socket_t& sock) {
	int64_t more = 1;
	size_t size = sizeof(more);
	bool extra = false;

	try {
		sock.getsockopt(ZMQ_RCVMORE, &more, &size);
		if(more) {
			extra = true;
		}
	} catch(const zmq::error_t& ex) {
		throw MLMCExcept("error while checking for more message parts");
	}

	return extra;
}
