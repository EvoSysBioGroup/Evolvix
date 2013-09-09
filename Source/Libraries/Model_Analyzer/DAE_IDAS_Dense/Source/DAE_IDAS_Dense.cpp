
///
///  @file  DAE_IDAS_Dense.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 01/08/2013  Authors and contributors as listed in the corresponding
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification,
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice,
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice,
///     this list of conditions and the following disclaimer in the documentation
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor
///     the names of other contributors to the project may be used to endorse or promote
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"

namespace EMA = Evolvix::Model_Analyzer;

EMA::DAE_IDAS_Dense::DAE_IDAS_Dense() {
    StateVariables = NULL;
    ida_mem = NULL;
}

EMA::DAE_IDAS_Dense::~DAE_IDAS_Dense() {
}

void EMA::DAE_IDAS_Dense::Initialize(const Evolvix::Internal_Rep::Interface_Output& IDAS_rpar) {

    NumberOfParts = (int)IDAS_rpar.Get_EIR__Part__ID_Maximal(); //It takes the dots into consideration so thats why it divides
    
    StateVariables = N_VNew_Serial(NumberOfParts);
    DerivativeVariables = N_VNew_Serial(NumberOfParts);
    StateVariables_PreviousTimeStep = N_VNew_Serial(NumberOfParts);
    N_Vector Constraints = N_VNew_Serial(NumberOfParts);
    N_VConst(1.0, Constraints);
    RelativeTolerance = IDAS_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__RelativeTolerance();
    Time_Start = IDAS_rpar.Get_EIR__Time__Simulation_Start();
    Time_Stop = IDAS_rpar.Get_EIR__Time__Simulation_Stop() + RelativeTolerance;
    Step_Size = IDAS_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__InitialStepsize();    
    
    for(std::vector<int>::size_type i = 0; i != NumberOfParts; i++) {
        Data_container(StateVariables,i) = IDAS_rpar.Get_EIR__Part__Amount_Initial(i);
        muValues.push_back(Data_container(StateVariables,i));
        muVariables.push_back(IDAS_rpar.Get_EIR__Part__Memo_ID(i));
    }

    for(std::vector<int>::size_type i = 0; i != IDAS_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__ID_Maximal(); i++){
        if( IDAS_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__Exists(i)){
            muEquations.push_back(IDAS_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(i));
        }
    }

    for(std::vector<int>::size_type i = 0; i != NumberOfParts; i++) {
        muValues.push_back(0);
        muVariables.push_back(IDAS_rpar.Get_EIR__Part__Memo_ID(i) + "d");
        Set_DerivativeValues(i);
        Data_container(DerivativeVariables, i) = muValues.back();
    }
    
    Initialize_Equations();
    
    for (TimeSeries_ID Current_TimeSeries = 0; Current_TimeSeries < IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(); Current_TimeSeries++){
        if(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TimeSeries) == false){
        
            if(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries) != -1.0e100){
                
                for (Part_ID Observed_Part = 0; Observed_Part < IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries); Observed_Part++) {
                    std::ostringstream rootFunc;
                    
                    muRootValues.push_back(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TimeSeries));
                    rootFunc << IDAS_rpar.Get_EIR__Part__Memo_ID(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << " - (" << muRootValues.back() << ")";
                    muRoots.push_back(rootFunc.str());
                }
            }
            
            if(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries) != 1.0e100){
                for (Part_ID Observed_Part = 0; Observed_Part < IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries); Observed_Part++) {
                    std::ostringstream rootFunc;
                
                    muRootValues.push_back(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TimeSeries));
                    rootFunc << IDAS_rpar.Get_EIR__Part__Memo_ID(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << " - (" << muRootValues.back() << ")";
                    muRoots.push_back(rootFunc.str());
                }
            }
        
            if(!IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Current_TimeSeries).empty()){
                for (Part_ID Observed_Part = 0; Observed_Part < IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Current_TimeSeries); Observed_Part++) {
                    std::ostringstream rootFunc;
                    size_t current;
                    size_t next = -1;
                    std::string token;
                    std::string Values = IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Current_TimeSeries);
                    
                    do {
                        current = next + 1;
    
                        next = Values.find_first_of(",", current);
                        token = Values.substr(current, next - current);
                        token.erase(remove_if(token.begin(), token.end(), isspace), token.end());
                        muRootValues.push_back(atof(token.c_str()));
                        rootFunc << IDAS_rpar.Get_EIR__Part__Memo_ID(IDAS_rpar.Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Current_TimeSeries, Observed_Part)) << " - (" <<  muRootValues.back() << ")";
                        muRoots.push_back(rootFunc.str());
                        
                    }
                    while (next != std::string::npos);
                }
            }
        }
    }
    
    Initialize_Roots();
    
    /* Call idaCreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    ida_mem = IDACreate();
    
    /* Gives a reference to the Object so the static Function "DAE_System" can have access to the class member data structures required to parse the equations */
    ida_status= IDASetUserData(ida_mem, this);
    
    /* Call idaInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
    ida_status= IDAInit(ida_mem, DAE_System, Time_Start, StateVariables, DerivativeVariables);
   
    ida_status= IDASetConstraints(ida_mem, Constraints);
    
    /* Call IDASVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
    ida_status= IDASStolerances(ida_mem,  RelativeTolerance,  RelativeTolerance);
    
    /* Call IDARootInit to initialize the roots*/
    if(!muRoots.empty()){
        ida_status= IDARootInit(ida_mem, muRoots.size(), Root_Equations);
    }
    
    /* Call IDADense to specify the CVDENSE dense linear solver */
    ida_status= IDADense(ida_mem, NumberOfParts);
    
    /* Call IDASetStopTime to specify the Time_Stop */
    ida_status= IDASetStopTime(ida_mem, Time_Stop);
    
}

double EMA::DAE_IDAS_Dense::Get_Part_Amount(const size_t Part_ID_vpar) const {
    return Data_container(StateVariables, Part_ID_vpar);
}

double EMA::DAE_IDAS_Dense::Get_Part_Amount_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(StateVariables_PreviousTimeStep, Part_ID_vpar);
}

void EMA::DAE_IDAS_Dense::Start(Evolvix::Query::TimeSeries_Amounts_Manager& TSM_rpar){
    TSM_rpar.Model_ref = this;
    Time_Start += Step_Size;
    Time_Global_Current = Time_Start;
    
    int* rootsfound = new int(muRoots.size());
    
    int c = 0;
    
    while(1) {
        Time_Global_LastTimeStep = Time_Global_Current;
        
        for(int i = 0; i < NumberOfParts; i++) {
            Data_container(StateVariables_PreviousTimeStep,i) = Data_container(StateVariables,i);
        }


        
       ida_status= IDASolve(ida_mem, Time_Start, &Time_Global_Current, StateVariables, DerivativeVariables, IDA_ONE_STEP);


        if(Time_Global_Current > 100){
            long b;
            realtype a;
            c++;
            IDAGetLastStep(ida_mem, &a);
            IDAGetNumResEvals(ida_mem, &b);
            
            std::cout << a <<  " " << b << " " << c << " " << Time_Global_Current << std::endl;
        }
        
        TSM_rpar.Report_Requested_Amounts(Time_Global_Current);
        if (ida_status == IDA_ROOT_RETURN) {
            IDAGetRootInfo(ida_mem, rootsfound);
            std::cout << rootsfound[0] << " " << rootsfound[1] << " " << rootsfound[2] << " " << rootsfound[3] << " // " << " " << Time_Global_Current << std::endl;
        }
        
        if (ida_status == IDA_TSTOP_RETURN) {
            break;
        }
        
        if(ida_status < 0){
            switch (ida_status) {
                case IDA_MEM_NULL:
                    std::cout << "failed to get convergence of the Newton iterations" << std::endl;
                    break;

                case IDA_BAD_EWT:
                    std::cout << "Some component of the error weight vector is zero (illegal), either for the input value of y0 or a corrected value."<< std::endl;
                    break;
                    
                case IDA_FIRST_RES_FAIL:
                    std::cout << "The user’s residual function returned a recoverable error ﬂag on the ﬁrst call, but IDACalcIC was unable to recover."<< std::endl;
                    break;
                    
                case IDA_NO_RECOVERY:
                    std::cout << "The user’s residual function, or the linear solver’s setup or solve function had a recoverable error, but IDACalcIC was unable to recover" << std::endl;
                    break;
                    
                case IDA_CONV_FAIL:
                    std::cout << "failed to get convergence of the Newton iterations"<< std::endl;
                    break;

                case IDA_CONSTR_FAIL:
                    std::cout << "IDACalcIC was unable to ﬁnd a solution satisfying the inequality constraints"<< std::endl;
                    break;

                case IDA_LINESEARCH_FAIL:
                    std::cout << "The linesearch algorithm failed to ﬁnd a solution with a step larger than steptol in weighted RMS norm"<< std::endl;
                    break;
    
                case IDA_ILL_INPUT:
                    std::cout << "One of the input arguments was illegal"<< std::endl;
                    break;
                    
                case IDA_LSETUP_FAIL:
                    std::cout << "The linear solver’s setup function failed in an unrecoverable manner"<< std::endl;
                    break;
                    
                case IDA_LINIT_FAIL:
                    std::cout << "The linear solver’s initialization function failed"<< std::endl;
                    break;
                    
                case IDA_LSOLVE_FAIL:
                    std::cout << "The linear solver’s solve function failed in an unrecoverable manner"<< std::endl;
                    break;

                case IDA_RES_FAIL:
                    std::cout << "The user’s residual function returned a nonrecoverable error ﬂag" << std::endl;
                    break;
                    
                case IDA_TOO_MUCH_WORK:
                    std::cout << "The solver took mxstep internal steps but could not reach tout." << std::endl;
                    break;
                    
                case IDA_TOO_MUCH_ACC:
                    std::cout << "The solver could not satisfy the accuracy demanded by the user for some internal step" << std::endl;
                    break;
                    
                case IDA_ERR_FAIL:
                    std::cout << "Error test failures occurred too many times during one internal tim step or minimum step size was reached" << std::endl;
                    break;
                    
                default:
                    std::cout << "Unknown error, check IDAS Documentation Pag 174 for more info. Error Number: " << ida_status << std::endl;
                    break;
            }
            exit(EXIT_FAILURE);
        }
    }

    delete[] rootsfound;
    
    /* Free StateVariables and SetOfAbsoluteTolerances vectors */    
    N_VDestroy_Serial(StateVariables);
    N_VDestroy_Serial(DerivativeVariables);
    N_VDestroy_Serial(StateVariables_PreviousTimeStep);

    /* Free integrator memory */
    IDAFree(&ida_mem);
    
}

void EMA::DAE_IDAS_Dense::PrepareForPause(){
    
}
void EMA::DAE_IDAS_Dense::Finalize(){
    
}
void EMA::DAE_IDAS_Dense::Set_Time_Stop(double){
    
}

double EMA::DAE_IDAS_Dense::Get_Interpolated_Time(const Evolvix::Part_ID Part_ID_vpar, const double Amount_Input_vpar) const {    
    return Time_Global_Current;
}
 
double EMA::DAE_IDAS_Dense::Get_Interpolated_Amount(const Evolvix::Part_ID Part_ID_vpar, const double Time_Input_vpar) const {
    N_Vector Interpolated_Values = N_VNew_Serial(NumberOfParts);
    IDAGetDky(ida_mem, Time_Input_vpar, 0, Interpolated_Values);
    return Data_container(Interpolated_Values, Part_ID_vpar);
}


void EMA::DAE_IDAS_Dense::Set_DerivativeValues(size_t i){
    mu::Parser muDerivExp;
    std::string Derivative = muVariables.back();
    Derivative = muEquations[i].substr(Derivative.size()+1, std::string::npos);
    Derivative.insert(0,"0");
    muDerivExp.DefineFun("nCr", nCr);
    muDerivExp.SetExpr(Derivative);
    Link_Variables_To_Amounts(muDerivExp);
    
    try {
        muValues.back() = muDerivExp.Eval();
    }
    
    catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
    }
        
}

void EMA::DAE_IDAS_Dense::Initialize_Equations()
{
    muExpression.resize(muEquations.size());
    try {
    
        for (size_t i = 0; i < muExpression.size(); i++){
            muExpression[i].DefineFun("nCr", nCr);
            muExpression[i].SetExpr(muEquations[i]);
            Link_Variables_To_Amounts(muExpression[i]);
        }
    
    } catch (mu::Parser::exception_type &e)
    
    {
        std::cout << e.GetMsg() << std::endl;
    }
}

void EMA::DAE_IDAS_Dense::Initialize_Roots()
{
    if(!muRoots.empty()){
        muExpression.resize(muExpression.size()+muRoots.size());
        try {
            size_t j=0;
            for (size_t i = muEquations.size(); i < muExpression.size(); i++){
                muExpression[i].SetExpr(muRoots[j]);
                Link_Variables_To_Amounts(muExpression[i]);
                j++;
            }
            
        } catch (mu::Parser::exception_type &e)
        
        {
            std::cout << e.GetMsg() << std::endl;
        }
    }
}

void EMA::DAE_IDAS_Dense::Link_Variables_To_Amounts(mu::Parser& Expression) {
    try {
        
        mu::varmap_type UsedVariables = Expression.GetUsedVar();
        mu::varmap_type::const_iterator Var_it = UsedVariables.begin();
    
        for(; Var_it != UsedVariables.end(); ++Var_it) {
            std::string Memo_ID = Var_it->first;
            std::vector<std::string>::iterator Memo_ID_it = std::find(muVariables.begin(), muVariables.end(), Memo_ID);
            Part_ID ID = Memo_ID_it - muVariables.begin();
            Expression.DefineVar(Memo_ID, &muValues[ID]);
        }
                
    } catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
    }
    
}

int EMA::DAE_IDAS_Dense::DAE_System(realtype t, N_Vector States, N_Vector Derivatives, N_Vector Residual, void *user_data)
{
    DAE_IDAS_Dense* Solver_ref = reinterpret_cast<DAE_IDAS_Dense*>(user_data);
    for (size_t i = 0; i < Solver_ref->NumberOfParts; i++){
        Solver_ref->muValues[i] = Data_container(States,i);
    }
    for (size_t i = Solver_ref->NumberOfParts; i < Solver_ref->muValues.size(); i++){
        Solver_ref->muValues[i] = Data_container(Derivatives,i-Solver_ref->NumberOfParts);
    }
    try {
        for (size_t i = 0; i < Solver_ref->muEquations.size(); i++){
            Data_container(Residual,i) = Solver_ref->muExpression[i].Eval();
        }
    }
    
    catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
        return (-1);
    }

    return(0);
}

int EMA::DAE_IDAS_Dense::Root_Equations(realtype t, N_Vector States, N_Vector Derivatives, realtype *Roots, void *user_data)
{
    DAE_IDAS_Dense* Solver_ref = reinterpret_cast<DAE_IDAS_Dense*>(user_data);
    try {
        size_t j=0;
        for (size_t i = Solver_ref->muEquations.size(); i < Solver_ref->muExpression.size(); i++){
            Roots[j] = Solver_ref->muExpression[i].Eval();
            j++;
        }
    }
    catch (mu::Parser::exception_type &e)
    {
        std::cout << e.GetMsg() << std::endl;
        return (-1);
    }
    
    return(0);
}
