#ifndef REDIS_TS_DATASET_H
#define REDIS_TS_DATASET_H

#include <iostream>
//#include <unistd.h>
#include <sstream>
#include <fstream>
#include <chrono>
#include <thread>
//#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unordered_set>
#include <unordered_map>

#include <hiredis/hiredis.h>

#include <time_series_storage/ts_dataset.hpp>
#include <time_series_storage/redis_data_proxy.hpp>

#define MAX_CMD_SIZE 200

namespace evolvix {
class Redis_TS_Dataset : public TS_Dataset {
public:
    Redis_TS_Dataset();

    virtual ~Redis_TS_Dataset();
    
    virtual const evolvix::Data_Proxy<size_t>*
    Get_Max_TS_ID();
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Times(const std::string& Quest_ID,
			  const std::string& Part_Name,
			  const size_t TS_ID) = 0;
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Amounts_At_Time(const std::string& Quest_ID,
						const std::string& Part_Name,
						const double Time) = 0;
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Amounts_For_TS(const std::string& Quest_ID,
					   const std::string& Part_Name,
					   const size_t TS_ID) = 0;
    
    virtual const evolvix::Data_Proxy<std::string>*
    Get_Part_Names(const std::string& Quest_ID);

	virtual void clear(); 

protected:
    const char* Host_IP = "127.0.0.1";

    int Port = 6379;
    
    const char* Unix_Sock = "/tmp/redis.sock";
    
    redisContext* Context_ptr;
    
    static const size_t Max_Appended = 300;
    
    size_t Num_Cmds_Appended;
    
    //map from part name to a set of times
    std::unordered_map<std::string, std::unordered_set<std::string>> Times;
    
    virtual void Store_Data(const std::string& Quest_ID,
						    const std::string& Part_Name,
                            const char* Time,
                            const char* Amount) = 0;
    
    virtual bool Validate_Time(const std::string& Part_Name,
                               const char* Time_Buf) = 0;
    
    virtual void Validate_Data_Before_New_TS() = 0;

    void Connect_To_DB(time_t Timeout_Sec);
    
    redisReply* Execute_Command(const char* Cmd);
    
    void Execute_Command_Append(const std::string& Cmd);
    
    void Check_Replies();
    
    char* Time_To_Str(const double Time);

private:
    Redis_TS_Dataset(const Redis_TS_Dataset& Other);
};
}
#endif //REDIS_TS_DATASET_H
