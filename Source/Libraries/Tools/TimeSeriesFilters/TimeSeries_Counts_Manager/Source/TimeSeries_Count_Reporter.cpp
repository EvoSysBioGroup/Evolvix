/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on July 10, 2012, 10:04 PM
 */


#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"

TimeSeries_Count_Reporter::TimeSeries_Count_Reporter(uint64_t& ID_rpar, int& type_rpar) {
    
    TS_Type = type_rpar;
    Part_ID = ID_rpar;
        
    Set_TSReport_Limit_Min_Time(0);
    Set_TSReport_Limit_Max_Time(0);
    Active_Reporting = false;    
    Set_Time_Global_Current(0);
    Set_PartCounter_Current(0);
    
    ReportData.resize(2);


}

TimeSeries_Count_Reporter::TimeSeries_Count_Reporter(double& Time_Min_rpar, double& Time_Max_rpar, uint64_t& ID_rpar, int& type_rpar) {

    TS_Type = type_rpar;
    Part_ID = ID_rpar;
    
    Set_TSReport_Limit_Min_Time(Time_Min_rpar);
    Set_TSReport_Limit_Max_Time(Time_Max_rpar);
    Active_Reporting = false;      
    Set_Time_Global_Current(0);
    Set_PartCounter_Current(0);
   
    ReportData.resize(2);

   
}

TimeSeries_Count_Reporter::~TimeSeries_Count_Reporter() {}

void TimeSeries_Count_Reporter::Report_Count(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& TSR_Model_rpar) {

    switch (TS_Type) {
        case 0: // NO Limits
            TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
            break;

        case 1: // Time Limits
            if (Active_Reporting = true) {
                TS_Report_Point(Time_Global_Current_rpar, TSR_Model_rpar.Get_Part_Counter(Part_ID));
            } else {
                ReportingRegion_Enter();
                Active_Reporting = true;
            }
            break;
    }
    
}

void TimeSeries_Count_Reporter::TS_Report_Point(double ReportTime, double ReportPart) {
    ReportData[0].push_back(ReportTime);
    ReportData[1].push_back(ReportPart);
}

void TimeSeries_Count_Reporter::print_csv(const std::string& TSR_Filename) {

    std::ofstream fp(TSR_Filename.c_str());
    
    for (int j = 0; j < ReportData[0].size(); j++) {
        fp << ReportData[0][j] << " " << ReportData[1][j] << std::endl;
    }
    fp.close();
}

bool TimeSeries_Count_Reporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }

}

double TimeSeries_Count_Reporter::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

void TimeSeries_Count_Reporter::ReportingRegion_Enter() {
    double inter;
    if (Is_Within_Limits(Time_LastTimestep, Time_Global_Current, TSReport_Limit_Min_Time) == true) {
        inter = Interpolate(TSReport_Limit_Min_Time, Time_Global_Current, Time_LastTimestep, PartCounter_Current, PartCounter_LastTimestep);
        TS_Report_Point(TSReport_Limit_Min_Time, inter);
    } else {
        if (Is_Within_Limits(PartCounter_LastTimestep, PartCounter_Current, TSReport_Limit_Min_Count) == true) {
            inter = Interpolate(TSReport_Limit_Min_Count,PartCounter_LastTimestep, Time_Global_Current,Time_LastTimestep, PartCounter_Current);
            TS_Report_Point(inter, TSReport_Limit_Min_Count);
        } else if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimestep, TSReport_Limit_Max_Count) == true) {
            inter = Interpolate(TSReport_Limit_Max_Count, PartCounter_LastTimestep, Time_Global_Current, Time_LastTimestep, PartCounter_Current);
            TS_Report_Point(inter, TSReport_Limit_Max_Count);
        }

    }
}

void TimeSeries_Count_Reporter::ReportingRegion_Exit() {
    double inter;
    if (Is_Within_Limits(Time_LastTimestep, Time_Global_Current, TSReport_Limit_Max_Time) == true) {
        inter = Interpolate(TSReport_Limit_Max_Time, Time_Global_Current, Time_LastTimestep, PartCounter_Current, PartCounter_LastTimestep);
        TS_Report_Point(TSReport_Limit_Max_Time, inter);
    } else {
        if (Is_Within_Limits(PartCounter_Current, PartCounter_LastTimestep, TSReport_Limit_Min_Count) == true) {
            inter = Interpolate(TSReport_Limit_Min_Count, PartCounter_LastTimestep, Time_Global_Current, Time_LastTimestep, PartCounter_Current);
            TS_Report_Point(inter, TSReport_Limit_Min_Count);
        }
        if (Is_Within_Limits(PartCounter_LastTimestep, PartCounter_Current, TSReport_Limit_Max_Count) == true) {
            inter = Interpolate(TSReport_Limit_Max_Count, PartCounter_LastTimestep, Time_Global_Current, Time_LastTimestep, PartCounter_Current);
            TS_Report_Point(inter, TSReport_Limit_Max_Count);
        }
    }
}

void TimeSeries_Count_Reporter::Time_Limit_Routine(){
    

    
}

