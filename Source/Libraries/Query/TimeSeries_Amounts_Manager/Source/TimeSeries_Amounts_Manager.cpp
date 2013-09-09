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
    bool Pair = false;
    WaitforNext = false;
    size_t TSR_ID = 0;
    for (Evolvix::TimeSeries_ID Current_TimeSeries = 0; Current_TimeSeries < TS_rpar.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(); Current_TimeSeries++){
        for(Evolvix::Part_ID Observed_Part = 0; Observed_Part < TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries); Observed_Part++){
            if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries) == -1.0e100 && TS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries) == 1.0e100){
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_NoLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Accuracy(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(Current_TimeSeries),
                    TSR_ID,
                    *this)));
            } else {
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_PartLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part),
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
                    TSR_ID,
                    *this)));
            }
            if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries)) Pair = !Pair;
            if(!Pair){
                if(!TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries)) {
                TS_Files[TSR_ID] = TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries), TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries), TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)))));
                    
                    *TS_container(TS_Files[TSR_ID]).get() << "Time" << "\t" << TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << std::endl;
                  
                } else {
                TS_Files[TSR_ID] = TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries), TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries), TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) + "_&_" + TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part+1)))));
                    
                    *TS_container(TS_Files[TSR_ID]).get() <<  TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part+1)) << "\t" << TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << std::endl;
                    
                    TSR_PhaseDiagrams.push_back(std::make_pair(Current_TimeSeries, std::make_pair(TSR_ID, TSR_ID+1)));
                }
            }
            TSR_ID++;
        }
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

std::string EQ::TimeSeries_Amounts_Manager::Name_File(size_t TS_ID_vpar, bool Flux, bool PhaseDiagram,  std::string Part_UserName_vpar) {
    
    std::stringstream TS_Name;
    TS_Name << "TS_";
    TS_Name << TS_ID_vpar;
    if(Flux){
        TS_Name << "_Flux_";
    } else {
        TS_Name << "_Amount_";
    }
    
    if(PhaseDiagram) TS_Name << "PhaseDiagram_";
    TS_Name<< Part_UserName_vpar << "_" << ".txt";
    
    return TS_Name.str().c_str();
}

void EQ::TimeSeries_Amounts_Manager::Print_Result(size_t TS_ID_vpar, size_t TSR_ID_vpar, double& ReportTime_rpar, double& ReportAmount_rpar){
    if(!TSR_PhaseDiagrams.empty()){
        for(size_t i = 0; i < TSR_PhaseDiagrams.size(); i++){
            if(TSR_PhaseDiagrams[i].first == TS_ID_vpar){
                if(TSR_PhaseDiagrams[i].second.first == TSR_ID_vpar || TSR_PhaseDiagrams[i].second.second == TSR_ID_vpar){
                    if(!WaitforNext){
                        WaitforNext = true;
                        PD_val = ReportAmount_rpar;
                        TSR_ID_old = TSR_ID_vpar;
                    } else {
                        WaitforNext = false;
                        if( TSR_ID_vpar < TSR_ID_old ){
                            *TS_container(TS_Files[TSR_ID_vpar]).get() << ReportAmount_rpar << "\t" << PD_val << std::endl;
                        } else {
                            *TS_container(TS_Files[TSR_ID_old]).get() << PD_val << "\t" << ReportAmount_rpar << std::endl;
                        }
                    }
                    return;
                }
            }
        }
    }
    *TS_container(TS_Files[TSR_ID_vpar]).get() << ReportTime_rpar << "\t" << ReportAmount_rpar << std::endl;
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