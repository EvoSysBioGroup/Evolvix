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

    void (TimeSeriesReporter::*Record_Data)(double time, const Cvodex* mem1);

    void print_csv(int TimeSeries);

    bool TS_ID_Query(const int m_ID);
    void Initialize(int mode, int ID);
    void Record_Counts(double time, const Cvodex* mem1);
    void Get_Part_Counts(const Cvodex* mem1);
    
    
    
    void setTime_Global_Current(double value) { m_Time_Global_Current = value;}
    void setPartCounter_Current(double value) { m_PartCounter_Current = value;}
    void setTime_LastTimestep(double value) { m_Time_LastTimestep = value;}
    void setPartCounter_LastTimestep(double value) { m_PartCounter_LastTimestep = value;}    

    std::vector<std::vector<std::vector<double> > > ReportData;

    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
    
private:

    void No_Limits(double m_Time_Global_Current, const Cvodex* m_CVODE);
    void Time_Limits(double m_Time_Global_Current, const Cvodex* m_CVODE);
    void Part_Limits(double m_Time_Global_Current, const Cvodex* m_CVODE);
    void Part_Time_Limits(double m_Time_Global_Current, const Cvodex* m_CVODE);
    
    bool inside;
    int Part_ID;
        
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

    
    
   
    void TSreport_Point(double ReportTime, double ReportPart, int PartNumber);
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b);
    void ReportingRegion_Enter(int PartNumber);
    void ReportingRegion_Exit(int PartNumber);
};

#endif	/* TIMESERIESREPORTER_H */

