#ifndef EVOLVIX_SERVER_HPP 
#define EVOLVIX_SERVER_HPP

#include <mlmc/redis_ts_means_dataset.hpp>
#include <mlmc/mlmc_except.hpp>
#include <mlmc/message.hpp>
#include <mlmc/quest_storage.hpp>
#include <iostream>
#include <unistd.h>
#include <signal.h>

static int s_interrupted = 0;

static void s_signal_handler(int signal_value) {
	s_interrupted = signal_value;
}

static void s_catch_signals(void) {
	struct sigaction action;
	action.sa_handler = s_signal_handler;
	action.sa_flags = 0;
	sigemptyset(&action.sa_mask);
	sigaction(SIGINT, &action, NULL);
	sigaction(SIGTERM, &action, NULL);
}

namespace evolvix {
class EvolvixServer {
public:
    EvolvixServer();
    
    ~EvolvixServer();
    
    void Start();

private:
	static size_t currentQuestID;

	zmq::context_t context;

	zmq::socket_t frontSock;

    QuestStorage questStorage;

	Redis_TS_Means_Dataset dataset;

	void handleMessage(zmq::socket_t& sock);

	Message getMessage(zmq::socket_t& sock);

	void reply(Message message);

	void flushMessageParts(zmq::socket_t& sock);

	void sendErrReply(const std::string& err, Message message);

	void runQuest();
};
}

#endif //EVOLVIX_SERVER_H
