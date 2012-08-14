/* 
 * File:   Cvodex.h
 * Author: Owner
 *
 * Created on July 18, 2012, 4:12 PM
 */

#ifndef CVODEX_H
#define	CVODEX_H

#include "cplusplus.h"
#include "Package_CVODE.h"
#include "TimeSeriesReporter.h"

class TimeSeriesReporter;

class Cvodex {
public:
    Cvodex();
    virtual ~Cvodex();
    void InitializeParametersAllDefaults();
    

    
    void Initiate_CVODE(char * input, int NumberOfParts);
    void Iterate_CVODE(TimeSeriesReporter& TSR);
    
    
    double Get_Part_Count(int m_ID);
    
    void setTime_Global_Current(double value) {Time_Global_Current = value;}    
    void setPartCounter_Current(double value) {PartCounter_Current = value; }  
    
private:
    
    double Time_Global_Current;
    double PartCounter_Current;
    
    std::vector<double>timesv;
    std::vector<double>partsv;
    
    


    
};

#endif	/* CVODEX_H */

