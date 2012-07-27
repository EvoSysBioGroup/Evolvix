/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Cvodex.h"
#include "TimeSeriesReporter.h"

Cvodex::Cvodex() {
    setTime_Global_Current(0);
    setPartCounter_Current(0);
    m_partsv.resize(0);
    m_timesv.resize(0);
}



Cvodex::~Cvodex() {
}

void Cvodex::read_csv(char * input, int NumberOfParts) {
    double parts = 0;    
    double times = 0;
    FILE * fp;
    fp = fopen(input, "rt");
    
    m_partsv.resize(NumberOfParts);

    while (fscanf(fp, "%lf,%lf\n", &times, &parts) != EOF) {

        m_timesv.push_back(times);
        m_partsv.push_back(parts);
    }
    
    fclose(fp);
}

void Cvodex::send_data() {
    TimeSeriesObserver * TSO = new TimeSeriesObserver;       
    
    while (m_timesv.size() != 0) {
        setTime_Global_Current(m_timesv.at(0));
        
        TSO->Record_Time(this);
        
        setPartCounter_Current(m_partsv.at(0));

        TSO->Record_Counts(this);
    
        TSO->Record_TimeSeries(0);
        
        m_partsv.erase(m_partsv.begin());
        m_timesv.erase(m_timesv.begin());
    }
    
    
}