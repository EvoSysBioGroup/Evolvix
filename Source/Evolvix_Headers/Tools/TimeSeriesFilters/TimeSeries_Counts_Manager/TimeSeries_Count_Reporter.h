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
#include "boost/dynamic_bitset.hpp"

typedef boost::dynamic_bitset<> bit;
class ModelAnalyzer_abstract;

// NO LIMITS REPORTER
class TS_NoLimits_Reporter {

public:
    TS_NoLimits_Reporter(uint64_t ID_vpar, uint64_t TSRID_vpar, const ModelAnalyzer_abstract& TSR_Model_rpar);
    TS_NoLimits_Reporter(uint64_t ID_vpar, uint64_t TSRID_vpar, double Time_Min_vpar, double Time_Max_vpar, 
            const ModelAnalyzer_abstract& TSR_Model_rpar); 
    ~TS_NoLimits_Reporter();
    
    uint64_t Get_Part_ID() const {return Part_ID;}
    uint64_t Get_TSR_ID() const {return TSR_ID;} 
    void print_csv(const std::string& TSR_Filename);
    virtual void Report_Count(const double& Time_Global_Current_rpar);    
    virtual void ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit) ;   
    double Get_TSReport_Limit_Min_Time() const { return TSReport_Limit_Min_Time;}
    double Get_TSReport_Limit_Max_Time() const { return TSReport_Limit_Max_Time;}    
    protected:
    bit Active_Reporting;
    const ModelAnalyzer_abstract* Model_ref;         
    uint64_t Part_ID;  
    uint64_t TSR_ID;
    double Time_Global_Current;
    double PartCounter_Current;    
    double PartCounter_LastTimeStep;
    double Time_LastTimeStep;    
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    std::vector<std::vector<double> > ReportData;
    
    void TS_Report_Point(double ReportTime, double ReportPart);
    void Fetch_Values();
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
            double NextPoint_b, double LastPoint_b);  
};

// PART LIMITS REPORTER
class TS_PartLimits_Reporter : public TS_NoLimits_Reporter {
public:
    TS_PartLimits_Reporter(uint64_t ID_vpar, uint64_t TSRID_vpar,
            double Count_Min_vpar, double Count_Max_vpar,
            const ModelAnalyzer_abstract& TSR_Model_rpar);
    TS_PartLimits_Reporter(uint64_t ID_vpar, uint64_t TSRID_vpar,
            double Time_Min_vpar, double Time_Max_vpar,
            double Count_Min_vpar, double Count_Max_vpar,
            const ModelAnalyzer_abstract& TSR_Model_rpar);
    void Report_Count(const double& Time_Global_Current_rpar);
    void ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit);
protected:
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    void ReportingRegion_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

