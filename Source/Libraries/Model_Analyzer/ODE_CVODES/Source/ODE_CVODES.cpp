/* 
 * File:   ODE_CVODES.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2013, 12:22 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_CVODES/ODE_CVODES.h"
#include "muParser.h"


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
    muVariables = Input_rpar.muVariables;
    muEquations = Input_rpar.muEquations;
    muExpression.resize(muEquations.size());
    muValues.resize(muVariables.size());
    
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Initial_Counts.size(); i++) {
        Data_container(SetOfCounts,i+1) = Input_rpar.Initial_Counts[i];
        muValues[i] = Data_container(SetOfCounts,i+1);
    }
    
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Absolute_Tolerance.size(); i++) {
        Data_container(SetOfAbsoluteTolerances,i+1) = Input_rpar.Absolute_Tolerance[i];
    }
    
    Function_Initialization();
    
    
    /* Call CVodeCreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    cvode_mem = CVodeCreate(CV_BDF, CV_NEWTON);
    
    /* Gives a reference to the Object so the static Function "Function_Converted" can have access to the class member data structures required to parse the equations */
    CVODE_status= CVodeSetUserData(cvode_mem, this);
    
    /* Call CVodeInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
    CVODE_status= CVodeInit(cvode_mem, Function_Converted, Initial_Time, SetOfCounts);
    /* Call CVodeSVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
    CVODE_status= CVodeSVtolerances(cvode_mem, RelativeTolerance, SetOfAbsoluteTolerances);
    
    /* Call CVDense to specify the CVDENSE dense linear solver */
    CVODE_status= CVDense(cvode_mem, NumberOfEquations);
    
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

void ODE_CVODES::Function_Initialization()
{

    try {

        for (size_t i = 0; i < NumberOfEquations; i++){
            for (size_t j = 0; j < NumberOfEquations; j++){
                muExpression[i].DefineVar(muVariables[j], &muValues[j]);
            }
            muExpression[i].SetExpr(muEquations[i]);
        }
    
    } catch (mu::Parser::exception_type &e)
    
    {
        std::cout << e.GetMsg() << std::endl;
    }
}

 int ODE_CVODES::Function_Converted(realtype t, N_Vector SetOfCounts, N_Vector ydot, void *user_data)
{
    ODE_CVODES* Solver_ref = reinterpret_cast<ODE_CVODES*>(user_data);
    for (size_t i = 0; i < Solver_ref->NumberOfEquations; i++){
        Solver_ref->muValues[i] = Data_container(SetOfCounts,i+1);
    }
    try {
        for (size_t i = 0; i < Solver_ref->NumberOfEquations; i++){
            Data_container(ydot,i+1) = Solver_ref->muExpression[i].Eval();
        }
    }
    
    catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
    }

    return(0);
}
