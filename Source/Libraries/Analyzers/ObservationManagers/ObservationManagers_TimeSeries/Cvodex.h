/* 
 * File:   Cvodex.h
 * Author: Owner
 *
 * Created on July 18, 2012, 4:12 PM
 */

#ifndef CVODEX_H
#define	CVODEX_H

#include "cplusplus.h"
#include "TimeSeriesObserver.h"
#include "Package_CVODE.h"


class Cvodex {
public:
    Cvodex();
    virtual ~Cvodex();
    void InitializeParametersAllDefaults();
    

    void send_data();
    void Initiate_CVODE(char * input, int NumberOfParts);
    void Iterate_CVODE(TimeSeriesObserver* TSO);
    
    
    double getTime_Global_Current() const { return m_Time_Global_Current; }
    double getPartCounter_Current() const { return m_PartCounter_Current; }
    
    void setTime_Global_Current(double value) {m_Time_Global_Current = value;}    
    void setPartCounter_Current(double value) {m_PartCounter_Current = value; }  
    
private:
    
    double m_Time_Global_Current;
    double m_PartCounter_Current;
    
    std::vector<double>m_timesv;
    std::vector<double>m_partsv;
    
    


    
};

#endif	/* CVODEX_H */

