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

void Cvodex::Initiate_CVODE(char * input, int NumberOfParts) {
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

/*void Cvodex::send_data() {
    TimeSeriesObserver * TSO = new TimeSeriesObserver;       
    
    while (m_timesv.size() != 0) {
        setTime_Global_Current(m_timesv.at(0));
        
        TSO->Record_Counts(this);
        
        setPartCounter_Current(m_partsv.at(0));

        TSO->Get_Part_Counts(this);
    
        
        m_partsv.erase(m_partsv.begin());
        m_timesv.erase(m_timesv.begin());
    }
  
    
}
  */

void Cvodex::Iterate_CVODE(TimeSeriesObserver* m_TSO) {
    
            m_TSO->Record_Counts(m_Time_Global_Current, this);
            
}