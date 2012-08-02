/* 
 * File:   TimeSeriesReporter.h
 * Author: Owner
 *
 * Created on July 10, 2012, 10:04 PM
 */

#ifndef TIMESERIESREPORTER_H
#define	TIMESERIESREPORTER_H
#include "Cvodex.h"

class Cvodex;

class TimeSeriesReporter {
public:

    TimeSeriesReporter();
    
    virtual ~TimeSeriesReporter();

    void (TimeSeriesReporter::*Record_Counts)
    (double m_Time_Global_Current, Cvodex *m_CVODE);

    void print_csv(int TimeSeries);
    bool TS_ID_Query(const int m_ID);
    void Initialize(int mode, int ID);

    void setTime_Global_Current(double value) { Time_Global_Current = value;}
    void setPartCounter_Current(double value) { PartCounter_Current = value;}
    void setTime_LastTimestep(double value) { Time_LastTimestep = value;}
    void setPartCounter_LastTimestep(double value) { PartCounter_LastTimestep = value;}    

    std::vector<std::vector<std::vector<double> > > ReportData;

    
    
private:

    void No_Limits(double m_Time_Global_Current, Cvodex* m_CVODE);
    
    bool inside;
    int Part_ID;
        
    double PartCounter_LastTimestep;
    double Time_LastTimestep;
    double Time_Global_Current;
    double PartCounter_Current;
   
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;

    std::vector<double> TSReport_FixedTimes_Container;
    std::vector<double> TSReport_FixedParts_Container;

       
    void TSreport_Point(double ReportTime, double ReportPart, int PartNumber);

};

#endif	/* TIMESERIESREPORTER_H */

