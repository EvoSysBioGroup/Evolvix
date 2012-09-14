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


class TimeSeries_Counts_Manager;
class ModelAnalyzer_abstract;
class TimeSeries_Count_Reporter {

public:

    TimeSeries_Count_Reporter(uint64_t& ID_rpar, int& type_rpar);
    TimeSeries_Count_Reporter(double& Time_Min_rpar, double& Time_Max_rpar, uint64_t& ID_rpar, int& type_rpar);     
    ~TimeSeries_Count_Reporter();
    void Initialize(uint64_t ID_vpar);
    int Get_Part_ID() const {return Part_ID;} 
    int Get_TS_Type() const {return TS_Type;}
    void Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar);
    void Time_Limit_Routine();
    
    void Set_TSReport_Limit_Min_Time(double value) { TSReport_Limit_Min_Time = value;}
    void Set_TSReport_Limit_Max_Time(double value) { TSReport_Limit_Max_Time = value;}
    void Set_TSReport_Limit_Min_Count(double value) { TSReport_Limit_Min_Count = value;}
    void Set_TSReport_Limit_Max_Count(double value) { TSReport_Limit_Max_Count = value;}    

    double Get_TSReport_Limit_Min_Time() const { return TSReport_Limit_Min_Time;}
    double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}
    double Get_TSReport_Limit_Min_Count() const { return TSReport_Limit_Min_Count;}
    double Get_TSReport_Limit_Max_Count() const { return TSReport_Limit_Max_Count;} 
    
    double Time_Global_Current;
    double PartCounter_Current;    
    double PartCounter_LastTimestep;
    double Time_LastTimestep;
    
    void Set_Time_Global_Current(double value) { Time_Global_Current = value;}
    void Set_PartCounter_Current(double value) { PartCounter_Current = value;}
    void Set_Time_LastTimestep(double value) { Time_LastTimestep = value;}
    void Set_PartCounter_LastTimestep(double value) { PartCounter_LastTimestep = value;}    

    bool Active_Reporting;
    void print_csv(const std::string& TSR_Filename);
private:
    int TS_Type;
    uint64_t Part_ID;   

    
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;

    std::vector<double> TSReport_FixedTimes_Container;
    std::vector<double> TSReport_FixedParts_Container;

    std::vector<std::vector<double> > ReportData;

    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b);
    void ReportingRegion_Enter();
    void ReportingRegion_Exit();
    
    void TS_Report_Point(double ReportTime, double ReportPart);
    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);

    
};


#endif	/* TIMESERIESCOUNTREPORTER_H */

