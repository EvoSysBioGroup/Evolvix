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
        std::string Record_Counts_When_Crossing_Times_vpar,
        TimeSeries_Counts_Manager& TSM_rpar) {

    Part_ID = Part_ID_vpar;
    TS_ID = TS_ID_vpar;
    TSReport_Limit_Max_Time = EndTime_vpar;    
    ReportingTime_Interval = ReportingTime_Interval_vpar;
    TSM_ref = &TSM_rpar;
    Delta_type = ChangesExceeding_Measure_vpar;
    Delta_Count = ChangesExceeding_Limit_1_vpar;
    
    if (ReportingTime_Interval_vpar == 0) {
        IntervalTime = false;
        if(EndTime_vpar != 0) {
        TSC_Min_Time = make_pair(0, StartTime_vpar); //StepTime
        TimePriority.push(make_pair(0, EndTime_vpar));
        TimePriority.push(TSC_Min_Time);
        }
        
    } else {
        IntervalTime = true;
        if(EndTime_vpar != 0) {
        Interval_time = make_pair(2, StartTime_vpar);
        TSC_Min_Time = Interval_time; //IntervalTime
        TimePriority.push(TSC_Min_Time);
        }
    }


    if (Record_Counts_When_Crossing_Times_vpar.size() != 0) {
        char * cstr, *p;
        cstr = new char[Record_Counts_When_Crossing_Times_vpar.size() + 1];
        strcpy(cstr, Record_Counts_When_Crossing_Times_vpar.c_str());
        p = strtok(cstr, ",");
        while (p != NULL) {
            TimePriority.push(make_pair(1, atof(p))); //Fixed
            p = strtok(NULL, ",");
        }
        
        TSC_Min_Time = TimePriority.top();
    }
    
}

TimeSeries_NoLimits_Reporter::~TimeSeries_NoLimits_Reporter() {
}


bool TimeSeries_NoLimits_Reporter::Update_TSC() {
    
    TimePriority.pop();
    if (IntervalTime) { //Interval
        Update_Interval();
    }
    
    if (!TimePriority.empty()) {
        TSC_Min_Time = TimePriority.top();
        return true;
    } else {
        return false;
    }
}

inline void TimeSeries_NoLimits_Reporter::Update_Interval() {
    
    if ((Interval_time.second + ReportingTime_Interval) <= TSReport_Limit_Max_Time) {
        Interval_time.second += ReportingTime_Interval;
        TimePriority.push(Interval_time);
    }
}

void TimeSeries_NoLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    PartCounter_Current = TSM_ref->Get_Part_Count(Part_ID);
    if(Within_Delta()){   
    TS_Report_Observation(Time_Global_Current_rpar, PartCounter_Current);
    PartCounter_LastTimeStep = PartCounter_Current;
    }    
}


void TimeSeries_NoLimits_Reporter::Time_Activity() {
    TS_Report_Observation(TSC_Min_Time.second, TSM_ref->Get_Interpolated_Count(Part_ID, TSC_Min_Time.second));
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
        double LowerLimit_Value_vpar, double UpperLimit_Value_vpar,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Counts_When_Crossing_Times_vpar,
        std::string Record_Times_When_Crossing_Counts,
        TimeSeries_Counts_Manager& TSM_rpar)
: TimeSeries_NoLimits_Reporter(Part_ID_vpar, TS_ID_vpar,
        StartTime_vpar, EndTime_vpar,
        ChangesExceeding_Measure_vpar, ChangesExceeding_Limit_1_vpar, ChangesExceeding_Limit_2_vpar,
        ReportingTime_Interval_vpar,
        Record_Counts_When_Crossing_Times_vpar,
        TSM_rpar){
    
    TSReport_Limit_Min_Count = LowerLimit_Value_vpar;
    TSReport_Limit_Max_Count = UpperLimit_Value_vpar;
    /*
    if (EndTime_vpar == 0){
        if(IntervalTime){
            Interval_time = make_pair(2, StartTime_vpar);
            TSC_Min_Time = Interval_time;
        } else {
            TSC_Min_Time = make_pair(0, StartTime_vpar);
        }
        TSReport_Limit_Max_Time = 1.79769e+307;
        TimePriority.push(TSC_Min_Time);
    }
    */
    
    FixedCount = false;
    Active_Part_Reporting = false;
    
    if (Record_Times_When_Crossing_Counts.size() != 0) {
        FixedCount = true; 
        char * cstr, *p;
        cstr = new char[Record_Times_When_Crossing_Counts.size() + 1];
        strcpy(cstr, Record_Times_When_Crossing_Counts.c_str());
        p = strtok(cstr, ",");
        while (p != NULL) {
            CountPriority.push_back(atof(p)); //Fixed
            p = strtok(NULL, ",");
        }
    }
}

TimeSeries_PartLimits_Reporter::~TimeSeries_PartLimits_Reporter() {}

void TimeSeries_PartLimits_Reporter::Report_Count(const double& Time_Global_Current_rpar) {
    if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, TSM_ref->Get_Part_Count(Part_ID))) {
        if (!Active_Part_Reporting) {
            Observing_Count(TSReport_Limit_Max_Count, TSReport_Limit_Min_Count, true); // Reports Enter Region
        }
        TimeSeries_NoLimits_Reporter::Report_Count(Time_Global_Current_rpar);

    } else if (Active_Part_Reporting) {
        Observing_Count(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, false); // Reports Exit Region

    } else if (FixedCount) { // Fix Count type
        for(std::vector<double>::iterator it = CountPriority.begin(); it != CountPriority.end(); it++){
        Observing_Count(*it, *it, false);
        }
    }
}

void TimeSeries_PartLimits_Reporter::Observing_Count(double TSReport_Count_Limit_a, double TSReport_Count_Limit_b, bool active) {

    if (Is_Within_Limits(TSM_ref->Get_Part_Count(Part_ID) , TSM_ref->Get_Part_Count_PreviousTimeStep(Part_ID), TSReport_Count_Limit_a)) {
        TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Count_Limit_a), TSReport_Count_Limit_a);
    } else if (Is_Within_Limits(TSM_ref->Get_Part_Count_PreviousTimeStep(Part_ID), TSM_ref->Get_Part_Count(Part_ID), TSReport_Count_Limit_b)) {
        TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Count_Limit_b), TSReport_Count_Limit_b);
    }
    Active_Part_Reporting = active;
}

void TimeSeries_PartLimits_Reporter::Time_Activity(){

    switch(TSC_Min_Time.first){
        case 0:
            if (Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, TSM_ref->Get_Part_Count(Part_ID))){
                TimeSeries_NoLimits_Reporter::Time_Activity();
            }
            break;
        case 1:
            TimeSeries_NoLimits_Reporter::Time_Activity();
            break;
        case 2:
            if(Is_Within_Limits(TSReport_Limit_Min_Count, TSReport_Limit_Max_Count, TSM_ref->Get_Interpolated_Count(Part_ID, TSC_Min_Time.second))){
                TimeSeries_NoLimits_Reporter::Time_Activity();
            }
            break;
    }    

}

inline bool TimeSeries_PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}    

