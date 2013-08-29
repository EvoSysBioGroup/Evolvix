/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amount_Reporter.hpp"
namespace EQ = Evolvix::Query;

EQ::TimeSeries_NoLimits_Reporter::TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double Time_Start_vpar, double EndTime_vpar,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        bool RecordFlux_vpar, double ReportingTime_Interval_vpar,
        std::string Record_Amounts_When_Crossing_Times_vpar,
        TimeSeries_Amounts_Manager& TSM_rpar) {
    
    Part_ID = Part_ID_vpar;
    TS_ID = TS_ID_vpar;
    TSC_Max_Time = EndTime_vpar;    
    ReportingTime_Interval = ReportingTime_Interval_vpar;
    TSM_ref = &TSM_rpar;
    Delta_type = ChangesExceeding_Measure_vpar;
    Delta_Amount = ChangesExceeding_Limit_1_vpar;
    Delta_Amount_2 = ChangesExceeding_Limit_2_vpar;
    RecordFlux = RecordFlux_vpar;
    //if(TS_ID_vpar == 0 || TS_ID_vpar == 1) {RecordFlux = RecordFlux_vpar;}
    
    if (ReportingTime_Interval_vpar == 0) {
        IntervalTime = false;
        if(EndTime_vpar != 0) {
            TSC_Min_Time = std::make_pair(0, Time_Start_vpar); //StepTime
            TimePriority.push(std::make_pair(0, EndTime_vpar));
            TimePriority.push(TSC_Min_Time);
        }
        
    } else {
        IntervalTime = true;
        if(EndTime_vpar != 0) {
        Interval_time = std::make_pair(2, Time_Start_vpar);
        TSC_Min_Time = Interval_time; //IntervalTime
        TimePriority.push(TSC_Min_Time);
        }
    }


    if (Record_Amounts_When_Crossing_Times_vpar.size() != 0) {
        char * cstr, *p;
        cstr = new char[Record_Amounts_When_Crossing_Times_vpar.size() + 1];
        strcpy(cstr, Record_Amounts_When_Crossing_Times_vpar.c_str());
        p = strtok(cstr, ",");
        while (p != NULL) {
            TimePriority.push(std::make_pair(1, atof(p))); //Fixed
            p = strtok(NULL, ",");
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
        
        if( TSC_Min_Time.second != 0){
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
    TSM_ref->Print_Result(TS_ID, ReportTime, ReportValue);
}

inline bool EQ::TimeSeries_NoLimits_Reporter::CurrentTimeStepIsInteresting(double Current_vpar, double LastTimeStep_vpar){
    switch(Delta_type){

        case 0: //RELATIVE
            if(Current_vpar == 0 && LastTimeStep_vpar == 0){
                return false;
            }
            if(LastTimeStep_vpar == 0 || Delta_Amount <= fabs(LastTimeStep_vpar - Current_vpar)/fabs(LastTimeStep_vpar)){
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
        case 3:// WRMS
            if(Current_vpar == 0 && LastTimeStep_vpar == 0){
                return false;
            }
            if(Delta_Amount < 1/(1.0e-8*LastTimeStep_vpar + Delta_Amount_2) - 1/(1.0e-8*Current_vpar + Delta_Amount_2)){
                return true;
            } else {
                return false;
            }
            break;
            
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
        double ReportingTime_Interval_vpar,
        std::string Record_Amounts_When_Crossing_Times_vpar,
        std::string Record_Times_When_Crossing_Amounts,
        TimeSeries_Amounts_Manager& TSM_rpar)
: TimeSeries_NoLimits_Reporter(Part_ID_vpar, TS_ID_vpar,
        Time_Start_vpar, EndTime_vpar,
        ChangesExceeding_Measure_vpar, ChangesExceeding_Limit_1_vpar, ChangesExceeding_Limit_2_vpar,
        RecordFlux_vpar, ReportingTime_Interval_vpar, Record_Amounts_When_Crossing_Times_vpar,
        TSM_rpar){
    
    TSC_Min_Amount = LowerLimit_Value_vpar;
    TSC_Max_Amount = UpperLimit_Value_vpar;
    
    FixedAmount = false;
    Active_Part_Reporting = false;
    
    if (Record_Times_When_Crossing_Amounts.size() != 0) {
        FixedAmount = true; 
        char * cstr, *p;
        cstr = new char[Record_Times_When_Crossing_Amounts.size() + 1];
        strcpy(cstr, Record_Times_When_Crossing_Amounts.c_str());
        p = strtok(cstr, ",");
        while (p != NULL) {
            AmountPriority.push_back(atof(p)); //Fixed
            p = strtok(NULL, ",");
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
            
        } else if (FixedAmount) { // Fix Amount type
            for(std::vector<double>::iterator it = AmountPriority.begin(); it != AmountPriority.end(); it++){
                Observing_Amount(*it, *it, false);
            }
        }
    } else {
    
        if (Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, TSM_ref->Get_Part_Amount(Part_ID))) {
            if (!Active_Part_Reporting) {
                Observing_Amount(TSC_Max_Amount, TSC_Min_Amount, true); // Reports Enter Region
            }
            TimeSeries_NoLimits_Reporter::Report_Amount(Time_Global_Current_rpar);

        } else if (Active_Part_Reporting) {
            Observing_Amount(TSC_Min_Amount, TSC_Max_Amount, false); // Reports Exit Region

        } else if (FixedAmount) { // Fix Amount type
            for(std::vector<double>::iterator it = AmountPriority.begin(); it != AmountPriority.end(); it++){
            Observing_Amount(*it, *it, false);
            }
        }
    }
}

void EQ::TimeSeries_PartLimits_Reporter::Observing_Amount(double TSReport_Amount_Limit_a, double TSReport_Amount_Limit_b, bool active) {
    
    if(RecordFlux){
        if (Is_Within_Limits(EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), Time_Current), Previous_Flux, TSM_ref->Get_LastTimeStep()), TSReport_Amount_Limit_a) {
            TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_a), EstimateFlux(TSReport_Amount_Limit_a, TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_a)));
            
        } else if (Is_Within_Limits(Previous_Flux, EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), Time_Current), TSReport_Amount_Limit_b)) {
            TS_Report_Observation(TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_b), EstimateFlux(TSReport_Amount_Limit_b, TSM_ref->Get_Interpolated_Time(Part_ID, TSReport_Amount_Limit_b)));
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
    std::cout << "CALCT" << std::endl;
    switch(TSC_Min_Time.first){
        case 0:
            if(RecordFlux){
                if (Is_Within_Limits(TSC_Min_Amount, TSC_Max_Amount, EstimateFlux(TSM_ref->Get_Part_Amount(Part_ID), TSC_Min_Time.second))){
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
    
    if( Test_Value_vpar == 0.123456){
        return false;
    }
    
    if( Limit_Max_vpar == 0.123456){
        if (Limit_Min_vpar <= Test_Value_vpar) {
            return true;
        } else {
            return false;
        }
    }
    
    if( Limit_Min_vpar == 0.123456){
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
    if(Time_vpar == 0){ Time_vpar += TSC_Max_Time*1e-8;}
    double ASum = AmountSum;
    double TSum = TimeSum;
    double STSum = SquaredTimeSum;
    double PSum = ProductSum;
    int CStackSize = Stack.size()+1;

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
    
    double Flux = (PSum - CStackSize*(TSum/CStackSize)*(ASum/CStackSize))/(STSum -CStackSize*pow(TSum/CStackSize, 2));
    return Flux;
}

double EQ::TimeSeries_PartLimits_Reporter::CalculateFlux(double PartAmount_vpar, double Time_vpar){
    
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
    
    double Flux = (ProductSum - Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()))/(SquaredTimeSum -Stack.size()*pow(TimeSum/Stack.size(), 2));
    std::cout << "CALC" << std::endl;
    //std::cout << Stack.size() << "\t" << ProductSum << " - " << Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()) << "\t = " << ProductSum-Stack.size()*(TimeSum/Stack.size())*(AmountSum/Stack.size()) <<  "\t \t" << SquaredTimeSum << " - " << Stack.size()*pow(TimeSum/Stack.size(), 2) << "\t = " << SquaredTimeSum - Stack.size()*pow(TimeSum/Stack.size(), 2) << " " << Time_vpar << "\t" << Current_Flux << " CALC" << std::endl;
    return Flux;
}
