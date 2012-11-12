/* 
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

TimeSeries__Counts_Manager::TimeSeries__Counts_Manager() {
}
    
TimeSeries__Counts_Manager::~TimeSeries__Counts_Manager() {
}

void TimeSeries__Counts_Manager::Initialize(ModelAnalyzer_abstract& Model_rpar, TS_set& TS_rpar) {
    
    Model_ref = &Model_rpar;
    const Multi_Parts_ByPartID_type& Parts_ByPartID_ref = TS_rpar.get < 0 > ();
    int64_t TS_ID = -1;
    for (TS_set::iterator it = Parts_ByPartID_ref.begin();
            it != Parts_ByPartID_ref.end();
            it++) {
        switch (it->TS_type) {
            case 0:
                TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries__NoLimits_Reporter(it->Part_ID, it->TS_ID, 
                        it->StartTime, it->EndTime, 
                        it->ChangesExceeding_Measure, it->ChangesExceeding_Limit_1, it->ChangesExceeding_Limit_2,
                        it->ReportingTime_Interval, 
                        it->Record_Values_When_Crossing_Times,
                        *this)));
                break;
            case 1:
                TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries__PartLimits_Reporter(it->Part_ID, it->TS_ID,
                        it->StartTime, it->EndTime,
                        it->LowerLimit_Value, it->UpperLimit_Value,
                        it->ChangesExceeding_Measure, it->ChangesExceeding_Limit_1, it->ChangesExceeding_Limit_2,
                        it->ReportingTime_Interval, 
                        it->Record_Values_When_Crossing_Times,
                        *this)));                 
                break;
        }     
        if(it->TS_ID != TS_ID){
            TS_ID = it->TS_ID;
            TS_Files.push_back(TS_container(new std::ofstream(Name_File(TS_ID, it->Part_ID).c_str())));
        }
    }    
}

void TimeSeries__Counts_Manager::Report_Requested_Counts(const double& Time_Global_Current_rpar) {

    while (!TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()) {


        if (TSR_Time_Inactive_heap.top()->Get_StepTime_mode()) {
            TSR_Time_Inactive_heap.top()->StepTime_Activity(true);
            TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top());
        }

        if (TSR_Time_Inactive_heap.top()->Push_Next_Time()) {
            TSR_Time_Inactive_heap.increase(TSR_Time_Inactive_heap.push(TSR_Time_Inactive_heap.top()));
          //  TSR_Time_Inactive_heap.top()->FixedTime_Activity();
        }
        
        TSR_Time_Inactive_heap.pop();

    }

    while (!TSR_Time_Active_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time()) {

        TSR_Time_Active_heap.top()->StepTime_Activity(false);
        TSR_Time_Active_heap.pop();
    }

    for (TSR_Active_heap::iterator it = TSR_Time_Active_heap.begin(); it != TSR_Time_Active_heap.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar);
    }

    Time_LastTimeStep = Time_Global_Current_rpar;
}

std::string TimeSeries__Counts_Manager::Name_File(uint64_t TS_ID_vpar, uint64_t Part_ID_vpar) {
    std::string TS_Name = "TimeSeries_TS_ID-";
    std::stringstream string_TS_ID;
    string_TS_ID << TS_ID_vpar;
    std::stringstream string_Part_ID;
    string_Part_ID << Part_ID_vpar;
    std::string mystr = string_TS_ID.str() + "-Part_ID-" + string_Part_ID.str() + ".txt";
    std::string TS_Filename = TS_Name + mystr;
    return TS_Filename;
}

void TimeSeries__Counts_Manager::Print_Result(uint64_t TS_ID_vpar, 
        double& ReportTime_rpar, double& ReportCount_rpar){
    *TS_container(TS_Files.at(TS_ID_vpar)).get() << ReportTime_rpar << "\t" << ReportCount_rpar << std::endl;   
}


double TimeSeries__Counts_Manager::Get_Part_Count(const uint64_t Part_ID_vpar){
            return Model_ref->Get_Part_Count(Part_ID_vpar);
}

double TimeSeries__Counts_Manager::Get_Part_Count_PreviousTimeStep(const uint64_t Part_ID_vpar){
            return Model_ref->Get_Part_Count_PreviousTimeStep(Part_ID_vpar);
}

double TimeSeries__Counts_Manager::Get_Interpolated_Time(const uint64_t Part_ID_vpar, double Fixed_Value_vpar){
            return Model_ref->Get_Interpolated_Time(Part_ID_vpar, Fixed_Value_vpar);
}

double TimeSeries__Counts_Manager::Get_Interpolated_Count(const uint64_t Part_ID_vpar, double Fixed_Value_vpar){
            return Model_ref->Get_Interpolated_Count(Part_ID_vpar, Fixed_Value_vpar);
}