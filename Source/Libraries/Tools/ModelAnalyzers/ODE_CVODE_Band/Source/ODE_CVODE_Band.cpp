/* 
 * File:   ODE_CVODE_Band.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2013, 12:22 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODE_Band/ODE_CVODE_Band.h"

ODE_CVODE_Band::ODE_CVODE_Band() {
    SetOfCounts = NULL;
    cvode_mem = NULL;
    
}

ODE_CVODE_Band::~ODE_CVODE_Band() {
}

void ODE_CVODE_Band::Initialize(const ODE_CVODE_Band_input& Band_rpar) {
    NumberOfEquations = Band_rpar.NumberOfEquations;
    SetOfCounts = N_VNew_Serial(NumberOfEquations);
    SetOfAbsoluteTolerances = N_VNew_Serial(NumberOfEquations);
    SetOfCounts_PreviousTimeStep = N_VNew_Serial(NumberOfEquations);
    RelativeTolerance = Band_rpar.Relative_Tolerance;
    Initial_Time = Band_rpar.Initial_Time;
    Time_Stop = Band_rpar.Time_Stop;
    
    Upper_Band = 2; /* Must be less than the Number of Equations */
    Lower_Band = 2; /* Must be less than the Number of Equations. Bands can not be both 0 simultaneously */

    
    for(std::vector<int>::size_type i = 0; i != Band_rpar.Initial_Counts.size(); i++) {
        Data_container(SetOfCounts,i+1) = Band_rpar.Initial_Counts[i];
    }
    
    for(std::vector<int>::size_type i = 0; i != Band_rpar.Absolute_Tolerance.size(); i++) {
        Data_container(SetOfAbsoluteTolerances,i+1) = Band_rpar.Absolute_Tolerance[i];
    }
    
    /* Call CVodeCreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    cvode_mem = CVodeCreate(CV_BDF, CV_NEWTON);
    
    /* Call CVodeInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
   CVODE_status= CVodeInit(cvode_mem, Function_Converted, Initial_Time, SetOfCounts);
    
    /* Call CVodeSVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
   CVODE_status= CVodeSVtolerances(cvode_mem, RelativeTolerance, SetOfAbsoluteTolerances);
    
    /* Call CVBand to specify the CVBAND linear solver */
    CVODE_status= CVBand(cvode_mem, NumberOfEquations, Upper_Band, Lower_Band);
    
    /* Call CVodeSetStopTime to specify the Time_Stop */
   CVODE_status= CVodeSetStopTime(cvode_mem, Time_Stop);
}

double ODE_CVODE_Band::Get_Part_Count(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts, Part_ID_vpar);
}

double ODE_CVODE_Band::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts_PreviousTimeStep, Part_ID_vpar);    
}

void ODE_CVODE_Band::Initialize(const Evolvix_Internal_Representation&){   
}

void ODE_CVODE_Band::Start(TimeSeries_Counts_Manager& TSM_rpar){
    
    Initial_Time += 0.4;
    while(1) {
        Time_Global_LastTimeStep = Time_Global_Current;
        
        for(int i = 0; i < NumberOfEquations; i++) {
            Data_container(SetOfCounts_PreviousTimeStep,i+1) = Data_container(SetOfCounts,i+1);
        }
    
       CVODE_status= CVode(cvode_mem, Initial_Time, SetOfCounts, &Time_Global_Current, CV_ONE_STEP);
        TSM_rpar.Report_Requested_Counts(Time_Global_Current);
        
        if (CVODE_status == CV_TSTOP_RETURN) {
            break;
        }
    }

    /* Free SetOfCounts and SetOfAbsoluteTolerances vectors */    
    N_VDestroy_Serial(SetOfCounts);
    N_VDestroy_Serial(SetOfCounts_PreviousTimeStep);
    N_VDestroy_Serial(SetOfAbsoluteTolerances);

    /* Free integrator memory */
    CVodeFree(&cvode_mem);
    
}

void ODE_CVODE_Band::PrepareForPause(){
    
}
void ODE_CVODE_Band::Finalize(){
    
}
void ODE_CVODE_Band::Set_Time_Stop(double){
    
}

double ODE_CVODE_Band::Get_Interpolated_Time(const size_t Part_ID_vpar, const double Count_Input_vpar) {
    return Interpolate(Count_Input_vpar, Get_Part_Count_PreviousTimeStep(Part_ID_vpar), Get_Part_Count(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}

double ODE_CVODE_Band::Get_Interpolated_Count(const size_t Part_ID_vpar, const double Time_Input_vpar) {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Count(Part_ID_vpar), Get_Part_Count_PreviousTimeStep(Part_ID_vpar));
}

double ODE_CVODE_Band::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

 int ODE_CVODE_Band::Function_Converted(realtype t, N_Vector y, N_Vector ydot, void *user_data)
{
    realtype y1, y2, y3, yd1, yd3;
    
    y1 = Data_container(y,1);
    y2 = Data_container(y,2);
    y3 = Data_container(y,3);
    
    yd1 = Data_container(ydot,1) = RCONST(-0.04)*y1 + RCONST(1.0e4)*y2*y3;
    yd3 = Data_container(ydot,3) = RCONST(3.0e7)*y2*y2;
    Data_container(ydot,2) = -yd1 - yd3;
    
    return(0);
}