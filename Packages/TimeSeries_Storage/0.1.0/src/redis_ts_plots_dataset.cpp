#include <time_series_storage/redis_ts_plots_dataset.hpp>

typedef evolvix::Redis_TS_Plots_Dataset Redis_Plots;

Redis_Plots::Redis_TS_Plots_Dataset() {}

Redis_Plots::~Redis_TS_Plots_Dataset() {}

void Redis_Plots::Store_Data(const std::string& Quest_ID,
							 const std::string& Part_Name,
                             const char* Time,
                             const char* Amount) {
    
    std::stringstream Stream;
    Stream << "RPUSH " << Quest_ID << ":" << Part_Name << ":Amounts:" << Current_TS_ID << " " << Amount;
    Execute_Command_Append(Stream.str());
    Stream.str("");
    
    Stream << "RPUSH " << Quest_ID << ":" << Part_Name << ":Times:" << Current_TS_ID << " " << Time;
    Execute_Command_Append(Stream.str());
    Stream.str("");
    
    Stream << "SADD " << Quest_ID << ":Parts " << Part_Name;
    Execute_Command_Append(Stream.str());
}

bool Redis_Plots::Validate_Time(const std::string& Part_Name,
                                const char* Time) {
    if(Times[Part_Name].count(Time) == 0) {
        Times[Part_Name].insert(Time);
        return true;
    }
    return false;
}

const evolvix::Data_Proxy<double>*
Redis_Plots::Get_Times(const std::string& Quest_ID,
					   const std::string& Part_Name,
					   const size_t TS_ID) {
    if(TS_ID > Current_TS_ID) {
		throw MLMCExcept("Requested time series does not exist");
	}

    std::stringstream Stream;
    Stream << "LRANGE " << Quest_ID << ":" << Part_Name << ":Times:" << TS_ID << " 0 -1";
    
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
Redis_Plots::Get_Amounts_At_Time(const std::string& Quest_ID,
							     const std::string& Part_Name,
                         		 const double Time) {
    throw MLMCExcept("Unsupported function at this time");
}

const evolvix::Data_Proxy<double>*
Redis_Plots::Get_Amounts_For_TS(const std::string& Quest_ID,
								const std::string& Part_Name,
								const size_t TS_ID) {
    std::stringstream Stream;
    Stream << "LRANGE " << Quest_ID << ":" << Part_Name << ":Amounts:" << TS_ID << " 0 -1";
    redisReply* Reply_ptr = Execute_Command(Stream.str().c_str());
    
    assert(Reply_ptr->type == REDIS_REPLY_ARRAY);
    
    if(Reply_ptr->elements <= 0) {
        std::stringstream Stream;
        Stream << "No amounts returned for part " << Part_Name
        << " for time series ID " << TS_ID;
        throw MLMCExcept(Stream.str().c_str());
    }
    
    return new Redis_Data_Proxy<double>(Reply_ptr);
}

void Redis_Plots::Validate_Data_Before_New_TS() {
    for(auto& Map_Set_Pair : Times) {
        Map_Set_Pair.second.clear();
    }
    Execute_Command_Append("INCR Max_TS_ID");
}
