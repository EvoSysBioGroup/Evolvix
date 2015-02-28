#ifndef TS_DATASET_H
#define TS_DATASET_H

#include <time_series_storage/mlmc_except.hpp>
#include <time_series_storage/evolvix_logger.hpp>
#include <time_series_storage/redis_data_proxy.hpp>

#ifdef _WIN32
	#define snprintf(buf, count, format, ...) _snprintf_s(buf, count, count, format, __VA_ARGS__)
#endif

#define STR_VALUE(arg) #arg
#define FUNCTION_NAME(name) STR_VALUE(name)
#define FLT_SIZE 6
#define FLT_STR "%." FUNCTION_NAME(FLT_SIZE) "g"

namespace evolvix {
class TS_Dataset {
public:
    TS_Dataset() : Current_TS_ID(0) {}

    virtual ~TS_Dataset() {}
    
    inline virtual void Add_Data(const std::string& Quest_ID,
								 const std::string& Part_Name,
                                 const double Time,
                                 const double Amount) {
		if(Time < 0 || Part_Name == "" || Amount < 0) {
			std::stringstream Stream;
			Stream << "Added invalid data."
				   << "Time: " << Time
				   << "  Part: " << Part_Name
				   << "  Amount: " << Amount;
			throw MLMCExcept(Stream.str().c_str());
		}

        assert(Time >= 0);
        assert(Part_Name != "");
        assert(Amount >= 0);
        
        LOG(DEBUGGING) << "Add_Data:"
				   << " Quest_ID=" << Quest_ID
                   << " Time=" << Time
                   << " Part_Name=" << Part_Name
                   << " Amount=" << Amount;
        
        const int n_bytes = FLT_SIZE + 5;
        int bytes;
        char Time_Buf[n_bytes];
        char Amount_Buf[n_bytes];
        
        bytes = snprintf(Time_Buf, n_bytes, FLT_STR, Time);
        assert(bytes <= n_bytes || bytes < 0);
        
        bytes = snprintf(Amount_Buf, n_bytes, FLT_STR, Amount);
        assert(bytes <= n_bytes || bytes < 0);
        
        if(! Validate_Time(Part_Name, Time_Buf)) {
            std::stringstream Stream;
            Stream << "Added an invalid time: " << Time;
            throw MLMCExcept(Stream.str().c_str());
        }
        
        Store_Data(Quest_ID, Part_Name, Time_Buf, Amount_Buf);
    };
    
    virtual void New_TS() {
        LOG(DEBUGGING) << "Added a new time series to the dataset.";
        Validate_Data_Before_New_TS();
        ++Current_TS_ID;
    };
    
    virtual const evolvix::Data_Proxy<size_t>*
    Get_Max_TS_ID() = 0;
    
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
    Get_Part_Names(const std::string& Quest_ID) = 0;
    
	virtual void clear() {
        std::cout << "SUPERCLASS!!!!!" << std::endl;
    };

protected:
    size_t Current_TS_ID;
    
    virtual void Store_Data(const std::string& Quest_ID,
						    const std::string& Part_Name,
                            const char* Time,
                            const char* Amount) = 0;
    
    virtual bool Validate_Time(const std::string& Part_Name,
                               const char* Time_Buf) = 0;
    
    virtual void Validate_Data_Before_New_TS() = 0;
};
}
#endif //TS_DATASET_H
