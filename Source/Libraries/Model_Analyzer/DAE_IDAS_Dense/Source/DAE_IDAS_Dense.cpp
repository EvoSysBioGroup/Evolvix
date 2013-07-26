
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
    AlgebraicVariables = NULL;
    ida_mem = NULL;
}

EMA::DAE_IDAS_Dense::~DAE_IDAS_Dense() {
}

void EMA::DAE_IDAS_Dense::Initialize(const Internal_Rep::Interface_Output& Input_rpar) {

    NumberOfParts = Input_rpar.Get_EIR__Part__ID_Maximal(); //It takes the dots into consideration so thats why it divides
    
    AlgebraicVariables = N_VNew_Serial(NumberOfParts);
    DifferentialVariables = N_VNew_Serial(NumberOfParts);
    AlgebraicVariables_PreviousTimeStep = N_VNew_Serial(NumberOfParts);
    
    RelativeTolerance = Input_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__RelativeTolerance();
    Time_Start = Input_rpar.Get_EIR__Time__Simulation_Start();
    Time_Stop = Input_rpar.Get_EIR__Time__Simulation_Stop() + RelativeTolerance;
    Step_Size = Input_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__InitialStepsize();

    
    for(std::vector<int>::size_type i = 0; i != NumberOfParts; i++) {
        Data_container(AlgebraicVariables,i+1) = Input_rpar.Get_EIR__Part__Amount_Initial(i);
        muValues.push_back(Data_container(AlgebraicVariables,i+1));
        muVariables.push_back(Input_rpar.Get_EIR__Part__Memo_ID(i));
    }

    for(std::vector<int>::size_type i = 0; i != NumberOfParts; i++) {
        Data_container(DifferentialVariables, i+1) = 0;
        muValues.push_back(0);
        muVariables.push_back(Input_rpar.Get_EIR__Part__Memo_ID(i) + "d");
    }
    for(std::vector<int>::size_type i = 0; i != Input_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__ID_Maximal(); i++){
        if( Input_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__Exists(i)){
            muEquations.push_back(Input_rpar.Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(i));
        }
    }
    
    muExpression.resize(muEquations.size());
    Function_Initialization();
    
    /* Call idaCreate to create the solver memory and specify the
     * Backward Differentiation Formula and the use of a Newton iteration */
    ida_mem = IDACreate();
    
    /* Gives a reference to the Object so the static Function "Function_Converted" can have access to the class member data structures required to parse the equations */
    ida_status= IDASetUserData(ida_mem, this);
    
    /* Call idaInit to initialize the integrator memory and specify the
     * user's right hand side function in y'=f(t,y), the inital time T0, and
     * the initial dependent variable vector y. */
    ida_status= IDAInit(ida_mem, Function_Converted, Time_Start, AlgebraicVariables, DifferentialVariables);
   
    /* Call IDASVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
    ida_status= IDASStolerances(ida_mem, RelativeTolerance, RelativeTolerance*RelativeTolerance);
    
    /* Call CVDense to specify the CVDENSE dense linear solver */
    ida_status= IDADense(ida_mem, NumberOfParts);
    
    /* Call IDASetStopTime to specify the Time_Stop */
    ida_status= IDASetStopTime(ida_mem, Time_Stop);
    
}

double EMA::DAE_IDAS_Dense::Get_Part_Amount(const size_t Part_ID_vpar) const {
    return Data_container(AlgebraicVariables, Part_ID_vpar+1);
}

double EMA::DAE_IDAS_Dense::Get_Part_Amount_PreviousTimeStep(const size_t Part_ID_vpar) const {
    return Data_container(AlgebraicVariables_PreviousTimeStep, Part_ID_vpar+1);
}

void EMA::DAE_IDAS_Dense::Start(Query::TimeSeries_Amounts_Manager& TSM_rpar){
    TSM_rpar.Model_ref = this;
    Time_Start += Step_Size;
    Time_Global_Current = 0;
    while(1) {
        Time_Global_LastTimeStep = Time_Global_Current;
        
        for(int i = 0; i < NumberOfParts; i++) {
            Data_container(AlgebraicVariables_PreviousTimeStep,i+1) = Data_container(AlgebraicVariables,i+1);
        }
    
       ida_status= IDASolve(ida_mem, Time_Start, &Time_Global_Current, AlgebraicVariables, DifferentialVariables, IDA_ONE_STEP);

        TSM_rpar.Report_Requested_Amounts(Time_Global_Current);
        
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

    /* Free AlgebraicVariables and SetOfAbsoluteTolerances vectors */    
    N_VDestroy_Serial(AlgebraicVariables);
    N_VDestroy_Serial(DifferentialVariables);
    N_VDestroy_Serial(AlgebraicVariables_PreviousTimeStep);

    /* Free integrator memory */
    IDAFree(&ida_mem);
    
}

void EMA::DAE_IDAS_Dense::PrepareForPause(){
    
}
void EMA::DAE_IDAS_Dense::Finalize(){
    
}
void EMA::DAE_IDAS_Dense::Set_Time_Stop(double){
    
}

double EMA::DAE_IDAS_Dense::Get_Interpolated_Time(const Part_ID Part_ID_vpar, const double Amount_Input_vpar) const {
    return Interpolate(Amount_Input_vpar, Get_Part_Amount_PreviousTimeStep(Part_ID_vpar), Get_Part_Amount(Part_ID_vpar), 
            Time_Global_LastTimeStep, Time_Global_Current);
}
 
double EMA::DAE_IDAS_Dense::Get_Interpolated_Amount(const Part_ID Part_ID_vpar, const double Time_Input_vpar) const {
    return Interpolate(Time_Input_vpar, Time_Global_Current, Time_Global_LastTimeStep,
            Get_Part_Amount(Part_ID_vpar), Get_Part_Amount_PreviousTimeStep(Part_ID_vpar));
}

double EMA::DAE_IDAS_Dense::Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a, double NextPoint_b, double LastPoint_b) const { // spliting interpolation.
    double PointInLimit_b;
    PointInLimit_b = (((KnownLimit_a - LastPoint_a)*(NextPoint_b - LastPoint_b)) / (NextPoint_a - LastPoint_a)) + LastPoint_b;
    return PointInLimit_b;
}

void EMA::DAE_IDAS_Dense::Function_Initialization()
{

    try {
    
        for (size_t i = 0; i < muExpression.size(); i++){
            for (size_t j = 0; j < muValues.size(); j++){
                muExpression[i].DefineVar(muVariables[j], &muValues[j]);
            }
            muExpression[i].DefineFun("nCr", nCr);
            muExpression[i].SetExpr(muEquations[i]);
        }
    
    } catch (mu::Parser::exception_type &e)
    
    {
        std::cout << e.GetMsg() << std::endl;
    }
}

int EMA::DAE_IDAS_Dense::Function_Converted(realtype t, N_Vector Algebraic, N_Vector Differential, N_Vector Residual, void *user_data)
{
    DAE_IDAS_Dense* Solver_ref = reinterpret_cast<DAE_IDAS_Dense*>(user_data);
    for (size_t i = 0; i < Solver_ref->NumberOfParts; i++){
        Solver_ref->muValues[i] = Data_container(Algebraic,i+1);
    }
    for (size_t i = Solver_ref->NumberOfParts; i < Solver_ref->muValues.size(); i++){
        Solver_ref->muValues[i] = Data_container(Differential,i-Solver_ref->NumberOfParts+1);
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
