/* 
 * File:   ODE_IDAS.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2013, 12:22 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_IDAS/ODE_IDAS.h"

ODE_IDAS::ODE_IDAS() {
    SetOfCounts = NULL;
    ida_mem = NULL;
    
}

ODE_IDAS::~ODE_IDAS() {
}

void ODE_IDAS::Initialize(const ODE_Input_Index& Input_rpar) {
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
    
    /* Call IDACreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    ida_mem = IDACreate();
    
    /* Call CVodeInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
   IDA_status= IDAInit(ida_mem, Function_Converted, Initial_Time, SetOfCounts);
    
    /* Call CVodeSVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
   IDA_status= IDASVtolerances(ida_mem, RelativeTolerance, SetOfAbsoluteTolerances);
    
    /* Call CVDense to specify the CVDENSE dense linear solver */
    IDA_status= IDASolver(Solver_type);
    
    /* Call CVodeSetStopTime to specify the Time_Stop */
   IDA_status= IDASetStopTime(ida_mem, Time_Stop);
}

double ODE_IDAS::Get_Part_Count(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts, Part_ID_vpar);
}

double ODE_IDAS::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(SetOfCounts_PreviousTimeStep, Part_ID_vpar);    
}

void ODE_IDAS::Initialize(const Evolvix_Internal_Representation&){   
}

void ODE_IDAS::Start(TimeSeries_Counts_Manager& TSM_rpar){
    
    Initial_Time += 0.4;
    while(1) {
        Time_Global_LastTimeStep = Time_Global_Current;
        
        for(int i = 0; i < NumberOfEquations; i++) {
            Data_container(SetOfCounts_PreviousTimeStep,i+1) = Data_container(SetOfCounts,i+1);
        }
    
       IDA_status= IDASolve(ida_mem, Initial_Time, SetOfCounts, &Time_Global_Current, CV_ONE_STEP);
        TSM_rpar.Report_Requested_Counts(Time_Global_Current);
        
        if (IDA_status == IDA_TSTOP_RETURN) {
            break;
        }
    }

    /* Free SetOfCounts and SetOfAbsoluteTolerances vectors */    
    N_VDestroy_Serial(SetOfCounts);
    N_VDestroy_Serial(SetOfCounts_PreviousTimeStep);
    N_VDestroy_Serial(SetOfAbsoluteTolerances);

    /* Free integrator memory */
    IDAFree(&ida_mem);
    
}

void ODE_IDAS::PrepareForPause(){
    
}
void ODE_IDAS::Finalize(){
    
}
void ODE_IDAS::Set_Time_Stop(double){
    
}

double ODE_IDAS::Get_Interpolated_Time(const size_t Part_ID_vpar, const double Count_Input_vpar) {
    return Interpolate(Count_Input_vpar, Get_Part_Count_PreviousTimeStep(Part_ID_vpar), Get_Part_Count(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}

double ODE_IDAS::Get_Interpolated_Count(const size_t Part_ID_vpar, const double Time_Input_vpar) {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Count(Part_ID_vpar), Get_Part_Count_PreviousTimeStep(Part_ID_vpar));
}

double ODE_IDAS::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

 int ODE_IDAS::Function_Converted(realtype t, N_Vector y, N_Vector ydot, void *user_data)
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

int ODE_IDAS::IDASolver(int Solver_type_vpar)
{
    int Solver = 0;
    switch (Solver_type_vpar){
        case 1:
            Solver = (IDADense(ida_mem, NumberOfEquations));
            break;
            
        case 2:
            Upper_Band = NumberOfEquations-1; /* Must be less than the Number of Equations */
            Lower_Band = NumberOfEquations-1; /* Must be less than the Number of Equations. Bands can not be both 0 simultaneously */
            Solver = (IDABand(ida_mem , NumberOfEquations, Upper_Band, Lower_Band));
            break;
            
        case 3:
            Solver = (IDASpbcg(ida_mem, PREC_NONE, 0));
            break;
            
        case 4:
            Solver = (IDASpgmr(ida_mem, PREC_NONE, 0));
            break;
            
        case 5:
            Solver = (IDASptfqmr(ida_mem, PREC_NONE, 0));
            break;
    }
    return Solver;
}