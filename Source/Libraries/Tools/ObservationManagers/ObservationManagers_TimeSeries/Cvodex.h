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
#include "TimeSeries_Reporter.h"

class TimeSeries_Manager;

class Cvodex {
public:
    Cvodex();
    virtual ~Cvodex();
    void InitializeParametersAllDefaults();
    
    void Initiate_CVODE(char * input, int NumberOfParts);
    void Iterate_CVODE(TimeSeries_Manager& TSM_rpar);
        
    double Get_Part_Count(int m_ID) const ;
    
    void setTime_Global_Current(double value) {Time_Global_Current = value;}    
    void setPartCounter_Current(double value) {PartCounter_Current = value;}  
    std::vector<double>timesv;
    std::vector<double>partsv;
    
private:
    
    double Time_Global_Current;
    double PartCounter_Current;
    

    
};

#endif	/* CVODEX_H */

