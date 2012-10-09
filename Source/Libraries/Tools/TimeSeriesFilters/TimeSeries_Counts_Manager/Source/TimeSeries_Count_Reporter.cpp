/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"

TS_NoLimits_Reporter::TS_NoLimits_Reporter(uint64_t Part_ID_vpar, uint64_t TS_ID_vpar,  
        int Delta_type_vpar, double Delta_Count_vpar, double Time_Min_vpar, double Time_Max_vpar,
        const ModelAnalyzer_abstract& TSR_Model_rpar, TimeSeries_Counts_Manager& TSM_rpar) {
    TSM_ref = &TSM_rpar;
    Model_ref = &TSR_Model_rpar;
    Part_ID = Part_ID_vpar;
    TS_ID = TS_ID_vpar;
    Delta_type = Delta_type_vpar;
    Delta_Count = Delta_Count_vpar;
    TSReport_Limit_Min_Time = Time_Min_vpar;
    TSReport_Limit_Max_Time = Time_Max_vpar;

    if (TSReport_Limit_Min_Time == TSReport_Limit_Max_Time) {
        FixedTime = true; //Fix Count
    } else {
        FixedTime = false;
    }    
}

TS_NoLimits_Reporter::~TS_NoLimits_Reporter() {
}

void TS_NoLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    PartCounter_Current = Model_ref->Get_Part_Count(Part_ID);
    if(Within_Delta()){   
    TS_Report_Observation(Time_Global_Current_rpar, PartCounter_Current);
    PartCounter_LastTimeStep = PartCounter_Current;
    }    
}

void TS_NoLimits_Reporter::ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit) {
    Time_Global_Current = Time_Global_Current_rpar;
    Fetch_Values();
    TS_Report_Observation(TSReport_Limit, Interpolate(TSReport_Limit, Time_Global_Current, Time_LastTimeStep,
            PartCounter_Current, PartCounter_LastTimeStep));
}

inline void TS_NoLimits_Reporter::TS_Report_Observation(double ReportTime, double ReportCount) {
    TSM_ref->Print_Result(TS_ID, ReportTime, ReportCount);
}

inline void TS_NoLimits_Reporter::Fetch_Values() {
    PartCounter_LastTimeStep = Model_ref->Get_Part_Count_PreviousTimeStep(Part_ID);
    Time_LastTimeStep = Model_ref->Get_Time_PreviousTimeStep();
    PartCounter_Current = Model_ref->Get_Part_Count(Part_ID);    
}

inline bool TS_NoLimits_Reporter::Within_Delta(){
    switch(Delta_type){
        case 0:// ABSOLUTE
            if(Delta_Count <= fabs (fabs (PartCounter_LastTimeStep)- fabs (PartCounter_Current))){
                return true;
            } else {
               return false;}
            break;
            
        case 1: //RELATIVE
            if(PartCounter_LastTimeStep == 0 || Delta_Count <= fabs(PartCounter_LastTimeStep - PartCounter_Current)/fabs(PartCounter_LastTimeStep)){
               return true;
            } else {
                return false;}
            break;
            
        case 2:// EOM
              if(PartCounter_Current/PartCounter_LastTimeStep <= 0 || Delta_Count <= log (PartCounter_Current/PartCounter_LastTimeStep)){
                  return true;
              } else {
                  return false;}
            break;
    }
    
}

double TS_NoLimits_Reporter::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

// PART LIMITS

TS_PartLimits_Reporter::TS_PartLimits_Reporter(uint64_t Part_ID_vpar, uint64_t TS_ID_vpar, 
        int Delta_type_vpar, double Delta_Count_vpar,
        double Time_Min_vpar, double Time_Max_vpar,
        double Count_Min_vpar, double Count_Max_vpar,
        const ModelAnalyzer_abstract& TSR_Model_rpar, TimeSeries_Counts_Manager& TSM_rpar)
: TS_NoLimits_Reporter(Part_ID_vpar, TS_ID_vpar, Delta_type_vpar, Delta_Count_vpar, Time_Min_vpar, Time_Max_vpar, 
        TSR_Model_rpar, TSM_rpar) {
    
    Active_Reporting = false;
    TSReport_Limit_Min_Count = Count_Min_vpar;
    TSReport_Limit_Max_Count = Count_Max_vpar;
     
    if (TSReport_Limit_Min_Count == TSReport_Limit_Max_Count) {
        FixedCount = true; //Fix Count
    } else {
        FixedCount = false;
    }
    
}

void TS_PartLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    Time_Global_Current = Time_Global_Current_rpar;
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, Model_ref->Get_Part_Count(Part_ID))) {
        if (Active_Reporting) {
            TS_NoLimits_Reporter::Report_Count(Time_Global_Current);
        } else {
            ReportingRegion_Count(TSReport_Limit_Max_Count, TSReport_Limit_Min_Count, true); // Reports Enter Region
           TS_NoLimits_Reporter::Report_Count(Time_Global_Current);
        }
    } else {
        if (Active_Reporting) {
            ReportingRegion_Count(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, false); // Reports Exit Region
        }
    }
    if (FixedCount) { // Fix Count type
        ReportingRegion_Count(TSReport_Limit_Min_Count, TSReport_Limit_Min_Count, false);
    }

}

void TS_PartLimits_Reporter::ReportingRegion_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active) {
    Fetch_Values();
    double inter;
    if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimeStep, TSReport_Limit_a)) {
        inter = Interpolate(TSReport_Limit_a, PartCounter_LastTimeStep, PartCounter_Current, Time_LastTimeStep, Time_Global_Current);
        TS_Report_Observation(inter, TSReport_Limit_a);
    }
    else if (Is_Within_Limits(PartCounter_LastTimeStep, PartCounter_Current, TSReport_Limit_b)) {
        inter = Interpolate(TSReport_Limit_b, PartCounter_Current, PartCounter_LastTimeStep, Time_Global_Current, Time_LastTimeStep);
        TS_Report_Observation(inter, TSReport_Limit_b);
    }
        Active_Reporting = active;
}

inline bool TS_PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}

void TS_PartLimits_Reporter::ReportRegion_Time(const double& Time_Global_Current_rpar, double TSReport_Limit){     
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, Model_ref->Get_Part_Count(Part_ID))){
        TS_NoLimits_Reporter::ReportRegion_Time(Time_Global_Current_rpar,TSReport_Limit);
    }
}

    
