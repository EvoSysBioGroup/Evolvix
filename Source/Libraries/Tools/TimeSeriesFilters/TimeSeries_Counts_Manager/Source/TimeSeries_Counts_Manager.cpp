/* 
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

TimeSeries_Counts_Manager::TimeSeries_Counts_Manager(const ModelAnalyzer_abstract& Model_rpar, TS_set& TSR_rpar) {
    Model_ref = &Model_rpar;
    const Multi_Parts_ByPartID_type& Parts_ByPartID_ref = TSR_rpar.get < 0 > ();
    int64_t TS_ID = -1;
    for (TS_set::iterator it = Parts_ByPartID_ref.begin();
            it != Parts_ByPartID_ref.end();
            it++) {
        switch (it->TSR_type) {
            case 0:
                TSR_Time_Inactive_heap.push(TSR_ptr(new TS_NoLimits_Reporter(it->Part_ID, it->TS_ID, 
                        it->Delta_type, it->Delta_Count, it->Time_Min, it->Time_Max, Model_rpar, *this)));
                break;
            case 1:
                TSR_Time_Inactive_heap.push(TSR_ptr(new TS_PartLimits_Reporter(it->Part_ID, it->TS_ID,
                        it->Delta_type, it->Delta_Count, it->Time_Min, it->Time_Max, 
                        it->Count_Min, it->Count_Max,
                        Model_rpar, *this)));                    
                break;
        }     
        if(it->TS_ID != TS_ID){
            TS_ID = it->TS_ID;
            TS_Files.push_back(TS_container(new std::ofstream(Name_File(TS_ID, it->Part_ID).c_str())));
        }
    }
}
    
TimeSeries_Counts_Manager::~TimeSeries_Counts_Manager() {
}

void TimeSeries_Counts_Manager::Report_Requested_Counts(const double& Time_Global_Current_rpar) {

    while (!TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()) {
        TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top());
        TSR_Time_Inactive_heap.top()->ReportRegion_Time(Time_Global_Current_rpar,
                TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time());
        TSR_Time_Inactive_heap.pop();
    }

    while (!TSR_Time_Active_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time()) {
       
        if(!TSR_Time_Active_heap.top()->Get_FixedTime()){
        TSR_Time_Active_heap.top()->ReportRegion_Time(Time_Global_Current_rpar,
                TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time());
        }        
        TSR_Time_Active_heap.pop();
    }
    
    for (TSR_Active_heap::iterator it = TSR_Time_Active_heap.begin(); it != TSR_Time_Active_heap.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar);
    }

}

std::string TimeSeries_Counts_Manager::Name_File(uint64_t TS_ID_vpar, uint64_t Part_ID_vpar) {
    std::string TS_Name = "TimeSeries_TS_ID-";
    std::stringstream string_TS_ID;
    string_TS_ID << TS_ID_vpar;
    std::stringstream string_Part_ID;
    string_Part_ID << Part_ID_vpar;
    std::string mystr = string_TS_ID.str() + "-Part_ID-" + string_Part_ID.str() + ".txt";
    std::string TS_Filename = TS_Name + mystr;
    return TS_Filename;
}

void TimeSeries_Counts_Manager::Print_Result(uint64_t TS_ID_vpar, 
        double& ReportTime_rpar, double& ReportCount_rpar){
    *TS_container(TS_Files.at(TS_ID_vpar)).get() << ReportTime_rpar << "\t" << ReportCount_rpar << std::endl;   
}

/*
double TimeSeries_Counts_Manager::Get_Part_Count(const uint64_t Part_ID_vpar, bool Time_Step){
    if(Time_Step){
     return Model_ref->Get_Part_Count(Part_ID_vpar);   
    } else {
     return Model_ref->Get_Part_Count_PreviousTimeStep(Part_ID_vpar);
    }
}*/

//double TimeSeries_Counts_Manager::Get_Time_PreviousTimeStep(){
  //  return Model_ref->Get_Time_PreviousTimeStep();
