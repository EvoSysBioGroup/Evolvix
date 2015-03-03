#include <time_series_storage/redis_ts_means_dataset.hpp>

typedef evolvix::Redis_TS_Means_Dataset Redis_Means;

Redis_Means::Redis_TS_Means_Dataset() : Num_Data_Points_Added(0) {}

Redis_Means::~Redis_TS_Means_Dataset() {}

void Redis_Means::Store_Data(const std::string& Quest_ID,
							 const std::string& Part_Name,
                             const char* Time,
                             const char* Amount) {
    std::stringstream Stream;
    Stream << "RPUSH " << Quest_ID << ":" << Part_Name << ":" << Time << " " << Amount;
    Execute_Command_Append(Stream.str());
    Stream.str("");

    Stream << "SADD " << Quest_ID << ":Times:" << Part_Name << " " << Time;
    Execute_Command_Append(Stream.str());
    Stream.str("");

    Stream << "SADD " << Quest_ID << ":Parts " << Part_Name;
    Execute_Command_Append(Stream.str());
}

bool Redis_Means::Validate_Time(const std::string& Part_Name,
                                const char* Time_Buf) {
    bool Is_Valid = false;
    
    if(Current_TS_ID == 0) {
        if(Times[Part_Name].count(Time_Buf) == 0) {
            Is_Valid = true;
            Times[Part_Name].insert(Time_Buf);
        }
    } else {
        if(Times[Part_Name].count(Time_Buf) == 1) {
            Is_Valid = true;
        }
    }
    
    if(Is_Valid) {
        ++Num_Data_Points_Added[Part_Name];
    }
    
    return Is_Valid;
}

const evolvix::Data_Proxy<double>*
Redis_Means::Get_Times(const std::string& Quest_ID,
					   const std::string& Part_Name,
					   const size_t TS_ID) {
    //basically ignore TS_ID parameter; times are constant across time series
    if(TS_ID > Current_TS_ID) {
		throw MLMCExcept("Requested time series does not exist.");
	}
    
    LOG(DEBUGGING) << "Getting times for Quest_ID=" << Quest_ID
				   << " Part=" << Part_Name
				   << " TS_ID=" << TS_ID;

    std::stringstream Stream;
    Stream << "SMEMBERS " << Quest_ID << ":Times:" << Part_Name;

    redisReply* Reply_ptr = Execute_Command(Stream.str().c_str());
    assert(Reply_ptr && Reply_ptr->type == REDIS_REPLY_ARRAY);

    if(Reply_ptr->elements == 0) {
        std::stringstream Stream;
        Stream << "No times returned for part " << Part_Name << ".";
        throw MLMCExcept(Stream.str().c_str());
    }
 
    return new Redis_Data_Proxy<double>(Reply_ptr);
}
 
const evolvix::Data_Proxy<double>*
Redis_Means::Get_Amounts_At_Time(const std::string& Quest_ID,
								 const std::string& Part_Name,
                                 const double Time) {
    std::stringstream Stream;
    Stream << "LRANGE " << Quest_ID << ":" << Part_Name << ":" << Time << " 0 -1";
    redisReply* Reply_ptr = Execute_Command(Stream.str().c_str());

    assert(Reply_ptr->type == REDIS_REPLY_ARRAY);

    if(Reply_ptr->elements <= 0) {
        std::stringstream Stream;
        Stream << "No amounts returned for part " << Part_Name
        << " at time " << Time;
        throw MLMCExcept(Stream.str().c_str());
    }

    return new Redis_Data_Proxy<double>(Reply_ptr);
}

const evolvix::Data_Proxy<double>*
Redis_Means::Get_Amounts_For_TS(const std::string& Quest_ID,
								const std::string& Part_Name,
                                const size_t TS_ID) {
	return new Redis_Data_Proxy<double>(nullptr);
}

void Redis_Means::Validate_Data_Before_New_TS() {
    for(const auto& Name_Num_Pair : Num_Data_Points_Added) {
        if(Name_Num_Pair.second < Times[Name_Num_Pair.first].size()) {
            throw MLMCExcept("Not enough data added before call to New_TS().");
        }
        
        Num_Data_Points_Added[Name_Num_Pair.first] = 0;
    }
    Execute_Command_Append("INCR Max_TS_ID");
}
