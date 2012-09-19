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

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"



class ModelAnalyzer_abstract;
class TimeLimits_Reporter;
class PartLimits_Reporter;
class TimePartLimits_Reporter;

class TimeSeries_Count_Reporter {

public:

    TimeSeries_Count_Reporter(uint64_t& ID_rpar, int& type_rpar);
   
    ~TimeSeries_Count_Reporter();
    int Get_Part_ID() const {return Part_ID;} 
    int Get_TS_Type() const {return TS_Type;}
    virtual void Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar);
    void print_csv(const std::string& TSR_Filename);
    
    virtual double Get_TSReport_Limit_Min_Time() const { return EXIT_FAILURE;}
    virtual double Get_TSReport_Limit_Max_Time() const { return EXIT_FAILURE;}
    virtual void Reporting_Exit(const ModelAnalyzer_abstract& TSR_Model_rpar){EXIT_FAILURE;}
protected:
          
    int TS_Type;
    uint64_t Part_ID;  
    bool Active_Reporting;
    
    double Time_Global_Current;
    double PartCounter_Current;    
    double PartCounter_LastTimeStep;
    double Time_LastTimeStep;
   
    std::vector<std::vector<double> > ReportData;

    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b);    
    void TS_Report_Point(double ReportTime, double ReportPart);
    void Store_Values(const ModelAnalyzer_abstract& TSR_Model_rpar);

};
//TIME LIMITS REPORTER
class TimeLimits_Reporter : public TimeSeries_Count_Reporter
{
public:
    TimeLimits_Reporter(uint64_t& ID_rpar, int& type_rpar, double& Time_Min_rpar, double& Time_Max_rpar);
    
    virtual void Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar);
    virtual double Get_TSReport_Limit_Min_Time() const { return TSReport_Limit_Min_Time;}
    virtual double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}
    virtual void Reporting_Exit(const ModelAnalyzer_abstract& TSR_Model_rpar);
    
protected:
    void ReportingRegion_Time(double TSReport_Limit);  
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;

};

// PART LIMITS REPORTER

class PartLimits_Reporter : public TimeSeries_Count_Reporter
{
public:
    PartLimits_Reporter(uint64_t& ID_rpar, int& type_rpar, double& Count_Min_rpar, double& Count_Max_rpar);
    virtual void Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar);
protected:

    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    void ReportingRegionPart_Enter();
    void ReportingRegionPart_Exit(); 
    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
 

};

class TimePartLimits_Reporter : 
public TimeLimits_Reporter, public PartLimits_Reporter
{
public:
protected:
    
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

