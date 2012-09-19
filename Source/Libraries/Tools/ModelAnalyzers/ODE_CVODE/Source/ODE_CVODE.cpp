/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE/ODE_CVODE.h"

ODE_CVODE::ODE_CVODE() {
    Time_Global_Current = 0;
    PartCounter_Current = 0;
    partsv.resize(0);
    timesv.resize(0);
}

ODE_CVODE::~ODE_CVODE() {
}

void ODE_CVODE::Initiate_CVODE(const char * input) {    
    std::ifstream file(input);
    if (file.fail()){
        std::cout << "Error, No File" << std::endl;
        exit(EXIT_FAILURE);
    }
    double Time = 0.0;
    double Parts = 0.0;
    char ch = ',';
    
    while( file >> Time >> ch >> Parts)
    {
        timesv.push_back(Time);
        partsv.push_back(Parts);
    }
    file.close();
}

double ODE_CVODE::Get_Part_Counter(const uint64_t Part_ID) const {
    return PartCounter_Current;
}

double ODE_CVODE::Get_Part_Counter_LastTimeStep(const uint64_t Part_ID) const {
    return PartCounter_LastTimeStep;
}

void ODE_CVODE::Initialize(const Evolvix_Parsed_Model&){
    
}
void ODE_CVODE::Start(TimeSeries_Counts_Manager& TSM_rpar){
       
    for (int i = 1 ; i < timesv.size(); i++) {
        
        Time_Global_Current = timesv.at(i);
        PartCounter_Current = partsv.at(i);
        Time_Global_LastTimeStep = timesv.at(i-1);
        PartCounter_LastTimeStep = partsv.at(i-1);
        TSM_rpar.Report_All_Counts(Time_Global_Current, *this);

    }
    
     TSM_rpar.Print_Results();
}

void ODE_CVODE::PrepareForPause(){
    
}
void ODE_CVODE::Finalize(){
    
}
void ODE_CVODE::Set_Time_Stop(double){
    
}
