/*
 * File:   MultiIndex.cpp
 * Author: Owner
 *
 * Created on September 24, 2012, 3:05 PM
 */

#include <list>
#include <string>


#if !defined(NDEBUG)
#define MULTIINDEX
#endif

struct TimeSeries_input {
    
    size_t Part_ID;
    std::string Part_UserName;
    std::string Part_UserIndex;
    size_t TS_ID;
    size_t TS_type;
    double StartTime;
    double EndTime;
    double LowerLimit_Value;
    double UpperLimit_Value;
    int ChangesExceeding_Measure;
    double ChangesExceeding_Limit_1;
    double ChangesExceeding_Limit_2;
    double ReportingTime_Interval;
    std::string Record_Counts_When_Crossing_Times;
    std::string Record_Times_When_Crossing_Counts;
    int File_Type;
    std::string File_Name;
    
    TimeSeries_input(
                     const size_t Part_ID_vpar,
                     const std::string Part_UserName_vpar,
                     const std::string Part_UserIndex_vpar,
                     const size_t TS_ID_vpar,
                     const size_t TS_type_vpar,
                     const double StartTime_vpar,
                     const double EndTime_vpar,
                     const double LowerLimit_Value_vpar,
                     const double UpperLimit_Value_vpar,
                     const int ChangesExceeding_Measure_vpar,
                     const double ChangesExceeding_Limit_1_vpar,
                     const double ChangesExceeding_Limit_2_vpar,
                     const double ReportingTime_Interval_vpar,
                     const std::string Record_Counts_When_Crossing_Times_vpar,
                     const std::string Record_Times_When_Crossing_Counts_vpar,
                     const int File_Type_vpar,
                     const std::string File_Name_vpar
                     )
    :
    Part_ID (Part_ID_vpar),
    Part_UserName (Part_UserName_vpar),
    Part_UserIndex(Part_UserIndex_vpar),
    TS_ID (TS_ID_vpar),
    TS_type (TS_type_vpar),
    StartTime (StartTime_vpar),
    EndTime (EndTime_vpar),
    LowerLimit_Value (LowerLimit_Value_vpar),
    UpperLimit_Value (UpperLimit_Value_vpar),
    ChangesExceeding_Measure (ChangesExceeding_Measure_vpar),
    ChangesExceeding_Limit_1 (ChangesExceeding_Limit_1_vpar),
    ChangesExceeding_Limit_2 (ChangesExceeding_Limit_2_vpar),
    ReportingTime_Interval (ReportingTime_Interval_vpar),
    Record_Counts_When_Crossing_Times (Record_Counts_When_Crossing_Times_vpar),
    Record_Times_When_Crossing_Counts (Record_Times_When_Crossing_Counts_vpar),
    File_Type (File_Type_vpar),
    File_Name (File_Name_vpar)
    {
    }
};

typedef std::list<TimeSeries_input> TS_set;