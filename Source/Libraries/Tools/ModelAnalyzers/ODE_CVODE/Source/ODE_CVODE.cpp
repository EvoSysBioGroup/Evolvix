/* 
 * File:   Cvodex.cpp
 * Author: Owner
 * 
 * Created on July 18, 2012, 4:12 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE/ODE_CVODE.h"

ODE_CVode::ODE_CVode() {  

   Data_container.resize(2);
    
}

ODE_CVode::~ODE_CVode() {
}

void ODE_CVode::Initialize() {

    Data_container[0].push_back(0) ;     Data_container[1].push_back(1);
    Data_container[0].push_back(1.464656811);     Data_container[1].push_back(1.051493594);
    Data_container[0].push_back(2.929313623);     Data_container[1].push_back(1.105578907);
    Data_container[0].push_back(4.393970434);     Data_container[1].push_back(1.162380019);
    Data_container[0].push_back(5.858627246);     Data_container[1].push_back(1.222026465);
    Data_container[0].push_back(12.39239455);     Data_container[1].push_back(1.52);
    Data_container[0].push_back(18.92616185);     Data_container[1].push_back(1.90);
    Data_container[0].push_back(25.45992915);     Data_container[1].push_back(2.36);
    Data_container[0].push_back(31.99369646);     Data_container[1].push_back(2.94);
    Data_container[0].push_back(40.14208072);     Data_container[1].push_back(3.83);
    Data_container[0].push_back(48.29046498);     Data_container[1].push_back(4.97);
    Data_container[0].push_back(56.43884924);     Data_container[1].push_back(6.41);
    Data_container[0].push_back(64.58723335);     Data_container[1].push_back(8.18);
    Data_container[0].push_back(73.33724335);     Data_container[1].push_back(10.49);
    Data_container[0].push_back(82.08752335);     Data_container[1].push_back(13.26);
    Data_container[0].push_back(90.83723435);     Data_container[1].push_back(16.45);
    Data_container[0].push_back(99.58726335);     Data_container[1].push_back(19.99);
    Data_container[0].push_back(108.3372335);     Data_container[1].push_back(23.76);
    Data_container[0].push_back(117.0872335);     Data_container[1].push_back(27.56);
    Data_container[0].push_back(125.8372335);     Data_container[1].push_back(31.27);
    Data_container[0].push_back(134.5872335);     Data_container[1].push_back(34.05);
    Data_container[0].push_back(143.3372335);     Data_container[1].push_back(37.75);
    Data_container[0].push_back(152.0872335);     Data_container[1].push_back(40.36);
    Data_container[0].push_back(160.8372335);     Data_container[1].push_back(42.53);
    Data_container[0].push_back(166.8372335);     Data_container[1].push_back(51.27);
    Data_container[0].push_back(170.5872335);     Data_container[1].push_back(64.05);
    Data_container[0].push_back(174.3372335);     Data_container[1].push_back(77.75);
    Data_container[0].push_back(180.0872335);     Data_container[1].push_back(80.36);
    Data_container[0].push_back(190.8372335);     Data_container[1].push_back(92.53);

}

double ODE_CVode::Get_Part_Count(const size_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step);
}

double ODE_CVode::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container[Part_ID_vpar].at(Time_Step-1);;
}

void ODE_CVode::Initialize(const Evolvix_Internal_Representation&){   
}
void ODE_CVode::Start(TimeSeries_Counts_Manager& TSM_rpar){
       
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

double ODE_CVode::Get_Interpolated_Time(const size_t Part_ID_vpar, const double Count_Input_vpar) {
    return Interpolate(Count_Input_vpar, Get_Part_Count_PreviousTimeStep(Part_ID_vpar), Get_Part_Count(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}

double ODE_CVode::Get_Interpolated_Count(const size_t Part_ID_vpar, const double Time_Input_vpar) {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Count(Part_ID_vpar), Get_Part_Count_PreviousTimeStep(Part_ID_vpar));
}

double ODE_CVode::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}