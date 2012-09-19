/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"

TimeSeries_Count_Reporter::TimeSeries_Count_Reporter(uint64_t& ID_rpar, int& type_rpar) {
    
    TS_Type = type_rpar;
    Part_ID = ID_rpar;
    Active_Reporting = false;
    
    ReportData.resize(2);
}

TimeSeries_Count_Reporter::~TimeSeries_Count_Reporter() {
}

void TimeSeries_Count_Reporter::Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar) {

    TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
}

void TimeSeries_Count_Reporter::TS_Report_Point(double ReportTime, double ReportPart) {
    ReportData[0].push_back(ReportTime);
    ReportData[1].push_back(ReportPart);
}

void TimeSeries_Count_Reporter::print_csv(const std::string& TSR_Filename) {

    std::ofstream fp(TSR_Filename.c_str());

    for (int j = 0; j < ReportData[0].size(); j++) {
        fp << ReportData[0][j] << " " << ReportData[1][j] << std::endl;
    }
    fp.close();
}

double TimeSeries_Count_Reporter::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

void TimeSeries_Count_Reporter::Store_Values(const ModelAnalyzer_abstract& TSR_Model_rpar) {

    PartCounter_LastTimeStep = TSR_Model_rpar.Get_Part_Counter_LastTimeStep(Part_ID);
    Time_LastTimeStep = TSR_Model_rpar.Get_Time_LastTimeStep();
    PartCounter_Current = TSR_Model_rpar.Get_Part_Counter(Part_ID);

}


// TIME LIMITS

TimeLimits_Reporter::TimeLimits_Reporter(uint64_t& ID_rpar, int& type_rpar, double& Time_Min_rpar, double& Time_Max_rpar)
: TimeSeries_Count_Reporter(ID_rpar, type_rpar) {

    TSReport_Limit_Min_Time = Time_Min_rpar;
    TSReport_Limit_Max_Time = Time_Max_rpar;

}

void TimeLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar) {

    if (Active_Reporting) {
        TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
    } else {
        Time_Global_Current = Time_Global_Current_rpar;

        Store_Values(TSR_Model_rpar);
        ReportingRegion_Time(TSReport_Limit_Min_Time); // Reports Enter Region
        TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
        Active_Reporting = true;
    }
}

void TimeLimits_Reporter::ReportingRegion_Time(double TSReport_Limit) {

    double inter = Interpolate(TSReport_Limit, Time_Global_Current, Time_LastTimeStep, PartCounter_Current, PartCounter_LastTimeStep);
    TS_Report_Point(TSReport_Limit, inter);
}

void TimeLimits_Reporter::Reporting_Exit(const ModelAnalyzer_abstract& TSR_Model_rpar) {

    if (Active_Reporting = true) {
        Store_Values(TSR_Model_rpar);
        ReportingRegion_Time(TSReport_Limit_Max_Time);
        Active_Reporting = false;
    }
}

// PART LIMITS

PartLimits_Reporter::PartLimits_Reporter(uint64_t& ID_rpar, int& type_rpar, double& Count_Min_rpar, double& Count_Max_rpar)
: TimeSeries_Count_Reporter(ID_rpar, type_rpar) {

    TSReport_Limit_Min_Count = Count_Min_rpar;
    TSReport_Limit_Max_Count = Count_Max_rpar;
}

void PartLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar) {

    if (Active_Reporting) {
        TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
    } else {
        Time_Global_Current = Time_Global_Current_rpar;

        Store_Values(TSR_Model_rpar);
        ReportingRegionPart_Enter(); // Reports Enter Region
        TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
        Active_Reporting = true;
    }
}

void PartLimits_Reporter::ReportingRegionPart_Enter() {
    double inter;
    if (Is_Within_Limits(PartCounter_LastTimeStep, PartCounter_Current, TSReport_Limit_Min_Count) == true) {
        inter = Interpolate(TSReport_Limit_Min_Count, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep, PartCounter_Current);
        TS_Report_Point(inter, TSReport_Limit_Min_Count);
    } else if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimeStep, TSReport_Limit_Max_Count) == true) {
        inter = Interpolate(TSReport_Limit_Max_Count, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep, PartCounter_Current);
        TS_Report_Point(inter, TSReport_Limit_Max_Count);
    }

}

void PartLimits_Reporter::ReportingRegionPart_Exit() {
    double inter;
    if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimeStep, TSReport_Limit_Min_Count) == true) {
        inter = Interpolate(TSReport_Limit_Min_Count, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep, PartCounter_Current);
        TS_Report_Point(inter, TSReport_Limit_Min_Count);
    }
    if (Is_Within_Limits(PartCounter_LastTimeStep, PartCounter_Current, TSReport_Limit_Max_Count) == true) {
        inter = Interpolate(TSReport_Limit_Max_Count, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep, PartCounter_Current);
        TS_Report_Point(inter, TSReport_Limit_Max_Count);
    }
}

bool PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}