/*
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 *
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
namespace EQ = Evolvix::Query;

EQ::TimeSeries_Amounts_Manager::TimeSeries_Amounts_Manager() {
}

EQ::TimeSeries_Amounts_Manager::~TimeSeries_Amounts_Manager() {
}

void EQ::TimeSeries_Amounts_Manager::Initialize(const Evolvix::Internal_Rep::Interface_Output &TS_rpar) {

    for (TimeSeries_ID Current_TimeSeries = 0; Current_TimeSeries < TS_rpar.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(); Current_TimeSeries++){
        if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__Exists ( Current_TimeSeries )){
            if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries) == 0.123456 &&
               TS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries) == 0.123456){
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_NoLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries,0),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Accuracy(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(Current_TimeSeries),
                    *this)));
            } else {
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_PartLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, 0),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Accuracy(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Current_TimeSeries),
               *this)));
            }
        }
         
     TS_Files.push_back(TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, 0)), TS_rpar.Get_EIR__TimeSeriesAmountsManager__User_Name(Current_TimeSeries)).c_str())));
     
     *TS_container(TS_Files.back()).get() << "Time" << "\t" << TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, 0)) << std::endl;
 
     }


}

void EQ::TimeSeries_Amounts_Manager::Report_Requested_Amounts(const double& Time_Global_Current_rpar) {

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
        TSR_ptr(*it)->Report_Amount(Time_Global_Current_rpar);
    }
        
    Time_LastTimeStep = Time_Global_Current_rpar;
}

std::string EQ::TimeSeries_Amounts_Manager::Name_File(size_t TS_ID_vpar, std::string Part_UserName_vpar, std::string TS_UserName_vpar) {
    
    std::string TS_Name = "TSC_";
    std::stringstream string_TS_ID;
    string_TS_ID << TS_ID_vpar;
    std::stringstream string_Part_ID;
    std::string mystr = "_TS-ID-" + string_TS_ID.str() + "_.txt";
    std::string TS_Filename = TS_Name + TS_UserName_vpar + "_" + Part_UserName_vpar + mystr;
    
    return TS_Filename;
}

void EQ::TimeSeries_Amounts_Manager::Print_Result(size_t TS_ID_vpar,
                                             double& ReportTime_rpar, double& ReportAmount_rpar){
    *TS_container(TS_Files.at(TS_ID_vpar)).get() << ReportTime_rpar << "\t" << ReportAmount_rpar << std::endl;
}


double EQ::TimeSeries_Amounts_Manager::Get_Part_Amount(const size_t Part_ID_vpar){
    return Model_ref->Get_Part_Amount(Part_ID_vpar);
}

double EQ::TimeSeries_Amounts_Manager::Get_Part_Amount_PreviousTimeStep(const size_t Part_ID_vpar){
    return Model_ref->Get_Part_Amount_PreviousTimeStep(Part_ID_vpar);
}

double EQ::TimeSeries_Amounts_Manager::Get_Interpolated_Time(const size_t Part_ID_vpar, double Part_Amount_vpar){
    return Model_ref->Get_Interpolated_Time(Part_ID_vpar, Part_Amount_vpar);
}

double EQ::TimeSeries_Amounts_Manager::Get_Interpolated_Amount(const size_t Part_ID_vpar, double Time_vpar){
    return Model_ref->Get_Interpolated_Amount(Part_ID_vpar, Time_vpar);
}