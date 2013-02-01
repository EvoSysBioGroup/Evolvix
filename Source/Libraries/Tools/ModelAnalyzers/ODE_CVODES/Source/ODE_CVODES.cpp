/* 
 * File:   ODE_CVODES.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2013, 12:22 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODES/ODE_CVODES.h"

ODE_CVODES::ODE_CVODES() {
    SetOfCounts = NULL;
    cvode_mem = NULL;
    
}

ODE_CVODES::~ODE_CVODES() {
}

void ODE_CVODES::Initialize(const ODE_Input_Index& Input_rpar) {
    NumberOfEquations = Input_rpar.NumberOfEquations;
    SetOfCounts = N_VNew_Serial(NumberOfEquations);
    SetOfAbsoluteTolerances = N_VNew_Serial(NumberOfEquations);
    SetOfCounts_PreviousTimeStep = N_VNew_Serial(NumberOfEquations);
    RelativeTolerance = Input_rpar.Relative_Tolerance;
    Initial_Time = Input_rpar.Initial_Time;
    Time_Stop = Input_rpar.Time_Stop;
    Solver_type = Input_rpar.Solver;
    
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Initial_Counts.size(); i++) {
        Data_container(SetOfCounts,i+1) = Input_rpar.Initial_Counts[i];
    }
    
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Absolute_Tolerance.size(); i++) {
        Data_container(SetOfAbsoluteTolerances,i+1) = Input_rpar.Absolute_Tolerance[i];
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
    
    /* Call CVDense to specify the CVDENSE dense linear solver */
    CVODE_status= CVodeSolver(Solver_type);
    
    /* Call CVodeSetStopTime to specify the Time_Stop */
   CVODE_status= CVodeSetStopTime(cvode_mem, Time_Stop);
}

double ODE_CVODES::Get_Part_Count(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts, Part_ID_vpar);
}

double ODE_CVODES::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts_PreviousTimeStep, Part_ID_vpar);    
}

void ODE_CVODES::Initialize(const Evolvix_Internal_Representation&){   
}

void ODE_CVODES::Start(TimeSeries_Counts_Manager& TSM_rpar){
    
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

void ODE_CVODES::PrepareForPause(){
    
}
void ODE_CVODES::Finalize(){
    
}
void ODE_CVODES::Set_Time_Stop(double){
    
}

double ODE_CVODES::Get_Interpolated_Time(const size_t Part_ID_vpar, const double Count_Input_vpar) {
    return Interpolate(Count_Input_vpar, Get_Part_Count_PreviousTimeStep(Part_ID_vpar), Get_Part_Count(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}

double ODE_CVODES::Get_Interpolated_Count(const size_t Part_ID_vpar, const double Time_Input_vpar) {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Count(Part_ID_vpar), Get_Part_Count_PreviousTimeStep(Part_ID_vpar));
}

double ODE_CVODES::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

 int ODE_CVODES::Function_Converted(realtype t, N_Vector y, N_Vector ydot, void *user_data)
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

int ODE_CVODES::CVodeSolver(int Solver_type_vpar)
{
    int Solver = 0;
    switch (Solver_type_vpar){
        case 1:
            Solver = (CVDense(cvode_mem, NumberOfEquations));
            break;
            
        case 2:
            Upper_Band = NumberOfEquations-1; /* Must be less than the Number of Equations */
            Lower_Band = NumberOfEquations-1; /* Must be less than the Number of Equations. Bands can not be both 0 simultaneously */
            Solver = (CVBand(cvode_mem , NumberOfEquations, Upper_Band, Lower_Band));
            break;
            
        case 3:
            Solver = (CVSpbcg(cvode_mem, PREC_NONE, 0));
            break;
            
        case 4:
            Solver = (CVSpgmr(cvode_mem, PREC_NONE, 0));
            break;
            
        case 5:
            Solver = (CVSptfqmr(cvode_mem, PREC_NONE, 0));
            break;
    }
    return Solver;
}