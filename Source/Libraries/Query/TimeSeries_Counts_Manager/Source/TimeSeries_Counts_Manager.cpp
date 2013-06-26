/*
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 *
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
namespace EQ = Evolvix::Query;

EQ::TimeSeries_Counts_Manager::TimeSeries_Counts_Manager() {
}

EQ::TimeSeries_Counts_Manager::~TimeSeries_Counts_Manager() {
}

void EQ::TimeSeries_Counts_Manager::Initialize(const Internal_Rep::Interface &TS_rpar) {

    
    for (TimeSeries_ID Current_TimeSeries = 0; Current_TimeSeries < TS_rpar.Get_EIR__TimeSeriesCountManager__ID_Maximal(); Current_TimeSeries++){
        if(TS_rpar.Get_EIR__TimeSeriesCountManager__Exists ( Current_TimeSeries )){
            switch (TS_rpar.Get_EIR__TimeSeriesCountManager__TS_type(Current_TimeSeries)){
                case 0:
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_NoLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Part_ID(Current_TimeSeries),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Time_Stop(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ReportingTime_Interval(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times(Current_TimeSeries),
                    *this)));
                break;
                case 1:
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_PartLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Part_ID(Current_TimeSeries),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Time_Stop(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__LowerLimit_Value(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__UpperLimit_Value(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__ReportingTime_Interval(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times(Current_TimeSeries),
               *this)));
                break;
                
            }
        }
         
     TS_Files.push_back(TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__Part__Memo_ID (Current_TimeSeries), TS_rpar.Get_EIR__Part__User_Index(Current_TimeSeries)).c_str())));
     
     *TS_container(TS_Files.back()).get() << "Time" << "\t" << TS_rpar.Get_EIR__Part__Memo_ID (Current_TimeSeries) << std::endl;
 
     }


}

void EQ::TimeSeries_Counts_Manager::Report_Requested_Counts(const double& Time_Global_Current_rpar) {
    
    while (!TSR_Time_Inactive_heap.empty() &&
           Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSC_Min_Time()) {
        
        TSR_Time_Inactive_heap.top()->Time_Activity();
        
        if (TSR_Time_Inactive_heap.top()->Get_TSC_Min_Time_type() == 0) {
            TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top()); //StepTime
        }
        
        if(TSR_Time_Inactive_heap.top()->Update_TSC()) {
            TSR_Time_Inactive_heap.increase(TSR_Time_Inactive_heap.push(TSR_Time_Inactive_heap.top()));
        }
        
        TSR_Time_Inactive_heap.pop();
        
    }
    
    while (!TSR_Time_Active_heap.empty() &&
           Time_Global_Current_rpar > TSR_Time_Active_heap.top()->Get_TSC_Max_Time()) {
        TSR_Time_Active_heap.pop();
    }
    
    for (TSR_Active_heap::iterator it = TSR_Time_Active_heap.begin(); it != TSR_Time_Active_heap.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar);
    }
    
    Time_LastTimeStep = Time_Global_Current_rpar;
}

std::string EQ::TimeSeries_Counts_Manager::Name_File(size_t TS_ID_vpar, std::string Part_UserName_vpar, std::string Part_UserIndex_vpar) {
    
    std::string TS_Name = "TSC_";
    std::stringstream string_TS_ID;
    string_TS_ID << TS_ID_vpar;
    std::stringstream string_Part_ID;
    std::string mystr = "_TS-ID-" + string_TS_ID.str() + "_.txt";
    std::string TS_Filename = TS_Name + Part_UserIndex_vpar + "_" + Part_UserName_vpar + mystr;
    
    return TS_Filename;
}

void EQ::TimeSeries_Counts_Manager::Print_Result(size_t TS_ID_vpar,
                                             double& ReportTime_rpar, double& ReportCount_rpar){
    *TS_container(TS_Files.at(TS_ID_vpar)).get() << ReportTime_rpar << "\t" << ReportCount_rpar << std::endl;
}


double EQ::TimeSeries_Counts_Manager::Get_Part_Count(const size_t Part_ID_vpar){
    return Model_ref->Get_Part_Count(Part_ID_vpar);
}

double EQ::TimeSeries_Counts_Manager::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar){
    return Model_ref->Get_Part_Count_PreviousTimeStep(Part_ID_vpar);
}

double EQ::TimeSeries_Counts_Manager::Get_Interpolated_Time(const size_t Part_ID_vpar, double Part_Count_vpar){
    return Model_ref->Get_Interpolated_Time(Part_ID_vpar, Part_Count_vpar);
}

double EQ::TimeSeries_Counts_Manager::Get_Interpolated_Count(const size_t Part_ID_vpar, double Time_vpar){
    return Model_ref->Get_Interpolated_Count(Part_ID_vpar, Time_vpar);
}