/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE/ODE_CVODE.h"

ODE_CVODE::ODE_CVODE() {    
    Data_container.resize(6);
    
}

ODE_CVODE::~ODE_CVODE() {
}

void ODE_CVODE::Initialize(const char * input) {
    std::ifstream file(input);
    if (file.fail()) {
        std::cout << "Error, No File" << std::endl;
        exit(EXIT_FAILURE);
    }
    double Data[6];
    char ch = ',';

    while (file >> Data[0] >> ch >> Data[1] >> ch >> Data[2]>> ch >>
            Data[3] >> ch >> Data[4] >> ch >> Data[5]) {

        for (int i = 0; i < Data_container.size(); i++) {
            Data_container[i].push_back(Data[i]);
        }
    }
    file.close();
}

double ODE_CVODE::Get_Part_Count(const uint64_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step);
}

double ODE_CVODE::Get_Part_Count_PreviousTimeStep(const uint64_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step-1);;
}

void ODE_CVODE::Initialize(const Evolvix_Parsed_Model&){   
}
void ODE_CVODE::Start(TimeSeries_Counts_Manager& TSM_rpar){
       
    for (Time_Step = 1 ; Time_Step < Data_container[0].size(); Time_Step++) {

        Time_Global_Current = Data_container[0].at(Time_Step);
        Time_Global_LastTimeStep = Data_container[0].at(Time_Step-1);       
        TSM_rpar.Report_Requested_Counts(Time_Global_Current);
    }
}

void ODE_CVODE::PrepareForPause(){
    
}
void ODE_CVODE::Finalize(){
    
}
void ODE_CVODE::Set_Time_Stop(double){
    
}
