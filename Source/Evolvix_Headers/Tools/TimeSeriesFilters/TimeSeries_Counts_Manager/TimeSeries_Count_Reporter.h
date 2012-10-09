/* 
 * File:   TimeSeriesReporter.h
 * Author: Iratxo Flores Lorca
 *
 * Created on July 10, 2012, 10:04 PM
 */

#ifndef TIMESERIESCOUNTREPORTER_H
#define	TIMESERIESCOUNTREPORTER_H

#include <fstream>
#include <vector>
#include <math.h>

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"


class ModelAnalyzer_abstract;
class TimeSeries_Counts_Manager;

// NO LIMITS REPORTER
class TS_NoLimits_Reporter {

public:
    TS_NoLimits_Reporter(uint64_t Part_ID_vpar, uint64_t TS_ID_vpar, int Delta_type_vpar, double Delta_Count_vpar, 
    double Time_Min_vpar, double Time_Max_vpar, 
            const ModelAnalyzer_abstract& TSR_Model_rpar, TimeSeries_Counts_Manager& TSM_rpar); 
    ~TS_NoLimits_Reporter();
    
    uint64_t Get_Part_ID() const {return Part_ID;}
    uint64_t Get_TSR_ID() const {return TS_ID;} 
    virtual void Report_Count(const double& Time_Global_Current_rpar);    
    virtual void ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit) ;   
    double Get_TSReport_Limit_Min_Time() const { return TSReport_Limit_Min_Time;}
    double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}  
    bool Get_FixedTime() const { return FixedTime;}

protected:
    bool test;
    bool Active_Reporting;
    bool FixedTime;
    bool FixedCount;
   
    const ModelAnalyzer_abstract* Model_ref;
    TimeSeries_Counts_Manager* TSM_ref;   
    uint64_t Part_ID;  
    uint64_t TS_ID;
    int Delta_type;
    double Delta_Count;
    double Time_Global_Current;
    double PartCounter_Current;    
    double PartCounter_LastTimeStep;
    double Time_LastTimeStep;    
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    
    inline void TS_Report_Observation(double ReportTime_vpar, double ReportCount_vpar);
    inline void Fetch_Values();
    inline bool Within_Delta();
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
            double NextPoint_b, double LastPoint_b);  
};

// PART LIMITS REPORTER
class TS_PartLimits_Reporter : public TS_NoLimits_Reporter {
public:
    TS_PartLimits_Reporter(uint64_t ID_vpar, uint64_t TSRID_vpar, int Delta_type_vpar, double Delta_Count_vpar,
            double Time_Min_vpar, double Time_Max_vpar,
            double Count_Min_vpar, double Count_Max_vpar,
            const ModelAnalyzer_abstract& TSR_Model_rpar,
            TimeSeries_Counts_Manager& TSM_rpar);
    void Report_Count(const double& Time_Global_Current_rpar);
    void ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit);
protected:
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    void ReportingRegion_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
    inline bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
   
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

