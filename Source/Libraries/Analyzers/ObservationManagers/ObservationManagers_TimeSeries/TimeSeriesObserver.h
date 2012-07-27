/* 
 * File:   TimeSeriesObserver.h
 * Author: Owner
 *
 * Created on July 10, 2012, 10:03 PM
 */

#ifndef TIMESERIESOBSERVER_H
#define	TIMESERIESOBSERVER_H



#include "Cvodex.h"

class Cvodex;

class TimeSeriesObserver {
public:

    TimeSeriesObserver();
    virtual ~TimeSeriesObserver();

    
    int Part_ID;

    void Record_Counts(const Cvodex* mem1);
    void Record_Time(const Cvodex* mem1);
    void Record_TimeSeries(const int ID);
    
    
    double getTime_Global_Current() const { return m_Time_Global_Current; }
    double getPartCounter_Current() const { return m_PartCounter_Current; }

    void setTime_Global_Current(double value) { m_Time_Global_Current = value;}
    void setPartCounter_Current(double value) { m_PartCounter_Current = value;}


    
private:

    double m_Time_Global_Current;
    double m_PartCounter_Current;


};

#endif	/* TIMESERIESOBSERVER_H */

