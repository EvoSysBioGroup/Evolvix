#include <time_series_storage/redis_ts_dataset.hpp>

evolvix::Redis_TS_Dataset::Redis_TS_Dataset()
: Context_ptr(nullptr),
  Num_Cmds_Appended(0) {
    Connect_To_DB(2*1000); //2 sec timeout
    clear();
}

evolvix::Redis_TS_Dataset::~Redis_TS_Dataset() {
    Check_Replies();
    clear();
    redisFree(Context_ptr);
}

evolvix::Redis_TS_Dataset::Redis_TS_Dataset(const Redis_TS_Dataset& Other) {
    throw MLMCExcept("Do not use the dataset copy constructor.");
}

void evolvix::Redis_TS_Dataset::Connect_To_DB(time_t Timeout_msec) {
    using namespace std::chrono;
    
    LOG(INFO) << "Connecting to the database. Will timeout in "
              << (double)Timeout_msec/1000 << " seconds.";

    time_point<system_clock> Stop;
    Stop = system_clock::now() + milliseconds(Timeout_msec);
    
    milliseconds Sleep_Dur(100); //wait 0.1 seconds between connection attempts

    while(system_clock::now() < Stop) {
        LOG(INFO) << "Attempting connection to the database server...";
        
		#ifdef __unix__
			Context_ptr = redisConnectUnix(Unix_Sock);
		#else
			Context_ptr = redisConnect(Host_IP, Port);
		#endif

        if(Context_ptr != nullptr) {
            if(! Context_ptr->err) {
                break; //success
            }
            redisFree(Context_ptr);
        }
        
        std::this_thread::sleep_for(Sleep_Dur);
    }

    if(Context_ptr == NULL || Context_ptr->err) {
        if(Context_ptr == NULL) {
            throw MLMCExcept("Could not get pointer to redis context.");
        } else {
            std::stringstream Stream;
            Stream << "Could not connect to the redis database. "
                   << "Check that redis-server is in your PATH." << std::endl
                   << "More info: " << Context_ptr->errstr;
            throw MLMCExcept(Stream.str().c_str());
        }
    }

    //successful connection
    LOG(INFO) << "Connected to the database server.";
}

const evolvix::Data_Proxy<size_t>*
evolvix::Redis_TS_Dataset::Get_Max_TS_ID() {
    LOG(INFO) << "Getting the max time series ID from the dataset.";
    
    redisReply* Reply_ptr = Execute_Command("GET Max_TS_ID");
    assert(Reply_ptr->type == REDIS_REPLY_STRING);
    return new Redis_Data_Proxy<size_t>(Reply_ptr);
}

const evolvix::Data_Proxy<std::string>*
evolvix::Redis_TS_Dataset::Get_Part_Names(const std::string& Quest_ID) {
    LOG(INFO) << "Getting part names from the dataset.";
   	std::stringstream Stream;
    Stream << "SMEMBERS " << Quest_ID << ":Parts";	
    //todo: make sure this function has all necessary asserts and checks
    redisReply* Reply_ptr = Execute_Command(Stream.str().c_str());
    
    assert(Reply_ptr->type == REDIS_REPLY_ARRAY);
    
    if(Reply_ptr->elements <= 0) {
        throw MLMCExcept("No part names returned.");
    }
    
    return new Redis_Data_Proxy<std::string>(Reply_ptr);
}

void evolvix::Redis_TS_Dataset::clear() {
	Execute_Command("FLUSHDB");
	Check_Replies();
}

redisReply* evolvix::Redis_TS_Dataset::Execute_Command(const char* Cmd) {
    LOG(DEBUGGING) << "Executing a redis command: " << Cmd;
    
    Check_Replies();
    
    redisReply* Reply_ptr;
    Reply_ptr = (redisReply*)redisCommand(Context_ptr, Cmd);
    
    if(Reply_ptr == nullptr || Reply_ptr->type == REDIS_REPLY_ERROR) {
        std::stringstream Stream;
        Stream << "Error executing a redis command." << std::endl
               << "Command: " << Cmd;
        
        if(Reply_ptr != nullptr) {
            Stream << std::endl <<  "Error: " << Reply_ptr->str;
            freeReplyObject(Reply_ptr);
        }
        
        throw MLMCExcept(Stream.str().c_str());
    }
    
    return Reply_ptr;
}

void evolvix::Redis_TS_Dataset::Execute_Command_Append(const std::string& Cmd) {
    LOG(DEBUGGING) << "Appending a redis command to the output buffer: " << Cmd;
    
    redisAppendCommand(Context_ptr, Cmd.c_str());
    ++Num_Cmds_Appended;
    assert(Num_Cmds_Appended <= Max_Appended);
    
    if(Num_Cmds_Appended == Max_Appended) {
        Check_Replies();
    }
}

//need to be able to flush output buffer when a "Get_Data" function is called
void evolvix::Redis_TS_Dataset::Check_Replies() {
    LOG(DEBUGGING) << "Flushing the redis output buffer and checking replies.";
    
    redisReply* Reply_ptr;
    int err;
    
    for(size_t i = 0; i < Num_Cmds_Appended; ++i) {
        err = redisGetReply(Context_ptr, (void**)&Reply_ptr);
        
        if(err == REDIS_OK) {
            freeReplyObject(Reply_ptr);
        } else {
            std::stringstream Stream;
            Stream << "Error receiving reply from a redis command.";
            
            if(Reply_ptr != nullptr) {
                Stream << std::endl <<  "Error: " << Reply_ptr->str;
                freeReplyObject(Reply_ptr);
            }
            
            throw MLMCExcept(Stream.str().c_str());
        }
    }
    
    Num_Cmds_Appended = 0;
}
