/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE/ODE_CVODE.h"

ODE_CVode::ODE_CVode() {  

   Data_container.resize(6);
    
}

ODE_CVode::~ODE_CVode() {
}

void ODE_CVode::Initialize(const char * input) {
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

double ODE_CVode::Get_Part_Count(const uint64_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step);
}

double ODE_CVode::Get_Part_Count_PreviousTimeStep(const uint64_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step-1);;
}

void ODE_CVode::Initialize(const Evolvix_Parsed_Model&){   
}
void ODE_CVode::Start(TimeSeries__Counts_Manager& TSM_rpar){
       
    for (Time_Step = 1 ; Time_Step < Data_container[0].size(); Time_Step++) {

        Time_Global_Current = Data_container[0].at(Time_Step);
        Time_Global_LastTimeStep = Data_container[0].at(Time_Step-1);       
        TSM_rpar.Report_Requested_Counts(Time_Global_Current);
    }
}

void ODE_CVode::PrepareForPause(){
    
}
void ODE_CVode::Finalize(){
    
}
void ODE_CVode::Set_Time_Stop(double){
    
}

double ODE_CVode::Get_Interpolated_Time(const uint64_t Part_ID_vpar, const double Count_Input_vpar) {
    return Interpolate(Count_Input_vpar, Get_Part_Count_PreviousTimeStep(Part_ID_vpar), Get_Part_Count(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}

double ODE_CVode::Get_Interpolated_Count(const uint64_t Part_ID_vpar, const double Time_Input_vpar) {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Count(Part_ID_vpar), Get_Part_Count_PreviousTimeStep(Part_ID_vpar));
}

double ODE_CVode::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}