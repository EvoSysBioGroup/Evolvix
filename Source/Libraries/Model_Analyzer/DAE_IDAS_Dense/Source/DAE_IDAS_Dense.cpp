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

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"

namespace EA   = Evolvix::Analyzers;
namespace tool = Evolvix::Tool;

void EA::DAE_IDAS_Dense::initialize(Task_ptr task) {
    auto model      = task->model;
    auto simulator  = task->simulator;
    
    auto equations  = tool::getDifferentialEquations(model);

    time_start      = simulator->start_time;
    auto time_stop  = simulator->stop_time;
    auto tolerance  = tool::cast<double>(simulator->options[0]);
    auto step_size  = tool::cast<double>(simulator->options[1]);

    time_simulation = time_start;
    num_parts       = equations.size();
    
    algebraic_vars    = N_VNew_Serial(num_parts);
    differential_vars = N_VNew_Serial(num_parts);

    size_t index = 0;
    for(auto& equation : equations){
        auto part = equation.first;
        symbols.insert(part);
        Data_container(algebraic_vars, index) = part->value;
        index++;
    }

    index = 0;
    for(auto& equation : equations){
        auto differential_name = equation.first->name + "_der";
        Data_container(differential_vars, index) = getDerivativeInitialValue(symbols[differential_name], equation.second);
        index++;
    }
    
    formatEquations(equations);

    N_Vector constraints = N_VNew_Serial(num_parts);
    N_VConst(1.0,  constraints); //Constrained to the positive quadrant = 1.0
    
    ida_mem    = IDACreate();
    ida_status = IDASetUserData(ida_mem, this);
    ida_status = IDAInit(ida_mem, evaluateDAEs, time_start, algebraic_vars, differential_vars);
    ida_status = IDASetConstraints(ida_mem, constraints);
    ida_status = IDASStolerances(ida_mem, tolerance, tolerance);
    ida_status = IDADense(ida_mem, num_parts);
    ida_status = IDASetStopTime(ida_mem, time_stop);
    ida_status = IDA_SUCCESS;
    time_start += step_size;
}

void EA::DAE_IDAS_Dense::start(Evolvix::Query::EvolvixTSO &tso){
    tso.report(time_simulation); //REPORT INITIAL VALUES
    time_simulation = time_start;
    
    while(ida_status == IDA_SUCCESS) {
        ida_status= IDASolve(ida_mem, time_start, &time_simulation, algebraic_vars, differential_vars, IDA_ONE_STEP);
        if(ida_status < 0) reportFailure();
        tso.report(time_simulation);
    }
    
    /* Free memory */
    N_VDestroy_Serial(algebraic_vars);
    N_VDestroy_Serial(differential_vars);
    IDAFree(&ida_mem);
}

double EA::DAE_IDAS_Dense::getDerivativeInitialValue(Symbol_ptr symbol, DifferentialEquation equation){
    mu::Parser derive_expression;
    
    derive_expression.DefineFun("nCr", nCr);
    derive_expression.SetExpr(equation);
    linkVariablestoValues(derive_expression);
    
    symbol->value = evaluate(derive_expression);
    symbol->value = 0;
    return symbol->value;
}

void EA::DAE_IDAS_Dense::formatEquations(std::map<Symbol_ptr, DifferentialEquation>& equations_by_part){
    std::stringstream dae;
    try {
        for(auto& equation_data : equations_by_part){
            dae << equation_data.second << "-" << equation_data.first->name << "_der";
            expressions.emplace_back();
            expressions.back().DefineFun("nCr", nCr);
            expressions.back().SetExpr(dae.str());
            linkVariablestoValues(expressions.back());
            dae.str("");
        }
    } catch (mu::Parser::exception_type &e) {
        std::cout << e.GetMsg() << std::endl;
    }
}

void EA::DAE_IDAS_Dense::linkVariablestoValues(mu::Parser& expression) {
    try {
        auto used_variables = expression.GetUsedVar();
    
        for(auto& used_variable : used_variables) {
            auto name = used_variable.first;
            expression.DefineVar(name, &symbols[name]->value);
        }
                
    } catch (mu::Parser::exception_type &e) {
        std::cout << e.GetMsg() << std::endl;
    }
}

int EA::DAE_IDAS_Dense::evaluateDAEs(realtype t, N_Vector algebraic, N_Vector differential, N_Vector residual, void *analyzer_ptr) {
    auto analyzer = reinterpret_cast<DAE_IDAS_Dense*>(analyzer_ptr);
    
    size_t derivative_index = analyzer->num_parts;
    
    for(size_t index = 0; index < analyzer->num_parts; index++){
        analyzer->symbols[index]->value = Data_container(algebraic, index);
        analyzer->symbols[index + derivative_index]->value = Data_container(differential, index);
    }
    
    size_t index = 0;
    for (auto& expression : analyzer->expressions){
        Data_container(residual,index) = analyzer->evaluate(expression);
        index++;
    }
    return 0;
}

double EA::DAE_IDAS_Dense::evaluate(mu::Parser& expression){
    try {
        return expression.Eval();
    } catch (mu::Parser::exception_type &e) {
        std::cout << e.GetMsg() << std::endl;
        exit(EXIT_FAILURE);
    }
}

void EA::DAE_IDAS_Dense::reportFailure(){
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
