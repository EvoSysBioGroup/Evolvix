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

    void print_csv(const char * input, int TimeSeries);
    void Initialize(int mode, int ID);
    virtual void Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE);
    
    void setTime_Global_Current(double value) { Time_Global_Current = value;}
    void setPartCounter_Current(double value) { PartCounter_Current = value;}
    void setTime_LastTimestep(double value) { Time_LastTimestep = value;}
    void setPartCounter_LastTimestep(double value) { PartCounter_LastTimestep = value;}    

    double Get_TSReport_Limit_Min_Time() {return TSReport_Limit_Min_Time;}
    double Get_TSReport_Limit_Max_Time() {return TSReport_Limit_Max_Time;}    
    double Get_TSReport_Limit_Min_Count() {return TSReport_Limit_Min_Count;}    
    double Get_TSReport_Limit_Max_Count() {return TSReport_Limit_Max_Count;}    
    
    bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
    std::vector<std::vector<std::vector<double> > > ReportData;
    
    int TS_Query() const {return Part_ID;};
    
    void TSreport_Point(double ReportTime, double ReportPart, int PartNumber);
    
private:

    int Part_ID;   
    bool inside;

    double TSReport_Limit_Min_Time;
    double TSReport_Limit_Max_Time;
    double TSReport_Limit_Min_Count;
    double TSReport_Limit_Max_Count;
    
    double PartCounter_LastTimestep;
    double Time_LastTimestep;
    double Time_Global_Current;
    double PartCounter_Current;

    std::vector<double> TSReport_FixedTimes_Container;
    std::vector<double> TSReport_FixedParts_Container;
    

       


};

class No_Limits : public TimeSeriesReporter {
public:

    virtual void Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE);

};

class Time_Limits : public TimeSeriesReporter {
public:

    virtual void Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE);


};
class Part_Limits : public TimeSeriesReporter {
public:

    virtual void Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE);

};
class Time_Parts_Limits : public TimeSeriesReporter {
public:

    virtual void Record_Counts(double m_Time_Global_Current, Cvodex& m_CVODE);
};

#endif	/* TIMESERIESREPORTER_H */

