/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"


TS_NoLimits_Reporter::TS_NoLimits_Reporter(uint64_t PartID_vpar, uint64_t TSID_vpar,
        const ModelAnalyzer_abstract& TSR_Model_rpar){  
    Model_ref= &TSR_Model_rpar;
    Part_ID = PartID_vpar;
    TSR_ID = TSID_vpar;
    ReportData.resize(2);
}

TS_NoLimits_Reporter::TS_NoLimits_Reporter(uint64_t ID_vpar, uint64_t TSID_vpar, double Time_Min_vpar, double Time_Max_vpar, 
            const ModelAnalyzer_abstract& TSR_Model_rpar){
    TSReport_Limit_Min_Time = Time_Min_vpar;
    TSReport_Limit_Max_Time = Time_Max_vpar;
    Model_ref= &TSR_Model_rpar;
    Part_ID = ID_vpar;
    TSR_ID = TSID_vpar;
    ReportData.resize(2);
}

TS_NoLimits_Reporter::~TS_NoLimits_Reporter() {
}

void TS_NoLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    TS_Report_Point(Time_Global_Current_rpar, Model_ref->Get_Part_Counter(Part_ID));
}

void TS_NoLimits_Reporter::ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit){    
    Time_Global_Current = Time_Global_Current_rpar;
    Fetch_Values();
    TS_Report_Point(TSReport_Limit, Interpolate(TSReport_Limit, Time_Global_Current, Time_LastTimeStep, 
            PartCounter_Current, PartCounter_LastTimeStep));
}

void TS_NoLimits_Reporter::TS_Report_Point(double ReportTime, double ReportPart) {
    ReportData[0].push_back(ReportTime);
    ReportData[1].push_back(ReportPart);
}

double TS_NoLimits_Reporter::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

void TS_NoLimits_Reporter::Fetch_Values() {
    PartCounter_LastTimeStep = Model_ref->Get_Part_Counter_LastTimeStep(Part_ID);
    Time_LastTimeStep = Model_ref->Get_Time_LastTimeStep();
    PartCounter_Current = Model_ref->Get_Part_Counter(Part_ID);
}

void TS_NoLimits_Reporter::print_csv(const std::string& TSR_Filename) {
    std::ofstream fp(TSR_Filename.c_str());
    for (int j = 0; j < ReportData[0].size(); j++) {
        fp << ReportData[0][j] << " " << ReportData[1][j] << std::endl;
    }
    fp.close();
}

// PART LIMITS

TS_PartLimits_Reporter::TS_PartLimits_Reporter(uint64_t ID_vpar, uint64_t TSID_vpar,
        double Count_Min_vpar, double Count_Max_vpar,
        const ModelAnalyzer_abstract& TSR_Model_rpar)
: TS_NoLimits_Reporter(ID_vpar, TSID_vpar, TSR_Model_rpar) {
    Active_Reporting.push_back(false);
    TSReport_Limit_Min_Count = Count_Min_vpar;
    TSReport_Limit_Max_Count = Count_Max_vpar;
    
    if (TSReport_Limit_Min_Count == TSReport_Limit_Max_Count) {
        Active_Reporting.push_back(true); //Fix Count
    } else {
        Active_Reporting.push_back(false);
    }
}

TS_PartLimits_Reporter::TS_PartLimits_Reporter(uint64_t ID_vpar, uint64_t TSID_vpar,
        double Time_Min_vpar, double Time_Max_vpar,
        double Count_Min_vpar, double Count_Max_vpar,
        const ModelAnalyzer_abstract& TSR_Model_rpar)
: TS_NoLimits_Reporter(ID_vpar, TSID_vpar, Time_Min_vpar, Time_Max_vpar, TSR_Model_rpar) {
    Active_Reporting.push_back(false);
    TSReport_Limit_Min_Count = Count_Min_vpar;
    TSReport_Limit_Max_Count = Count_Max_vpar;
}

void TS_PartLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    Time_Global_Current = Time_Global_Current_rpar;
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, Model_ref->Get_Part_Counter(Part_ID))) {
        if (Active_Reporting[0]) {
            TS_Report_Point(Time_Global_Current, Model_ref->Get_Part_Counter(Part_ID));
        } else {
            ReportingRegion_Count(TSReport_Limit_Max_Count, TSReport_Limit_Min_Count, true); // Reports Enter Region
            TS_Report_Point(Time_Global_Current, PartCounter_Current);
        }
    } else {
        if (Active_Reporting[0]) {
            ReportingRegion_Count(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, false); // Reports Exit Region
        }
    }
    if (Active_Reporting[1]) { // Fix Count type
        ReportingRegion_Count(TSReport_Limit_Min_Count, TSReport_Limit_Min_Count, false);
    }

    
}

void TS_PartLimits_Reporter::ReportingRegion_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active) {
    Fetch_Values();
    double inter;
    if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimeStep, TSReport_Limit_a)) {
        inter = Interpolate(TSReport_Limit_a, PartCounter_LastTimeStep, PartCounter_Current, Time_LastTimeStep, Time_Global_Current);
        TS_Report_Point(inter, TSReport_Limit_a);
    }
    else if (Is_Within_Limits(PartCounter_LastTimeStep, PartCounter_Current, TSReport_Limit_b)) {
        inter = Interpolate(TSReport_Limit_b, PartCounter_Current, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep);
        TS_Report_Point(inter, TSReport_Limit_b);
    }
        Active_Reporting[0] = active;
}

bool TS_PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}

void TS_PartLimits_Reporter::ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit){     
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, Model_ref->Get_Part_Counter(Part_ID))){
        TS_NoLimits_Reporter::ReportRegion_Time(Time_Global_Current_rpar,TSReport_Limit);
    }
}