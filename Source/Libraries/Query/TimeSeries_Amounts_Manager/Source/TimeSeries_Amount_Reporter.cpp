///
///  @file  TimeSeries_Amount_Reporter.cpp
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
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amount_Reporter.hpp"
#include <iostream>
namespace EQ = Evolvix::Query;

EQ::TimeSeries_NoLimits_Reporter::TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
                                                               double Time_Start_vpar, double EndTime_vpar,
                                                               int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
                                                               bool RecordFlux_vpar,
                                                               std::vector<double> Record_Amounts_When_Crossing_Times_vpar,
                                                               size_t TSR_ID_vpar,
                                                               TimeSeries_Amounts_Manager& TSM_rpar) {
    
    Part_ID = Part_ID_vpar;
    TS_ID = TS_ID_vpar;
    TSR_ID = TSR_ID_vpar;
    TSC_Max_Time = EndTime_vpar;    
    TSM_ref = &TSM_rpar;
    Delta_type = ChangesExceeding_Measure_vpar;
    Delta_Amount = ChangesExceeding_Limit_1_vpar;
    Delta_Amount_2 = ChangesExceeding_Limit_2_vpar;
    RecordFlux = RecordFlux_vpar;
    FixedAmount = false;
    
    if (Delta_type != 4) {
        IntervalTime = false;
        if(EndTime_vpar != 0) {
            TSC_Min_Time = std::make_pair(0, Time_Start_vpar);
            TimePriority.push(std::make_pair(0, EndTime_vpar));
            TimePriority.push(TSC_Min_Time);
        }
        
    } else {
        ReportingTime_Interval = Delta_Amount;
        IntervalTime = true;
        if(EndTime_vpar != 0) {
        Interval_time = std::make_pair(2, Time_Start_vpar);
        TSC_Min_Time = Interval_time; //IntervalTime
        TimePriority.push(TSC_Min_Time);
        }
    }


    if (Record_Amounts_When_Crossing_Times_vpar.size() != 0) {
        for (int i = 0; i < Record_Amounts_When_Crossing_Times_vpar.size(); i++){
            TimePriority.push(std::make_pair(1, Record_Amounts_When_Crossing_Times_vpar[i])); //Fixed
        }
        TSC_Min_Time = TimePriority.top();
    }
    
    StackSize = 10;
    AmountSum = 0;
    ProductSum = 0;
    TimeSum = 0;
    SquaredTimeSum = 0;
}

EQ::TimeSeries_NoLimits_Reporter::~TimeSeries_NoLimits_Reporter() {
}


bool EQ::TimeSeries_NoLimits_Reporter::Update_TSC() {
    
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

inline void EQ::TimeSeries_NoLimits_Reporter::Update_Interval() {
    
    if ((Interval_time.second + ReportingTime_Interval) <= TSC_Max_Time) {
        Interval_time.second += ReportingTime_Interval;
        TimePriority.push(Interval_time);
    }
}


void EQ::TimeSeries_NoLimits_Reporter::Report_Amount(const double& Time_Global_Current_rpar) {
    PartAmount_Current = TSM_ref->Get_Part_Amount(Part_ID);
    
    if(RecordFlux){
        Stack.push(std::make_pair(Time_Global_Current_rpar, PartAmount_Current));
        AmountSum += PartAmount_Current;
        TimeSum += Time_Global_Current_rpar;
        SquaredTimeSum += Time_Global_Current_rpar*Time_Global_Current_rpar;
        ProductSum += Time_Global_Current_rpar*PartAmount_Current;
        
        if(Stack.size() > StackSize){
            AmountSum -= Stack.front().second;
            TimeSum -= Stack.front().first;
            ProductSum -= Stack.front().first*Stack.front().second;
            SquaredTimeSum -= Stack.front().first*Stack.front().first;
            Stack.pop();
        }
        
        Current_Flux = (ProductSum - Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()))/(SquaredTimeSum -Stack.size()*pow(TimeSum/Stack.size(), 2));
        
        if(CurrentTimeStepIsInteresting(Current_Flux, Previous_Flux)){
            TS_Report_Observation(Time_Global_Current_rpar, Current_Flux);
            Previous_Flux = Current_Flux;
        }

    } else {
        if(CurrentTimeStepIsInteresting(PartAmount_Current, PartAmount_LastTimeStep )){
            TS_Report_Observation(Time_Global_Current_rpar, PartAmount_Current);
            PartAmount_LastTimeStep = PartAmount_Current;
        }
    }
}


void EQ::TimeSeries_NoLimits_Reporter::Time_Activity() {
        PartAmount_Current = TSM_ref->Get_Interpolated_Amount(Part_ID, TSC_Min_Time.second);
    
    if(RecordFlux){
        Stack.push(std::make_pair(TSC_Min_Time.second, PartAmount_Current));
        AmountSum += PartAmount_Current;
        TimeSum += TSC_Min_Time.second;
        SquaredTimeSum += TSC_Min_Time.second*TSC_Min_Time.second;
        ProductSum += TSC_Min_Time.second*PartAmount_Current;
        
        if(Stack.size() > StackSize){
            AmountSum -= Stack.front().second;
            TimeSum -= Stack.front().first;
            ProductSum -= Stack.front().first*Stack.front().second;
            SquaredTimeSum -= Stack.front().first*Stack.front().first;
            Stack.pop();
        }
        
        if(Stack.size() > 1){
            Current_Flux = (ProductSum - Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()))/(SquaredTimeSum -Stack.size()*pow(TimeSum/Stack.size(), 2));
            TS_Report_Observation(TSC_Min_Time.second, Current_Flux);
            Previous_Flux = Current_Flux;
        }
        
    } else {
        TS_Report_Observation(TSC_Min_Time.second, PartAmount_Current);
        PartAmount_LastTimeStep = PartAmount_Current;
    }
}

inline void EQ::TimeSeries_NoLimits_Reporter::TS_Report_Observation(double ReportTime, double ReportValue) {
    TSM_ref->Print_Result(TS_ID, TSR_ID, ReportTime, ReportValue);
}

inline bool EQ::TimeSeries_NoLimits_Reporter::CurrentTimeStepIsInteresting(double Current_vpar, double LastTimeStep_vpar){
    switch(Delta_type){

        case 0: //RELATIVE
            if(Current_vpar == 0 && LastTimeStep_vpar == 0){
                return false;
            }
            if(LastTimeStep_vpar == 0 || Delta_Amount/100 <= fabs(LastTimeStep_vpar - Current_vpar)/fabs(LastTimeStep_vpar)){
                return true;
            } else {
                return false;
            }
            break;        
        case 1:// ABSOLUTE
            if(Delta_Amount < fabs (LastTimeStep_vpar - Current_vpar)){
                return true;
            } else {
               return false;
            }
            break;
        case 2:// MAGNITUDINAL
            if(Current_vpar == 0 && LastTimeStep_vpar == 0){
                return false;
            }
            if(LastTimeStep_vpar == 0 || Current_vpar/LastTimeStep_vpar <= 0 || Delta_Amount <= fabs(log10(Current_vpar/LastTimeStep_vpar))){
                  return true;
            } else {
                  return false;
            }
            break;
        case 3:// REALABSMIXED
            if(Current_vpar == 0 && LastTimeStep_vpar == 0){
                return false;
            }
            if(Delta_Amount < 1/(1.0e-8*LastTimeStep_vpar + Delta_Amount_2) - 1/(1.0e-8*Current_vpar + Delta_Amount_2)){
                return true;
            } else {
                return false;
            }
            break;
        case 4://TIME INTERVAL
            return false;
        default:
            return false;
    }   
}

// PART LIMITS

EQ::TimeSeries_PartLimits_Reporter::TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
                                                                   double Time_Start_vpar, double EndTime_vpar,
                                                                   double LowerLimit_Value_vpar, double UpperLimit_Value_vpar,
                                                                   bool RecordFlux_vpar, int ChangesExceeding_Measure_vpar,
                                                                   double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
                                                                   std::vector<double> Record_Amounts_When_Crossing_Times_vpar,
                                                                   std::vector<double> Record_Times_When_Crossing_Amounts,
                                                                   size_t TSR_ID_vpar,
                                                                   TimeSeries_Amounts_Manager& TSM_rpar)
: TimeSeries_NoLimits_Reporter(Part_ID_vpar, TS_ID_vpar,
                               Time_Start_vpar, EndTime_vpar,
                               ChangesExceeding_Measure_vpar, ChangesExceeding_Limit_1_vpar, ChangesExceeding_Limit_2_vpar,
                               RecordFlux_vpar, Record_Amounts_When_Crossing_Times_vpar, TSR_ID_vpar,
                               TSM_rpar){
    
    TSC_Min_Amount = LowerLimit_Value_vpar;
    TSC_Max_Amount = UpperLimit_Value_vpar;
    
    FixedAmount = false;
    Active_Part_Reporting = false;
    
    if (Record_Times_When_Crossing_Amounts.size() != 0) {
        for (int i = 0; i < Record_Times_When_Crossing_Amounts.size(); i++){
            AmountPriority.push_back(Record_Times_When_Crossing_Amounts[i]); //Fixed
            FixedAmount = true;
        }
    }
    

}

EQ::TimeSeries_PartLimits_Reporter::~TimeSeries_PartLimits_Reporter() {}

void EQ::TimeSeries_PartLimits_Reporter::Report_Amount(const double& Time_Global_Current_rpar) {
    
    if (RecordFlux){
    Time_Current = Time_Global_Current_rpar;
        if (Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), Time_Current))){
            if (!Active_Part_Reporting) {
                Observing_Amount(TSC_Max_Amount, TSC_Min_Amount, true); // Reports Enter Region
            }
            TimeSeries_NoLimits_Reporter::Report_Amount(Time_Current);
        } else if (Active_Part_Reporting) {
            Observing_Amount(TSC_Min_Amount, TSC_Max_Amount, false); // Reports Exit Region
        }
        else {
            Previous_Flux = CalculateFlux(TSM_ref->Get_Part_Amount(Part_ID), Time_Current);
        }
    } else {
    
        if (Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, TSM_ref->Get_Part_Amount(Part_ID))) {
            
            if (!Active_Part_Reporting) {
                Observing_Amount(TSC_Max_Amount, TSC_Min_Amount, true); // Reports Enter Region
            }
            
            TimeSeries_NoLimits_Reporter::Report_Amount(Time_Global_Current_rpar);

        } else if (Active_Part_Reporting) {
            Observing_Amount(TSC_Min_Amount, TSC_Max_Amount, false); // Reports Exit Region
        }
        
        if (FixedAmount) { // Fix Amount type
            for(std::vector<double>::iterator it = AmountPriority.begin(); it != AmountPriority.end(); it++){
            Observing_Amount(*it, *it, false);
            }
        }
    }
}

void EQ::TimeSeries_PartLimits_Reporter::Observing_Amount(double TSReport_Amount_Limit_a, double TSReport_Amount_Limit_b, bool active) {
    
    if(RecordFlux){

        if(Stack.size() > 1){
            double Next_Flux = EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), Time_Current);
            
            if (Is_Within_Limits(Next_Flux, Previous_Flux, TSReport_Amount_Limit_a)) {
                Current_Flux = TSReport_Amount_Limit_a;
                
            } else if (Is_Within_Limits(Previous_Flux, Next_Flux, TSReport_Amount_Limit_b)) {
                Current_Flux = TSReport_Amount_Limit_b;
            }
            double Time = (TSM_ref->Get_LastTimeStep()*Current_Flux - TSM_ref->Get_LastTimeStep()*Next_Flux - Time_Current*Current_Flux + Time_Current*Previous_Flux)/(Previous_Flux-Next_Flux);
            TS_Report_Observation(Time, Current_Flux);
            Previous_Flux = Current_Flux;
        }
    } else {
    
        if (Is_Within_Limits(TSM_ref->Get_Part_Amount(Part_ID) , TSM_ref->Get_Part_Amount_PreviousTimeStep(Part_ID), TSReport_Amount_Limit_a)) {
            TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_a), TSReport_Amount_Limit_a);
        } else if (Is_Within_Limits(TSM_ref->Get_Part_Amount_PreviousTimeStep(Part_ID), TSM_ref->Get_Part_Amount(Part_ID), TSReport_Amount_Limit_b)) {
            TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_b), TSReport_Amount_Limit_b);
        }
    }
    
    Active_Part_Reporting = active;
}

void EQ::TimeSeries_PartLimits_Reporter::Time_Activity(){

    

    switch(TSC_Min_Time.first){
        case 0:
            if(RecordFlux){
                
                if (Stack.size() < 1 || Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), TSC_Min_Time.second))){
                    TimeSeries_NoLimits_Reporter::Time_Activity();
                }
            } else {
                if (Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, TSM_ref->Get_Part_Amount(Part_ID))){
                    TimeSeries_NoLimits_Reporter::Time_Activity();
                }
            }
            break;
        case 1:
            TimeSeries_NoLimits_Reporter::Time_Activity();
            break;
        case 2:
            if(RecordFlux){
                if(Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, EstimateFlux(TSM_ref->Get_Interpolated_Amount(Part_ID, TSC_Min_Time.second), TSC_Min_Time.second))){
                    TimeSeries_NoLimits_Reporter::Time_Activity();
                }
            } else {
                if(Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, TSM_ref->Get_Interpolated_Amount(Part_ID, TSC_Min_Time.second))){
                    TimeSeries_NoLimits_Reporter::Time_Activity();
                }
            }
            break;
    }    
}

inline bool EQ::TimeSeries_PartLimits_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    
    if( abs(Test_Value_vpar) == 1.0e300){
        return false;
    }
    
    if( abs(Limit_Max_vpar) == 1.0e300){
        if (Limit_Min_vpar <= Test_Value_vpar) {
            return true;
        } else {
            return false;
        }
    }
    
    if( abs(Limit_Min_vpar) == 1.0e300){
        if (Test_Value_vpar <= Limit_Max_vpar) {
            return true;
        } else {
            return false;
        }
        
    }
    
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}    

double EQ::TimeSeries_PartLimits_Reporter::EstimateFlux(double PartAmount_vpar, double Time_vpar){
    
    double ASum = AmountSum;
    double TSum = TimeSum;
    double STSum = SquaredTimeSum;
    double PSum = ProductSum;
    int CStackSize = (int)Stack.size()+1;

    ASum += PartAmount_vpar;
    TSum += Time_vpar;
    STSum += Time_vpar*Time_vpar;
    PSum += Time_vpar*PartAmount_vpar;
    
    if(CStackSize > StackSize){
        ASum -= Stack.front().second;
        TSum -= Stack.front().first;
        PSum -= Stack.front().first*Stack.front().second;
        STSum -= Stack.front().first*Stack.front().first;
        CStackSize--;
    }
    
    double p = CStackSize*pow(TSum/CStackSize, 2);
    double Flux = (PSum - CStackSize*(TSum/CStackSize)*(ASum/CStackSize))/(STSum -p);
    if(TS_ID ==1){
   // std::cout << PartAmount_vpar << "\t" << ASum << "\t" << TSum << "\t" << STSum << "\t" << PSum << "\t" << CStackSize <<  "\t" << Flux << "\t Estimate"  << std::endl;
    }
    return Flux;
}

double EQ::TimeSeries_PartLimits_Reporter::CalculateFlux(double PartAmount_vpar, double Time_vpar){
    
    Stack.push(std::make_pair(Time_vpar, PartAmount_vpar));
    AmountSum += PartAmount_vpar;
    TimeSum += Time_vpar;
    SquaredTimeSum += Time_vpar*Time_vpar;
    ProductSum += Time_vpar*PartAmount_vpar;
    
    
    if(Stack.size() > StackSize){
        AmountSum -= Stack.front().second;
        TimeSum -= Stack.front().first;
        ProductSum -= Stack.front().first*Stack.front().second;
        SquaredTimeSum -= Stack.front().first*Stack.front().first;
        Stack.pop();
    }
    
    double p = Stack.size()*pow(TimeSum/Stack.size(), 2);
    double Flux = (ProductSum - Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()))/(SquaredTimeSum -p);
    if(TS_ID ==1){
    //std::cout << PartAmount_vpar << "\t" << AmountSum << "\t" << TimeSum << "\t" << SquaredTimeSum << "\t" << ProductSum << "\t" << Stack.size() << "\t" << Flux << "\t Calculate"  << std::endl;
    }
    return Flux;
}
