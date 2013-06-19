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

#ifndef ODEIDAS_H
#define	ODEIDAS_H

#include <vector>
#include <fstream>
#include <algorithm> 
#include <stdio.h>
#include "muParser.h"

#define Data_container(v,i)    NV_Ith_S(v,i-1)

#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer_Abstract.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"

#include <IDAS/IDAS.h>             /* prototypes for IDASfcts. and consts. */
#include <IDAS/IDAS_dense.h>       /* prototype for IDADense */

#include <nvector/nvector_serial.h>  /* serial N_Vector types, functions, and macros */
#include <sundials/sundials_dense.h> /* definitions DlsMat and DENSE_ELEM */
#include <sundials/sundials_types.h> /* definition of type realtype */
#include <sundials/sundials_math.h>  /* definition of ABS */

    class Model_Analyzer_Abstract;
    class Interface;
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   This is a solver for differential algebraic equations (DAE).
    ///  @details DAE_IDAS_Dense is a derived class of ModelAnalyzer_abstract and it implements the DENSE solver from the SUNDIALS package CVODE. This is a solver for Ordinary differential Equations (ODE)
    /// @sa ModelAnalyzer_abstract
    ////////////////////////////////////////////////////////////////////////////////
    class DAE_IDAS_Dense: public Model_Analyzer_Abstract {
    public:
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The constructor sets all of the data members to their default values
        ///  @details   The actual work of initializing all of the data members to their proper values is done by Initialize()
        DAE_IDAS_Dense();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     IDAS Destructor
        ///  @details   All of the dynamically allocated memory is handled by Boost shared pointers and STL objects, so the destructor does not have to do any work.  The other clean-up work (e.g. saving the last bit of data) is done by Finalize().
        ///  @sa DAE_IDAS_Dense::Finalize()
        virtual ~DAE_IDAS_Dense();
        
        /** Temporal Solution for Initializing the Solver */
        virtual void Initialize(Interface& Input_rpar);
            
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     arries out the recursive steps to compute the counts for every part
        ///  @details   The Time generated in each step is given to TimeSeries_Counts_Manager so further operations can be taken. Such operations vary from acquaring Counts of particular parts to Interpolating Counts or Time. This function stops when the solver reaches the Time_Stop specified by the user
        ///  @param TSM_rpar of type TimeSeries_Counts_Manager&
        virtual void Start(TimeSeries_Counts_Manager& TSM_rpar);
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     called when Start() sees that PauseFlag has been set.
        ///  @details   The job of PrepareForPause() is to clean up and save and necessary states in order to allow a smooth transfer of control back to the function that called Start().  PrepareForPause() must make sure that calling Start() again results in resuming from where Start() left
        ///  @sa DAE_IDAS_Dense::Analyze()
        ///  @sa DAE_IDAS_Dense::::PauseFlag
        virtual void PrepareForPause();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     cleans up and takes care of any loose ends after Start() completes or is interrupted
        ///  @details   f Start() completes normally, the caller of Start() should then call Finalize().  If the caller of Start() wishes to interrupt and stop the simulation, it should set PauseFlag and then call Finalize().
        ///  @sa DAE_IDAS_Dense::Start() 
        virtual void Finalize();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Reports a percent progress in the form of ##.####...
        ///  @details   f the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  This specific analyzer returns Time_Global_Current / Time_Stop.
        ///  @return A double given by Time_Global_Current / Time_Stop
        virtual double Get_Progress() const {return 0;}
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Time_Global_Current
        ///  @param Time_Global_Current
        ///  @sa DAE_IDAS_Dense::Time_Global_Current
        virtual void Set_Time_Current(const double value) {Time_Global_Current = value;}
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Time_Global_Current
        ///  @return Time_Global_Current
        virtual double Get_Time_Current() const {return Time_Global_Current;}
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief Sets Time_Stop
        ///  @param Time_Stop
        virtual void Set_Time_Stop(const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Returns Time_Stop.
        ///  @return Time_Stop
        virtual double Get_Time_Stop()const {return 0;}
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Returns the Count of the Part that cooresponds to the Part_ID parameter.
        ///  @param PartID
        ///  @return Part_Count
        virtual double Get_Part_Count(const size_t Part_ID_vpar) const ;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The parameter tells the function which part we would like the prevous count of
        ///  @param     PartID_vpar 
        ///  @return    Part_Count_PreviousTimeStep
        virtual double Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     The Analyzer computes the Time for a respective Count
        ///  @param PartID_vpar of type size_t
        ///  @param Count_Input_vpar
        ///  @return    Interpolated Time
        virtual double Get_Interpolated_Time( const size_t Part_ID_vpar, const double Count_Input_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief The Analyzer computes the Count for a respective Time
        ///  @param PartID_vpar
        ///  @param Time_Input_vpar
        ///  @return Interpolated Count
        virtual double Get_Interpolated_Count( const size_t Part_ID_vpar, const double Time_Input_vpar);

    private:    
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief Performs a linear interpolation depending on the inputs.
        ///  @param KnownLimit_a
        ///  @param NextPoint_a
        ///  @param LastPoint_a
        ///  @param NextPoint_b
        ///  @param LastPoint_b
        ///  @return Linear Interpolated value
        double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
                double NextPoint_b, double LastPoint_b);
        
        N_Vector DifferentialVariables; ///< Contains pointers to all of the current counts of the differential variables. N_Vector is a container designed by Sundials and its used by the package to store data
        
        N_Vector AlgebraicVariables; ///< Contains pointers to all of the current counts of the algebraic variables. N_Vector is a container designed by Sundials and its used by the package to store data

        N_Vector AlgebraicVariables_PreviousTimeStep; ///<Contains pointers to all of the algebraic counts of the previous step of the Parts. N_Vector is a container designed by Sundials and its used by the package to store data
        
        N_Vector SetOfAbsoluteTolerances; ///<Stores the user-specified Absolute tolerances for the analysis
        
        realtype RelativeTolerance; ///<Stores the user-specified Relative tolerance for the analysis.
        
        realtype Initial_Time; ///<Stores the user-specified time to start the analysis
        
        realtype Time_Stop; ///<Stores the user-specified time to stop the analysis

        realtype Time_Global_Current; ///<Stores the current simulation time.
        
        realtype Time_Global_LastTimeStep; ///<Stores the last time step
        
        void *ida_mem; ///<This is a pointer to a memory block where the IDAS operations are done and the data is stored

        int ida_status; ///<This integer is used to return a value that gives information about a IDAS function.
        
        int NumberOfParts; ///<Stores the number of equations of the system.
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief Contains all the equations of the system
        ///  @param t Time variable
        ///  @param Algebraic Set of Algebraic variables
        ///  @param Differential Set of Differential variables
        ///  @param Residual Set of Residual Equations
        ///  @param *user_data Pointer to memory block, in this case its pointing to itself
        ///  @details Its used as an input to initiate IDAS (IDAInit). It returns an integer with value 0.
        static int Function_Converted(realtype t, N_Vector Algebraic, N_Vector Differential, N_Vector Residual, void *user_data);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief The variables and Equations stored in the IDAS data structures are linked with muParser
        void Function_Initialization();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief Contains the muParser expressions
        ///  @details A muParser object that contains the mapping between equations and variables in the system, this are evaluated and return a double by doing the calcuation from the equation and its current values
        std::vector<mu::Parser> muExpression;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief contains the mu Values
        ///  @details Set of values that muparser assigns to the variables in the muExpressions
        std::vector<double> muValues;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief contains the mu Variables
        ///  @details Strings of the identifiers of the Variables in the Equations
        std::vector<std::string> muVariables;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief contains the mu Equations
        ///  @details Set of values that muparser assigns to the variables in the muEquations
        std::vector<std::string> muEquations;
    };

#endif	/* ODECVODEDENSE_H */

