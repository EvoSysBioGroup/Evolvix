/* 
 * File:   MultiIndex.cpp
 * Author: Owner
 * 
 * Created on September 24, 2012, 3:05 PM
 */

#include<boost/multi_index_container.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/identity.hpp>
#include <boost/multi_index/member.hpp> 

#if !defined(NDEBUG)
#define MULTIINDEX
#endif
        
struct TS_input {
    
    uint64_t Part_ID;
    uint64_t TS_ID;
    int TSR_type;
    int Delta_type;
    double Delta_Count;
    double Time_Min;
    double Time_Max;
    double Count_Min;
    double Count_Max;


    TS_input(
            const uint64_t Part_ID_vpar,
            const uint64_t TS_ID_vpar,
            const int TSR_type_vpar,
            const int Delta_type_vpar,
            const double Delta_Count_vpar,
            const double Time_Min_vpar,
            const double Time_Max_vpar
            )
    :
    Part_ID      (Part_ID_vpar),
    TS_ID       (TS_ID_vpar),
    TSR_type    (TSR_type_vpar),
    Delta_type  (Delta_type_vpar),
    Delta_Count (Delta_Count_vpar),
    Time_Min    (Time_Min_vpar),
    Time_Max    (Time_Max_vpar) 
    {
    }

    TS_input(
            const uint64_t Part_ID_vpar,
            const uint64_t TSR_ID_vpar,
            const int TSR_type_vpar,
            const int Delta_type_vpar,
            const double Delta_Count_vpar,            
            const double Time_Min_vpar,
            const double Time_Max_vpar,
            const double Count_Min_vpar,
            const double Count_Max_vpar
            ) 
    :
    Part_ID      (Part_ID_vpar),
    TS_ID       (TSR_ID_vpar),
    TSR_type    (TSR_type_vpar),
    Delta_type  (Delta_type_vpar),
    Delta_Count (Delta_Count_vpar),
    Time_Min    (Time_Min_vpar),
    Time_Max    (Time_Max_vpar),
    Count_Min   (Count_Min_vpar),
    Count_Max   (Count_Max_vpar)
    {
    }
    
};

struct TS_Input_PartID_tag {};
struct TS_Input_Limit_Min_tag{};

typedef boost::multi_index::multi_index_container<
    TS_input,
    boost::multi_index::indexed_by<
         boost::multi_index::ordered_non_unique<
                boost::multi_index::tag<TS_Input_PartID_tag>,  
                boost::multi_index::member<TS_input, uint64_t, &TS_input::Part_ID>
          >
     >
> TS_set;

typedef TS_set::nth_index<0>::type Multi_Parts_ByPartID_type; 