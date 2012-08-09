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


void TimeSeriesReporter::Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE) {
    
       TSreport_Point(m_Time_Global_Current,
                  m_CVODE.Get_Part_Count(this->TS_Query()),
            this->TS_Query());


}

void TimeSeriesReporter::TSreport_Point(double ReportTime, double ReportPart, int m_ID) {
    ReportData[m_ID][0].push_back(ReportTime);
    ReportData[m_ID][1].push_back(ReportPart);
}

void TimeSeriesReporter::print_csv(const char * input, int TimeSeries) {
    FILE *fp;
    fp = fopen(input, "w+");

    for (int j = 0; j < ReportData[0][0].size(); j++) {
        fprintf(fp, "%lf,%lf\n", ReportData[TimeSeries][0][j], ReportData[TimeSeries][1][j]);
    }
    fclose(fp);
}

bool TimeSeriesReporter::Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar) {
    if (Limit_Min_vpar <= Test_Value_vpar && Test_Value_vpar <= Limit_Max_vpar) {
        return true;
    } else {
        return false;
    }

}

// NO LIMITS

void No_Limits::Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE) {

    TSreport_Point(m_Time_Global_Current,
            m_CVODE.Get_Part_Count(this->TS_Query()),
            this->TS_Query());
}


// TIME LIMITS

void Time_Limits::Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE) {

    if (Is_Within_Limits(this->Get_TSReport_Limit_Min_Time(), this->Get_TSReport_Limit_Max_Time(), m_Time_Global_Current) == true) {
        TSreport_Point(m_Time_Global_Current,
                m_CVODE.Get_Part_Count(this->TS_Query()),
                this->TS_Query());
    }
}


// PART LIMITS

void Part_Limits::Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE) {

    if (Is_Within_Limits(this->Get_TSReport_Limit_Min_Count(), this->Get_TSReport_Limit_Max_Count(), m_CVODE.Get_Part_Count(this->TS_Query()) == true)) {
        TSreport_Point(m_Time_Global_Current,
                m_CVODE.Get_Part_Count(this->TS_Query()),
                this->TS_Query());

    }
}


// TIME AND PART LIMITS

void Time_Parts_Limits::Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE) {

    if (Is_Within_Limits(Get_TSReport_Limit_Min_Time(), Get_TSReport_Limit_Max_Time(), m_Time_Global_Current) == true &&
            Is_Within_Limits(Get_TSReport_Limit_Min_Count(), Get_TSReport_Limit_Max_Count(), m_CVODE.Get_Part_Count(this->TS_Query())) == true) {

        TSreport_Point(m_Time_Global_Current,
                m_CVODE.Get_Part_Count(this->TS_Query()),
                this->TS_Query());
    }
}

