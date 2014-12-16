///
///  @file  DAE_IDAS_Dense.h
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

#ifndef DAE_IDAS_DENSE_H
#define	DAE_IDAS_DENSE_H

#include <vector>
#include <fstream>
#include <string>
#include <algorithm> 
#include <stdio.h>
#include "muParser/muParser.h"

#define Data_container(v,i)    NV_Ith_S(v,i)

#include "Evolvix_Headers/Model_Analyzer/model_analyzer.hpp"

#include <idas/idas.h>             /* prototypes for IDASfcts. and consts. */
#include <idas/idas_dense.h>       /* prototype for IDADense */

#include <nvector/nvector_serial.h>  /* serial N_Vector types, functions, and macros */
#include <sundials/sundials_dense.h> /* definitions DlsMat and DENSE_ELEM */
#include <sundials/sundials_types.h> /* definition of type realtype */
#include <sundials/sundials_math.h>  /* definition of ABS */

    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   This is a solver for differential algebraic equations (DAE).
    ///  @details DAE_IDAS_Dense is a derived class of ModelAnalyzer_abstract and it implements the DENSE solver from the SUNDIALS package CVODE. This is a solver for Ordinary differential Equations (ODE)
    /// @sa ModelAnalyzer_abstract
    ////////////////////////////////////////////////////////////////////////////////

namespace Evolvix {
    namespace Analyzers {
        struct DAE_IDAS_Dense : public ModelAnalyzer {
            
            DAE_IDAS_Dense():
            algebraic_vars(NULL),
            differential_vars(NULL),
            ida_mem(NULL){}
            
            /** Temporal Solution for Initializing the Solver */
            void initialize(Task_ptr);
                
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     arries out the recursive steps to compute the Amounts for every part
            ///  @details   The Time generated in each step is given to TimeSeries_Amounts_Manager so further operations can be taken. Such operations vary from acquaring Amounts of particular Parts to Interpolating Amounts or Time. This function stops when the solver reaches the Time_Stop specified by the user
            ///  @param TSM_rpar of type TimeSeries_Amounts_Manager&
            void start(Evolvix::Query::EvolvixTSO&);

        private:
            N_Vector algebraic_vars; ///< Contains pointers to all of the current Amounts of the algebraic variables. N_Vector is a container designed by Sundials and its used by the package to store data
            N_Vector differential_vars; ///< Contains pointers to all of the current Amounts of the algebraic variables. N_Vector is a container designed by Sundials and its used by the package to store data
            
            realtype time_start; ///<Stores the user-specified time to start the analysis
            realtype time_simulation;
            
            void *ida_mem; ///<This is a pointer to a memory block where the IDAS operations are done and the data is stored

            int ida_status; ///<This integer is used to return a value that gives information about a IDAS function.
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief Contains all the equations of the system
            ///  @param t Time variable
            ///  @param Algebraic Set of Algebraic variables
            ///  @param Differential Set of Differential variables
            ///  @param Residual Set of Residual Equations
            ///  @param *user_data Pointer to memory block, in this case its pointing to itself
            ///  @details Its used as an input to initiate IDAS (IDAInit). It returns an integer with value 0.
            static int evaluateDAEs(realtype, N_Vector, N_Vector, N_Vector, void *);
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief The variables and Equations stored in the IDAS data structures are linked with muParser
            void formatEquations(std::map<Symbol_ptr, DifferentialEquation>&);
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief Contains the muParser expressions
            ///  @details A muParser object that contains the mapping between equations and variables in the system, this are evaluated and return a double by doing the calcuation from the equation and its current values
            std::vector<mu::Parser> expressions;
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief contains the mu Variables
            ///  @details Strings of the identifiers of the Variables in the Equations
            SymbolContainer symbols;
            
            size_t num_parts; //number of Algebraic variables in the model
            
            void   linkVariablestoValues(mu::Parser&);
            void   reportFailure();
            double getDerivativeInitialValue(Symbol_ptr, DifferentialEquation);
            double evaluate(mu::Parser&);
        };
    }
}

#endif	/* ODECVODEDENSE_H */

