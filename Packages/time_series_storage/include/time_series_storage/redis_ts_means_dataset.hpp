#ifndef REDIS_TS_MEANS_DATASET_H
#define REDIS_TS_MEANS_DATASET_H

#include <time_series_storage/redis_ts_dataset.hpp>

namespace evolvix {
class Redis_TS_Means_Dataset : public Redis_TS_Dataset {
public:
    Redis_TS_Means_Dataset();

    virtual ~Redis_TS_Means_Dataset();
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Times(const std::string& Quest_ID,
			  const std::string& Part_Name,
			  const size_t TS_ID);
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Amounts_At_Time(const std::string& Quest_ID,
						const std::string& Part_Name,
						const double Time);
    
    virtual const evolvix::Data_Proxy<double>*
    Get_Amounts_For_TS(const std::string&,
					   const std::string& Part_Name,
					   const size_t TS_ID);
    
protected:
    virtual void Store_Data(const std::string& Quest_ID,
						    const std::string& Part_Name,
                            const char* Time,
                            const char* Amount);
    
    virtual bool Validate_Time(const std::string& Part_Name,
                       		   const char* Time_Buf);
    
    virtual void Validate_Data_Before_New_TS();
    
private:
    //map from part name to number of data points added
    std::unordered_map<std::string, size_t> Num_Data_Points_Added;
};
}
#endif //REDIS_TS_MEANS_DATASET_H
