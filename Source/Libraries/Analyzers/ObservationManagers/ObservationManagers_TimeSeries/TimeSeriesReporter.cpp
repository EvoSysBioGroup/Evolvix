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
            Record_Counts = &TimeSeriesReporter::No_Limits;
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


void TimeSeriesReporter::TSreport_Point(double ReportTime, double ReportPart, int m_ID) {
    ReportData[m_ID][0].push_back(ReportTime);
    ReportData[m_ID][1].push_back(ReportPart);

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

void TimeSeriesReporter::No_Limits(double m_Time_Global_Current, Cvodex* m_CVODE) {

    setTime_Global_Current(m_Time_Global_Current);
    setPartCounter_Current(m_CVODE->Get_Part_Count(Part_ID));
    TSreport_Point(Time_Global_Current, PartCounter_Current, Part_ID);
}


bool TimeSeriesReporter::TS_ID_Query(int m_ID){
    if (m_ID = Part_ID)
    return true;
    
}



