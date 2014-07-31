#include <mlmc/evolvix_server.hpp>

using namespace evolvix;

size_t EvolvixServer::currentQuestID = 0;

EvolvixServer::EvolvixServer()
: context(1),
  frontSock(context, ZMQ_ROUTER) {
	s_catch_signals(); 
	int mandatory = 1;
	frontSock.setsockopt(ZMQ_ROUTER_MANDATORY, &mandatory, sizeof(mandatory));
    frontSock.bind("tcp://*:5555");
	LOG(DEBUGGING) << "bound server's frontend socket to tcp://*:5555";
}

EvolvixServer::~EvolvixServer() {}

void EvolvixServer::Start() {
	LOG(INFO) << "starting the Evolvix server";

    while(true) {
		//this ctrl-c check should be at the top of the loop
		//in case "continue" is called repeatedly. Otherwise it might be skipped.
		try {
			if(s_interrupted) {
				LOG(WARNING) << "interrupted";	
				break;
			}
			handleMessage(frontSock);
		} catch(...) {
			std::cout << "unhandled error" << std::endl;
			#ifdef DEBUG
				throw MLMCExcept("unhandled error");
			#endif
		}
	}
}

void EvolvixServer::handleMessage(zmq::socket_t& sock) {
	LOG(DEBUGGING) << "waiting for the next message";
	Message message;

	try {
		message.load(&sock);
		const std::string& functionID = message.getFunctionID();
		Message reply = message.constructReply();	

		if(functionID == "conn") {
			LOG(INFO) << "client connected";
			reply.send();
		} else if(functionID == "ping") {
			LOG(INFO) << "pinged by client";
			reply.send();
		} else if(functionID == "createQuest") {
			LOG(INFO) << "creating a quest";
            QuestSecurityToken token = questStorage.createQuest(message.getString("userName"),
                                                                message.getString("questName"));
            token.serialize(&reply);
			reply.send();
		} else if(functionID == "updateQuest") {
			LOG(INFO) << "updating a quest";
			QuestSecurityToken token;
			token.deserialize(message);
			questStorage.updateQuest(token, message.getString("content"));
			reply.send();
		} else if(functionID == "getQuest") {
			LOG(INFO) << "getting a quest";
			QuestSecurityToken token;
			token.deserialize(message);
			reply.addData("content", questStorage.getQuest(token));
			reply.send();
		} else if(functionID == "runQuest") {
			LOG(INFO) << "run quest";
			QuestSecurityToken token;
			token.deserialize(message);
            std::string runID = questStorage.addQuestRun(token);
			reply.addData("runID", runID);
			reply.send();
		} else {
			std::stringstream Stream;
			Stream << "received a message with an unknown functionID: " << functionID;
			throw MLMCExcept(Stream.str().c_str());
		}
	} catch(const std::exception& ex) {
		LOG(WARNING) << ex.what();	
		flushMessageParts(sock);
		sendErrReply(ex.what(), message);
	}

	LOG(DEBUGGING) << "done handling the message";
}

void EvolvixServer::flushMessageParts(zmq::socket_t& sock) {
	while(areMoreMessageParts(sock)) {
		try {
			recvStr(sock, true);
		} catch(const zmq::error_t& ex) {
			throw MLMCExcept("unable to flush the message parts");
		}
	}
}

void EvolvixServer::sendErrReply(const std::string& err,
					   			 Message message) {
	LOG(DEBUGGING) << "replying with an error message";
	try {
		Message errMessage = message.constructReply();
		errMessage.addData("err", err);	
		errMessage.send();
	} catch(const MLMCExcept& ex) {
		LOG(WARNING) << "Could not send the error message. " << ex.what();
		#ifdef DEBUG
			assert(false); //should always be able to send an error message
		#endif
	}	
}

void EvolvixServer::runQuest() {
	for(size_t i = 0; i < 10; ++i) {
		dataset.Add_Data(std::to_string(currentQuestID), "X", i, i);
	}

	dataset.New_TS();

	for(size_t i = 0; i < 10; ++i) {
		dataset.Add_Data(std::to_string(currentQuestID), "X", i, 2*i);
	}
}
