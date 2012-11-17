/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"

TimeSeries_NoLimits_Reporter::TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double StartTime_vpar, double EndTime_vpar,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Values_When_Crossing_Times_vpar,
        TimeSeries_Counts_Manager& TSM_rpar) {

    Part_ID = Part_ID_vpar;
    TS_ID = TS_ID_vpar;
    TSReport_Limit_Min_Time = StartTime_vpar;
    TSReport_Limit_Max_Time = EndTime_vpar;    
    ReportingTime_Interval = ReportingTime_Interval_vpar;
    TSM_ref = &TSM_rpar;
    Delta_type = ChangesExceeding_Measure_vpar;
    Delta_Count = ChangesExceeding_Limit_1_vpar;


    if (ReportingTime_Interval_vpar == 0) {
        StepTime = true;
        IntervalTime = false;
    } else {
        IntervalTime = true;
            StepTime = false;
    }

    if (Record_Values_When_Crossing_Times_vpar.size() == 0) {
        FixedTime = false; //Fix Count
    } else {

        char * cstr, *p;
        cstr = new char[Record_Values_When_Crossing_Times_vpar.size() + 1];
        strcpy(cstr, Record_Values_When_Crossing_Times_vpar.c_str());
        p = strtok(cstr, ",");

        while (p != NULL) {
            FixedTimes_container.push(atof(p));
            p = strtok(NULL, ",");
        }
        FixedTime = true;

    }

    Previous_Fixed_Time = false;
}

TimeSeries_NoLimits_Reporter::~TimeSeries_NoLimits_Reporter() {
}

bool TimeSeries_NoLimits_Reporter::Push_Next_Time() {
    if (IntervalTime && FixedTime) {
        if (Previous_Fixed_Time) {
            Previous_Fixed_Time = false;
            TSReport_Limit_Min_Time = Temp_interval_time;
        }
        if ((TSReport_Limit_Min_Time + ReportingTime_Interval) < FixedTimes_container.front()) {
            return Report_Interval();           
        } else {
            Previous_Fixed_Time = true;
            Temp_interval_time = TSReport_Limit_Min_Time;
            return Report_FixedTime();
        }
        
    } else if (IntervalTime) {
        return Report_Interval();
    } else if (FixedTime) {
        return Report_FixedTime();
    } else return false;
}

bool TimeSeries_NoLimits_Reporter::Report_Interval() {
    if ((TSReport_Limit_Min_Time + ReportingTime_Interval) <= TSReport_Limit_Max_Time) {
        TSReport_Limit_Min_Time += ReportingTime_Interval;
        return true;
    } else {
        return false;
    }

}

bool TimeSeries_NoLimits_Reporter::Report_FixedTime() {
    if (!FixedTimes_container.empty()) {
        TSReport_Limit_Min_Time = FixedTimes_container.front();
        FixedTimes_container.pop();
        return true;
    } else {
        return false;
    }

}

void TimeSeries_NoLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    PartCounter_Current = TSM_ref->Get_Part_Count(Part_ID);
    if(Within_Delta()){   
    TS_Report_Observation(Time_Global_Current_rpar, PartCounter_Current);
    PartCounter_LastTimeStep = PartCounter_Current;
    }    
}

void TimeSeries_NoLimits_Reporter::StepTime_Activity(bool Activity_vpar) {
    if(Activity_vpar){
    TS_Report_Observation(TSReport_Limit_Min_Time, TSM_ref->Get_Interpolated_Count(Part_ID, TSReport_Limit_Min_Time));
    } else {
    TS_Report_Observation(TSReport_Limit_Max_Time, TSM_ref->Get_Interpolated_Count(Part_ID, TSReport_Limit_Max_Time));    
    }
}

void TimeSeries_NoLimits_Reporter::FixedTime_Activity() {
    TS_Report_Observation(TSReport_Limit_Min_Time, TSM_ref->Get_Interpolated_Count(Part_ID, TSReport_Limit_Min_Time));

}

inline void TimeSeries_NoLimits_Reporter::TS_Report_Observation(double ReportTime, double ReportCount) {
    TSM_ref->Print_Result(TS_ID, ReportTime, ReportCount);
}

inline bool TimeSeries_NoLimits_Reporter::Within_Delta(){
    switch(Delta_type){

        case 0: //RELATIVE
            if(PartCounter_LastTimeStep == 0 || Delta_Count <= fabs(PartCounter_LastTimeStep - PartCounter_Current)/fabs(PartCounter_LastTimeStep)){
               return true;
            } else {
                return false;}
            break;        
        case 1:// ABSOLUTE
            if(Delta_Count <= fabs (fabs (PartCounter_LastTimeStep)- fabs (PartCounter_Current))){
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
        default:
            return false;
    }   
}

// PART LIMITS

TimeSeries_PartLimits_Reporter::TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double StartTime_vpar, double EndTime_vpar,
        double LowerLimit_Value, double UpperLimit_Value,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Values_When_Crossing_Times_vpar,
        TimeSeries_Counts_Manager& TSM_rpar)
: TimeSeries_NoLimits_Reporter(Part_ID_vpar, TS_ID_vpar,
        StartTime_vpar, EndTime_vpar,
        ChangesExceeding_Measure_vpar, ChangesExceeding_Limit_1_vpar, ChangesExceeding_Limit_2_vpar,
        ReportingTime_Interval_vpar,
        Record_Values_When_Crossing_Times_vpar,
        TSM_rpar){
    
    Active_Reporting = false;
    TSReport_Limit_Min_Count = LowerLimit_Value;
    TSReport_Limit_Max_Count = UpperLimit_Value;
     
    if (TSReport_Limit_Min_Count == TSReport_Limit_Max_Count) {
        FixedCount = true; //Fix Count
    } else {
        FixedCount = false;
    }  
}

TimeSeries_PartLimits_Reporter::~TimeSeries_PartLimits_Reporter() {}

void TimeSeries_PartLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, TSM_ref->Get_Part_Count(Part_ID))) {
        if (!Active_Reporting) {
            Observing_Count(TSReport_Limit_Max_Count, TSReport_Limit_Min_Count, true); // Reports Enter Region
        }
        TimeSeries_NoLimits_Reporter::Report_Count(Time_Global_Current_rpar);

    } else if (Active_Reporting) {
        Observing_Count(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, false); // Reports Exit Region

    } else if (FixedCount) { // Fix Count type
        Observing_Count(TSReport_Limit_Min_Count, TSReport_Limit_Min_Count, false);
    }
}

void TimeSeries_PartLimits_Reporter::Observing_Count(double TSReport_Count_Limit_a, double TSReport_Count_Limit_b, bool active) {

    if (Is_Within_Limits(TSM_ref->Get_Part_Count(Part_ID) , TSM_ref->Get_Part_Count_PreviousTimeStep(Part_ID), TSReport_Count_Limit_a)) {
        TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Count_Limit_a), TSReport_Count_Limit_a);
    } else {
        TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Count_Limit_b), TSReport_Count_Limit_b);
    }
    Active_Reporting = active;
}

void TimeSeries_PartLimits_Reporter::StepTime_Activity(bool Activity_vpar){     
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, TSM_ref->Get_Part_Count(Part_ID))){
    TimeSeries_NoLimits_Reporter::StepTime_Activity(Activity_vpar);
    }
}

inline bool TimeSeries_PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}    

