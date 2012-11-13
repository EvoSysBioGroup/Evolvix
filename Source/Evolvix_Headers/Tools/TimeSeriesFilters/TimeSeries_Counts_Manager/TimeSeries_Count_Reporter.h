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

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

class TimeSeries_Counts_Manager;

// NO LIMITS REPORTER
class TimeSeries_NoLimits_Reporter {

public:
    TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
            double StartTime_vpar, double EndTime_vpar,
            int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
            double ReportingTime_Interval_vpar,
            std::string Record_Values_When_Crossing_Times_vpar,
            TimeSeries_Counts_Manager& TSM_rpar);    
    
    virtual ~TimeSeries_NoLimits_Reporter();
    
    size_t Get_Part_ID() const {return Part_ID;}
    size_t Get_TS_ID() const {return TS_ID;} 
    virtual void Report_Count(const double& Time_Global_Current_rpar);    
    virtual void StepTime_Activity(bool Activity_vpar) ;   
    const double Get_TSReport_Limit_Min_Time() const { return TSReport_Limit_Min_Time;}
    const double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}  
    bool Get_StepTime_mode() const { return StepTime;}
    bool Push_Next_Time();
    void FixedTime_Activity();
    bool Report_Interval();
    bool Report_FixedTime();

protected:
    bool Active_Reporting;
    bool FixedTime;
    bool FixedCount;
    bool IntervalTime;
    bool StepTime;
    bool Previous_Fixed_Time;
   
    TimeSeries_Counts_Manager* TSM_ref;   
    size_t Part_ID;  
    size_t TS_ID;
    int Delta_type;
    double Delta_Count;
    double ReportingTime_Interval;
    std::queue<double> FixedTimes_container;
    double PartCounter_Current;    
    double PartCounter_LastTimeStep;  
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    double Temp_interval_time;
    
    inline void TS_Report_Observation(double ReportTime_vpar, double ReportCount_vpar);
    inline bool Within_Delta(); 
};

// PART LIMITS REPORTER
class TimeSeries_PartLimits_Reporter : public TimeSeries_NoLimits_Reporter {
public:
    virtual ~TimeSeries_PartLimits_Reporter();
    
    TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double StartTime_vpar, double EndTime_vpar,
        double LowerLimit_Value, double UpperLimit_Value,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Values_When_Crossing_Times_vpar,
        TimeSeries_Counts_Manager& TSM_rpar);
    
    void Report_Count(const double& Time_Global_Current_rpar);
    void StepTime_Activity(bool Activity_vpar);
protected:
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    void Observing_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
    inline bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
   
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

