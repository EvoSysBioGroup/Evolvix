/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Cvodex.h"

Cvodex::Cvodex() {
    setTime_Global_Current(0);
    setPartCounter_Current(0);
    partsv.resize(0);
    timesv.resize(0);
}



Cvodex::~Cvodex() {
}

void Cvodex::Initiate_CVODE(char * input, int NumberOfParts) {
    double parts = 0;    
    double times = 0;
    FILE * fp;
    fp = fopen(input, "rt");
    
    partsv.resize(NumberOfParts);

    while (fscanf(fp, "%lf,%lf\n", &times, &parts) != EOF) {

        timesv.push_back(times);
        partsv.push_back(parts);
    }
    
    fclose(fp);
}

double Cvodex::Get_Part_Count(int m_ID) const {

    return PartCounter_Current;
}

void Cvodex::Iterate_CVODE(TimeSeries_Manager& TSM_rpar) {

    while (timesv.size() != 1) {
        setTime_Global_Current(timesv.at(0));
        setPartCounter_Current(partsv.at(0));

        TSM_rpar.Report_All_Counts(Time_Global_Current, *this);

        partsv.erase(partsv.begin());
        timesv.erase(timesv.begin());
    }
    
     TSM_rpar.Print_Results();
}