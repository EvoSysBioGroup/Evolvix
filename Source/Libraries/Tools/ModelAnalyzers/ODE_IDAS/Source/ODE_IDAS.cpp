/* 
 * File:   ODE_IDAS.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2013, 12:22 PM
 */

#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_IDAS/ODE_IDAS.h"

ODE_IDAS::ODE_IDAS() {
    AlgebraicVariables = NULL;
    ida_mem = NULL;
    
}

ODE_IDAS::~ODE_IDAS() {
}

void ODE_IDAS::Initialize(const ODE_Input_Index& Input_rpar) {
    NumberOfEquations = Input_rpar.NumberOfEquations;
    AlgebraicVariables = N_VNew_Serial(NumberOfEquations);
    DifferentialVariables = N_VNew_Serial(NumberOfEquations);
    SetOfAbsoluteTolerances = N_VNew_Serial(NumberOfEquations);
    AlgebraicVariables_PreviousTimeStep = N_VNew_Serial(NumberOfEquations);
    RelativeTolerance = Input_rpar.Relative_Tolerance;
    Initial_Time = Input_rpar.Initial_Time;
    Time_Stop = Input_rpar.Time_Stop;
    muVariables = Input_rpar.muVariables;
    muEquations = Input_rpar.muEquations;
    muValues.resize(muVariables.size());
    muExpression.resize(muEquations.size());
    
    for(std::vector<int>::size_type i = 0; i != NumberOfEquations; i++) {
        Data_container(AlgebraicVariables,i+1) = Input_rpar.Initial_Counts[i];
        muValues[i] = Data_container(AlgebraicVariables,i+1);
    }

    for(std::vector<int>::size_type i = NumberOfEquations; i != Input_rpar.Initial_Counts.size(); i++) {
        Data_container(DifferentialVariables,i-NumberOfEquations+1) = Input_rpar.Initial_Counts[i];
        muValues[i] = Data_container(DifferentialVariables,i-NumberOfEquations+1);
    }
    
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Absolute_Tolerance.size(); i++) {
        Data_container(SetOfAbsoluteTolerances,i+1) = Input_rpar.Absolute_Tolerance[i];
    }
    
    Function_Initialization();
    
    
    /* Call idaCreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    ida_mem = IDACreate();
    
    /* Gives a reference to the Object so the static Function "Function_Converted" can have access to the class member data structures required to parse the equations */
    ida_status= IDASetUserData(ida_mem, this);
    
    /* Call idaInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
    ida_status= IDAInit(ida_mem, Function_Converted, Initial_Time, AlgebraicVariables, DifferentialVariables);
   
    /* Call IDASVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
    ida_status= IDASVtolerances(ida_mem, RelativeTolerance, SetOfAbsoluteTolerances);
    
    /* Call CVDense to specify the CVDENSE dense linear solver */
    ida_status= IDADense(ida_mem, NumberOfEquations);
    
    /* Call IDASetStopTime to specify the Time_Stop */
    ida_status= IDASetStopTime(ida_mem, Time_Stop);
}

double ODE_IDAS::Get_Part_Count(const size_t Part_ID_vpar) const {
    return Data_container(AlgebraicVariables, Part_ID_vpar);
}

double ODE_IDAS::Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(AlgebraicVariables_PreviousTimeStep, Part_ID_vpar);    
}

void ODE_IDAS::Initialize(const Evolvix_Internal_Representation&){   
}

void ODE_IDAS::Start(TimeSeries_Counts_Manager& TSM_rpar){
    
    Initial_Time += 0.4;
    while(1) {
        Time_Global_LastTimeStep = Time_Global_Current;
        
        for(int i = 0; i < NumberOfEquations; i++) {
            Data_container(AlgebraicVariables_PreviousTimeStep,i+1) = Data_container(AlgebraicVariables,i+1);
        }
    
       ida_status= IDASolve(ida_mem, Initial_Time, &Time_Global_Current, AlgebraicVariables, DifferentialVariables, IDA_ONE_STEP);

        TSM_rpar.Report_Requested_Counts(Time_Global_Current);
        
        
        if (ida_status == IDA_TSTOP_RETURN) {
            break;
        }
    }

    /* Free AlgebraicVariables and SetOfAbsoluteTolerances vectors */    
    N_VDestroy_Serial(AlgebraicVariables);
    N_VDestroy_Serial(DifferentialVariables);
    N_VDestroy_Serial(AlgebraicVariables_PreviousTimeStep);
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

void ODE_IDAS::Function_Initialization()
{

    try {
    
        for (size_t i = 0; i < muExpression.size(); i++){
            for (size_t j = 0; j < muValues.size(); j++){
                muExpression[i].DefineVar(muVariables[j], &muValues[j]);
            }
            muExpression[i].SetExpr(muEquations[i]);
        }
    
    } catch (mu::Parser::exception_type &e)
    
    {
        std::cout << e.GetMsg() << std::endl;
    }
}

 int ODE_IDAS::Function_Converted(realtype t, N_Vector Algebraic, N_Vector Differential, N_Vector Residual, void *user_data)
{
    ODE_IDAS* Solver_ref = reinterpret_cast<ODE_IDAS*>(user_data);
    for (size_t i = 0; i < Solver_ref->NumberOfEquations; i++){
        Solver_ref->muValues[i] = Data_container(Algebraic,i+1);
    }
    for (size_t i = Solver_ref->NumberOfEquations; i < Solver_ref->muValues.size(); i++){
        Solver_ref->muValues[i] = Data_container(Differential,i-Solver_ref->NumberOfEquations+1);
    }
    try {
        for (size_t i = 0; i < Solver_ref->muExpression.size(); i++){
            Data_container(Residual,i+1) = Solver_ref->muExpression[i].Eval();
        }
    }
    
    catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
        return (-1);
    }

    return(0);
}
