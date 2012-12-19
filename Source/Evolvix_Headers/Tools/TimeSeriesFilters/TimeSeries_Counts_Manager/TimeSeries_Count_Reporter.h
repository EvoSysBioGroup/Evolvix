/* 
 * File:   TimeSeriesReporter.h
 * Author: Iratxo Flores Lorca
 *
 * Created on July 10, 2012, 10:04 PM
 */

#ifndef TIMESERIESCOUNTREPORTER_H
#define	TIMESERIESCOUNTREPORTER_H


#include <math.h>
#include <cstring>
#include <string>
#include <queue>
#include <utility>
#include <vector>
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

class TimeSeries_Counts_Manager;


template< typename FirstType, typename SecondType >
struct PairComparator {
    bool operator()( const std::pair<FirstType, SecondType>& p1,
                    const std::pair<FirstType, SecondType>& p2 ) const {
        
        return p1.second > p2.second;
        }
};

typedef std::priority_queue< std::pair<int, double>, std::vector<std::pair<int, double> >, PairComparator<int, double> > PQ;

// NO LIMITS REPORTER
class TimeSeries_NoLimits_Reporter {

public:
    TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
            double StartTime_vpar, double EndTime_vpar,
            int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
            double ReportingTime_Interval_vpar,
            std::string Record_Counts_When_Crossing_Times_vpar,
            TimeSeries_Counts_Manager& TSM_rpar);    
    
    virtual ~TimeSeries_NoLimits_Reporter();
    
    size_t Get_Part_ID() const {return Part_ID;}
    size_t Get_TS_ID() const {return TS_ID;} 
    virtual void Report_Count(const double& Time_Global_Current_rpar);    
    virtual void Time_Activity() ;
    const double Get_TSC_Min_Time() const { return TSC_Min_Time.second;}
    const double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}
    
    const int Get_TSC_Min_Time_type() const { return TSC_Min_Time.first ;}
    
    inline void Update_Interval();
    bool Update_TSC();
  
    
protected:
    PQ TimePriority;
    
    bool Active_Part_Reporting;
    bool FixedCount;
    bool IntervalTime;
   
    TimeSeries_Counts_Manager* TSM_ref;   
    size_t Part_ID;  
    size_t TS_ID;
    int Delta_type;
    double Delta_Count;
    double ReportingTime_Interval;
    double PartCounter_Current;    
    double PartCounter_LastTimeStep;
    std::pair<int, double> TSC_Min_Time;
    std::pair<int, double> TSC_Max_Time;
    
    double TSReport_Limit_Max_Time;
    std::pair<int, double> Interval_time;
    
    inline void TS_Report_Observation(double ReportTime_vpar, double ReportCount_vpar);
    inline bool Within_Delta(); 
};

// PART LIMITS REPORTER
class TimeSeries_PartLimits_Reporter : public TimeSeries_NoLimits_Reporter {
public:
    virtual ~TimeSeries_PartLimits_Reporter();
    
    TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double StartTime_vpar, double EndTime_vpar,
        double LowerLimit_Value_vpar, double UpperLimit_Value_vpar,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Counts_When_Crossing_Times_vpar,
        std::string Record_Times_When_Crossing_Counts,
        TimeSeries_Counts_Manager& TSM_rpar);
    
    void Report_Count(const double& Time_Global_Current_rpar);
    void Time_Activity();
protected:
    std::vector<double> CountPriority;
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    void Observing_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
    inline bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
   
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

