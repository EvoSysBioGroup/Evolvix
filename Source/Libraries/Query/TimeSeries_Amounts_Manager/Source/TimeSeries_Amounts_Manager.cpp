///
///  @file  TimeSeries_Amounts_Manager.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification,
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice,
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice,
///     this list of conditions and the following disclaimer in the documentation
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor
///     the names of other contributors to the project may be used to endorse or promote
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include <iomanip>

namespace EQ = Evolvix::Query;

EQ::TimeSeries_Amounts_Manager::TimeSeries_Amounts_Manager() {
}

EQ::TimeSeries_Amounts_Manager::~TimeSeries_Amounts_Manager() {
}

void EQ::TimeSeries_Amounts_Manager::Initialize(const Evolvix::Internal_Rep::Interface_Output &TS_rpar) {
    bool Pair = false;
    size_t TSR_ID = 0;
    for (Evolvix::TimeSeries_ID Current_TimeSeries = 0; Current_TimeSeries < TS_rpar.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(); Current_TimeSeries++){
        for(Evolvix::Part_ID Observed_Part = 0; Observed_Part < TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries); Observed_Part++){
            if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries) == -1.0e100 && TS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries) == 1.0e100 && TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Current_TimeSeries).size() == 0){
                    TSR_Time_Inactive_heap.push(TSR_ptr(new TimeSeries_NoLimits_Reporter(
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part),
                    Current_TimeSeries,
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TimeSeries),
                    (int)TS_rpar.Get_EIR__TimeSeriesAmountsManager__Accuracy(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries),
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
                    (int)TS_rpar.Get_EIR__TimeSeriesAmountsManager__Accuracy(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(Current_TimeSeries),
                    TS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Current_TimeSeries),
                    TSR_ID,
                    *this)));
            }
            if(!Pair){
                if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries) == 1 || !TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries)) {
                TS_Files[TSR_ID] = TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries), TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries), TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)))));
                    
                    *TS_container(TS_Files[TSR_ID]).get() << "Time" << "\t" << TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << std::endl;
                  
                } else {
                TS_Files[TSR_ID] = TS_container(new std::ofstream(Name_File(Current_TimeSeries, TS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries), TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries), TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) + "_&_" + TS_rpar.Get_EIR__Part__Memo_ID (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part+1)))));
                    
                    *TS_container(TS_Files[TSR_ID]).get() <<  TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << "\t" << TS_rpar.Get_EIR__Part__User_Name (TS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part+1)) << std::endl;
                    
                    TSR_PhaseDiagrams.push_back(std::make_pair(Current_TimeSeries, std::make_pair(TSR_ID, TSR_ID+1)));
                    PD_val.push_back(0);
                    WaitforNext.push_back(std::make_pair(false, -1));
                }
            }
            if(TS_rpar.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TimeSeries)) Pair = !Pair;
            TSR_ID++;
        }
    }

}

void EQ::TimeSeries_Amounts_Manager::Report_Requested_Amounts(const double& Time_Global_Current_rpar) {

    while (!TSR_Time_Inactive_heap.empty() &&
           Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSC_Min_Time()) {
        
        TSR_Time_Inactive_heap.top()->Time_Activity();
        
        if (TSR_Time_Inactive_heap.top()->Get_TSC_Min_Time_type() == 0 ) {
            TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top()); //Normal Time or FixedAmount with Interval Time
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
    bool its_a_PD = false;
    if(!TSR_PhaseDiagrams.empty()){
        for(size_t i = 0; i < TSR_PhaseDiagrams.size(); i++){
            if(TSR_PhaseDiagrams[i].first == TS_ID_vpar){
                its_a_PD = true;
                if(TSR_PhaseDiagrams[i].second.first == TSR_ID_vpar || TSR_PhaseDiagrams[i].second.second == TSR_ID_vpar){
                    if(!WaitforNext[i].first){
                        WaitforNext[i].first = true;
                        PD_val[i] = ReportAmount_rpar;
                        WaitforNext[i].second = (int)TSR_ID_vpar;
                    } else {
                        WaitforNext[i].first = false;
                        if( TSR_ID_vpar < WaitforNext[i].second ){
                            *TS_container(TS_Files[TSR_ID_vpar]).get() << std::fixed << std::setprecision(15) << ReportAmount_rpar << "\t" << PD_val[i] << std::endl;
                        } else {
                            *TS_container(TS_Files[WaitforNext[i].second]).get() << std::fixed << std::setprecision(15) << PD_val[i] << "\t" << ReportAmount_rpar << std::endl;
                        }
                    }
                }
            }
        }
    }
    if(!its_a_PD)*TS_container(TS_Files[TSR_ID_vpar]).get() << std::fixed << std::setprecision(15) << ReportTime_rpar << "\t" << ReportAmount_rpar << std::endl;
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