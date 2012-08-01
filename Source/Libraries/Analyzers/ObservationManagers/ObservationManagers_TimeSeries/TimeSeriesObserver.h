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

   std::vector<double> TSReport_Limit_Min_Time_Container;
   std::vector<double> TSReport_Limit_Max_Time_Container;
   
   
   int Part_ID;
    void InitializeTimeSeriesObserver();
    void Get_Part_Counts(const Cvodex* mem1);
    void Record_Counts(double time, const Cvodex* mem1);

    
    double getTime_Global_Current() const { return m_Time_Global_Current; }
    double getPartCounter_Current() const { return m_PartCounter_Current; }

    void setTime_Global_Current(double value) { m_Time_Global_Current = value;}
    void setPartCounter_Current(double value) { m_PartCounter_Current = value;}


    
private:

    double m_Time_Global_Current;
    double m_PartCounter_Current;


};

#endif	/* TIMESERIESOBSERVER_H */

