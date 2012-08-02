/* 
 * File:   TimeSeriesReporter.cpp
 * Author: Owner
 * 
 * Created on July 10, 2012, 10:04 PM
 */

#include "TimeSeriesReporter.h"

TimeSeriesReporter::TimeSeriesReporter() {
}

void TimeSeriesReporter::Initialize(int mode, int ID) {
    
    Part_ID = ID;
    switch (mode) {

        case 0: // No Limits
            Record_Data = &TimeSeriesReporter::No_Limits;
            break;
            
        case 1: //Time Limits
            TSReport_Limit_Min_Time = 5;
            TSReport_Limit_Max_Time = 10;
//                        RecordData = &TimeSeriesReporter::Time_Limits;
            break;

        case 2: // Part Limits

            TSReport_Limit_Min_Count = -.5;
            TSReport_Limit_Max_Count = .5;
  //                      RecordData = &TimeSeriesReporter::Part_Limits;
            break;
            
        case 3: // Part & Time Limits
            TSReport_Limit_Min_Time = 5;
            TSReport_Limit_Max_Time = 10;
            TSReport_Limit_Min_Count = -.5;
            TSReport_Limit_Max_Count = .5;
    //                    RecordData = &TimeSeriesReporter::Part_Time_Limits;
            break;
            
    }

    ReportData.resize(1);
    ReportData[0].resize(2);
    for (int j = 0; j < 2; ++j) {
        ReportData[0][j].resize(0);
    }

}

TimeSeriesReporter::~TimeSeriesReporter() {
}

bool TimeSeriesReporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {

    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }
}

void TimeSeriesReporter::TSreport_Point(double ReportTime, double ReportPart, int PartNumber) {
    ReportData[PartNumber][0].push_back(ReportTime);
    ReportData[PartNumber][1].push_back(ReportPart);

}

double TimeSeriesReporter::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

void TimeSeriesReporter::ReportingRegion_Enter(int Part_ID) {
    double inter;
    if (Is_Within_Limits(m_Time_LastTimestep, m_Time_Global_Current, TSReport_Limit_Min_Time) == true) {
        inter = Interpolate(TSReport_Limit_Min_Time, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current, m_PartCounter_LastTimestep);
        TSreport_Point(TSReport_Limit_Min_Time, inter, Part_ID);
    } else {
        if (Is_Within_Limits(m_PartCounter_LastTimestep, m_PartCounter_Current, TSReport_Limit_Min_Count) == true) {
            inter = Interpolate(TSReport_Limit_Min_Count, m_PartCounter_LastTimestep, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current);
            TSreport_Point(inter, TSReport_Limit_Min_Count, Part_ID);
        } else if (Is_Within_Limits(m_PartCounter_Current, m_PartCounter_LastTimestep, TSReport_Limit_Max_Count) == true) {
            inter = Interpolate(TSReport_Limit_Max_Count, m_PartCounter_LastTimestep, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current);
            TSreport_Point(inter, TSReport_Limit_Max_Count, Part_ID);
        }

    }
}

void TimeSeriesReporter::ReportingRegion_Exit(int PartNumber) {
    double inter;
    if (Is_Within_Limits(m_Time_LastTimestep, m_Time_Global_Current, TSReport_Limit_Max_Time) == true) {
        inter = Interpolate(TSReport_Limit_Max_Time, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current, m_PartCounter_LastTimestep);
        TSreport_Point(TSReport_Limit_Max_Time, inter, PartNumber);
    } else {
        if (Is_Within_Limits(m_PartCounter_Current, m_PartCounter_LastTimestep, TSReport_Limit_Min_Count) == true) {
            inter = Interpolate(TSReport_Limit_Min_Count, m_PartCounter_LastTimestep, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current);
            TSreport_Point(inter, TSReport_Limit_Min_Count, PartNumber);
        }
        if (Is_Within_Limits(m_PartCounter_LastTimestep, m_PartCounter_Current, TSReport_Limit_Max_Count) == true) {
            inter = Interpolate(TSReport_Limit_Max_Count, m_PartCounter_LastTimestep, m_Time_Global_Current, m_Time_LastTimestep, m_PartCounter_Current);
            TSreport_Point(inter, TSReport_Limit_Max_Count, PartNumber);
        }
    }
}

void TimeSeriesReporter::print_csv(int TimeSeries) {
    FILE *fp;
    const char * input = "timeseries1.txt";
    fp = fopen(input, "w+");

    for (int j = 0; j < ReportData[0][0].size(); j++) {
        fprintf(fp, "%lf,%lf\n", ReportData[TimeSeries][0][j], ReportData[TimeSeries][1][j]);
    }
    fclose(fp);
}

void TimeSeriesReporter::No_Limits(double m_Time_Global_Current, const Cvodex* m_CVODE) {


    setTime_Global_Current(m_CVODE->Cvodex::getTime_Global_Current());
    setPartCounter_Current(m_CVODE->Cvodex::getPartCounter_Current());

}


bool TimeSeriesReporter::TS_ID_Query(int m_ID){
    if (m_ID = Part_ID)
    return true;
    
}






void TimeSeriesReporter::Record_Counts(double time, const Cvodex* mem1) {
      
    setTime_Global_Current(mem1->Cvodex::getTime_Global_Current());
    Get_Part_Counts(mem1);
    
}
void TimeSeriesReporter::Get_Part_Counts(const Cvodex* mem1) {
    setPartCounter_Current(mem1->Cvodex::getPartCounter_Current());
}
