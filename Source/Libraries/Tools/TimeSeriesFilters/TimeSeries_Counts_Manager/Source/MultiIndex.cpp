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
        
struct TSR__input {
    
    uint64_t PartID;
    uint64_t TSRID;
    int TSR_type;
    double Limit_Min;
    double Limit_Max;
    double Time_Min;
    double Time_Max;
    double Count_Min;
    double Count_Max;

    TSR__input(
            const uint64_t Part_ID_vpar,
            const uint64_t TSR_ID_vpar,
            const int TSR_type_vpar
            )
    :
    PartID      (Part_ID_vpar),
    TSRID       (TSR_ID_vpar),
    TSR_type    (TSR_type_vpar) {
    }

    TSR__input(
            const uint64_t Part_ID_vpar,
            const uint64_t TSR_ID_vpar,
            const int TSR_type_vpar,
            const double Limit_Min_vpar,
            const double Limit_Max_vpar
            )
    :
    PartID      (Part_ID_vpar),
    TSRID       (TSR_ID_vpar),
    TSR_type    (TSR_type_vpar),
    Limit_Min    (Limit_Min_vpar),
    Limit_Max    (Limit_Max_vpar) {
    }

    TSR__input(
            const uint64_t Part_ID_vpar,
            const uint64_t TSR_ID_vpar,
            const int TSR_type_vpar,
            const double Limit_Min_vpar,
            const double Limit_Max_vpar,
            const double Count_Min_vpar,
            const double Count_Max_vpar
            ) 
    :
        PartID         (Part_ID_vpar), 
        TSRID          (TSR_ID_vpar),
        TSR_type        (TSR_type_vpar), 
        Time_Min        (Limit_Min_vpar), 
        Time_Max        (Limit_Max_vpar), 
        Count_Min       (Count_Min_vpar),
        Count_Max       (Count_Max_vpar)
    {
    }
    
};

struct TSR_Input__PartID__tag {};

typedef boost::multi_index::multi_index_container<
    TSR__input,
    boost::multi_index::indexed_by<
         boost::multi_index::ordered_non_unique<
                boost::multi_index::tag<TSR_Input__PartID__tag>,  
                boost::multi_index::member<TSR__input, uint64_t, &TSR__input::PartID>
          >
     >
> TSR_set;

typedef TSR_set::nth_index<0>::type Multi_Parts_ByPartID_type; 

