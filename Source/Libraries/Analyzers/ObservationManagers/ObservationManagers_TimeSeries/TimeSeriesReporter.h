/* 
 * File:   TimeSeriesReporter.h
 * Author: Owner
 *
 * Created on July 10, 2012, 10:04 PM
 */

#ifndef TIMESERIESREPORTER_H
#define	TIMESERIESREPORTER_H
#include "Cvodex.h"


class TimeSeriesReporter {
public:

    TimeSeriesReporter(int mode);
    
    virtual ~TimeSeriesReporter();

    void (TimeSeriesReporter::*RecordData)(const TimeSeriesObserver* TSO);

    void print_csv(int TimeSeries);    
       
    
    void setTime_Global_Current(double value) { m_Time_Global_Current = value;}
    void setPartCounter_Current(double value) { m_PartCounter_Current = value;}
    void setTime_LastTimestep(double value) { m_Time_LastTimestep = value;}
    void setPartCounter_LastTimestep(double value) { m_PartCounter_LastTimestep = value;}    

    std::vector<std::vector<std::vector<double> > > ReportData;

    
private:

    void No_Limits(const TimeSeriesObserver* TSO);
    void Time_Limits(const TimeSeriesObserver* TSO);
    void Part_Limits(const TimeSeriesObserver* TSO);
    void Part_Time_Limits(const TimeSeriesObserver* TSO );
    
    bool inside;
        
    double m_PartCounter_LastTimestep;
    double m_Time_LastTimestep;
    double m_Time_Global_Current;
    double m_PartCounter_Current;
   
    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;

    std::vector<double> TSReport_FixedTimes_Container;
    std::vector<double> TSReport_FixedParts_Container;

    
    
    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
    void TSreport_Point(double ReportTime, double ReportPart, int PartNumber);
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b);
    void ReportingRegion_Enter(int PartNumber);
    void ReportingRegion_Exit(int PartNumber);
};

#endif	/* TIMESERIESREPORTER_H */

