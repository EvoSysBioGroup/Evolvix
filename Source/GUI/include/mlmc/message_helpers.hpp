#ifndef MSG_HELPERS_HPP
#define MSG_HELPERS_HPP

#include <string>
#include <sstream>
#include <zmq.hpp>
#include <mlmc/evolvix_logger.hpp>
#include <mlmc/mlmc_except.hpp>

namespace evolvix {
	void sendStr(zmq::socket_t& sock, const std::string& str, const bool more);

	std::string recvStr(zmq::socket_t& sock, const bool isPart = false);

	bool areMoreMessageParts(zmq::socket_t& sock);
}

#endif //MSG_HELPERS_HPP
