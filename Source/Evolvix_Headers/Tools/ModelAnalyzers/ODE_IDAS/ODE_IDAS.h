/*
 * File:  ODE_IDAS.h
 * Author(s): Iratxo Flores-Lorca <floreslorca@wisc.edu>
 * Created on 01/08/2013
 *
 ************************
 *
 * Copyright (c) 2013, University of Wisconsin System Board of Regents
 * All rights reserved.
 *
 ************************
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:
 * Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
 * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
 * Neither the name of University of Wisconsin-Madison nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 ************************
 *
 * ToDo: Optimization of the muParser-related Objects
 *
 ************************
 *
 * Description: Use IDAS Sundials Solver to solve ODES
 *
 ************
 */


#ifndef ODEIDAS_H
#define	ODEIDAS_H

#include <vector>
#include <fstream>
#include <algorithm> 
#include <stdio.h>
#include "muParser.h"

#define Data_container(v,i)    NV_Ith_S(v,i-1)

#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_Input_Index.cpp"

#include <IDAS/IDAS.h>             /* prototypes for IDASfcts. and consts. */
#include <IDAS/IDAS_dense.h>       /* prototype for IDADense */

#include <nvector/nvector_serial.h>  /* serial N_Vector types, functions, and macros */
#include <sundials/sundials_dense.h> /* definitions DlsMat and DENSE_ELEM */
#include <sundials/sundials_types.h> /* definition of type realtype */
#include <sundials/sundials_math.h>  /* definition of ABS */


class ModelAnalyzer_abstract;

/** ODE_IDAS is a derived class of ModelAnalyzer_abstract and it implements the DENSE solver from the SUNDIALS package CVODE. This is a solver for Ordinary differential Equations (ODE).
 @sa ModelAnalyzer_abstract
 */
class ODE_IDAS: public ModelAnalyzer_abstract {
public:
    /** The constructor sets all of the data members to their default values.  The actual work of initializing all of the data members to their proper values is done by Initialize().
     @sa ODE_IDAS::Initialize()
     */
    ODE_IDAS();
    
    /** All of the dynamically allocated memory is handled by Boost shared pointers and STL objects, so the destructor does not have to do any work.  The other clean-up work (e.g. saving the last bit of data) is done by Finalize().
     @sa ODE_IDAS::Finalize()
     */
    virtual ~ODE_IDAS();
    
    /** Temporal Solution for Initializing the Solver */
    void Initialize(const ODE_Input_Index& Input_rpar);
    
    /** The purpose Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), Start() can be called.  Initialize() assumes that the Evolvix_Internal_Representation is error-free.
     @param Evolvix_Internal_Representation_rpar of type const Evolvix_Internal_Representation&
     @sa Evolvix_Internal_Representation
     */
    virtual void Initialize(const Evolvix_Internal_Representation&);
    
    /** Start() carries out the recursive steps to compute the counts for every part. The Time generated in each step is given to TimeSeries_Counts_Manager so further operations can be taken. Such operations vary from acquaring Counts of particular parts to Interpolating Counts or Time. This function stops when the solver reaches the Time_Stop specified by the user
    * @param TSM_rpar of type TimeSeries_Counts_Manager&
    */
    virtual void Start(TimeSeries_Counts_Manager& TSM_rpar);
    
    /** PrepareForPause() is called when Start() sees that PauseFlag has been set.  The job of PrepareForPause() is to clean up and save and necessary states in order to allow a
     smooth transfer of control back to the function that called Start().  PrepareForPause() must make sure that calling Starte() again results in resuming from where Start()
     last left off.
     @sa ODE_IDAS::Analyze()
     @sa ODE_IDAS::::PauseFlag
     */
    virtual void PrepareForPause();
    
    /** Finalize() cleans up and takes care of any loose ends after Start() completes or is interrupted.  If Start() completes normally, the caller of Start() should then call
     Finalize().  If the caller of Start() wishes to interrupt and stop the simulation, it should set PauseFlag and then call Finalize().
     @sa ODE_IDAS::Start()
     */
    virtual void Finalize();
    
    /** Get_Progress() should report a percent progress in the form of ##.####...  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  This specific analyzer returns Time_Global_Current / Time_Stop.
     @return A double given by Time_Global_Current / Time_Stop
     @sa ODE_IDAS::Time_Global_Current
     @sa ODE_IDAS::Time_Stop
     */
    virtual double Get_Progress() const {return 0;}
    
    /** Sets Time_Global_Current.
     @param Time_Global_Current of type const double
     @sa ODE_IDAS::Time_Global_Current
     */
    virtual void Set_Time_Current(const double value) {Time_Global_Current = value;}
    
    /** Returns Time_Global_Current.
     @return Time_Global_Current of type double
     @sa ODE_IDAS::Time_Global_Current
     */
    virtual double Get_Time_Current() const {return Time_Global_Current;}
    
    /** Sets Time_Stop.
     @param Time_Stop_vpar of type const double
     @sa ODE_IDAS::Time_Stop
     */
    virtual void Set_Time_Stop(const double);
    
    /** Returns Time_Stop.
     @return Time_Stop of type double
     @sa ODE_IDAS::Time_Stop
     */
    virtual double Get_Time_Stop()const {return 0;}
    
    /** Returns the Count of the Part that cooresponds to the Part_ID parameter.
     @param PartID_vpar of type size_t
     @return Part Count of type double
     @sa Part::PartID
     */
    virtual double Get_Part_Count(const size_t Part_ID_vpar) const ;
    
    /** The parameter tells the function which part we would like the prevous count of.
     @param PartID_vpar of type size_t
     @return Part_Count_PreviousTimeStep of type double
     */
    virtual double Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const;

    /**
     * The Analyzer computes the Time for a respective Count
     * @param PartID_vpar of type size_t
     * @param Count_Input_vpar of type double
     * @return Interpolated Time of type double
     */
    virtual double Get_Interpolated_Time( const size_t Part_ID_vpar, const double Count_Input_vpar);
    
    /**
     * The Analyzer computes the Count for a respective Time
     * @param PartID_vpar of type size_t
     * @param Time_Input_vpar of type double
     * @return Interpolated Count of type double
     */
    virtual double Get_Interpolated_Count( const size_t Part_ID_vpar, const double Time_Input_vpar);

private:
    /**
     * Performs a linear interpolation depending on the inputs.
     * @param KnownLimit_a
     * @param NextPoint_a
     * @param LastPoint_a
     * @param NextPoint_b
     * @param LastPoint_b
     * @return Linear Interpolated value of type double
     */
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
            double NextPoint_b, double LastPoint_b);

    /** Contains pointers to all of the current counts of the differential values. N_Vector is a container designed by Sundials and its used by the package to store data
     */
    N_Vector DifferentialVariables;
    
    /** Contains pointers to all of the current counts of the Parts. N_Vector is a container designed by Sundials and its used by the package to store data
        @sa ODE_IDAS::AlgebraicVariables_PreviousTimeStep
     */
    N_Vector AlgebraicVariables;
    
    /** Contains pointers to all of the counts of the previous step of the Parts. N_Vector is a container designed by Sundials and its used by the package to store data
        @sa ODE_IDAS::AlgebraicVariables
     */
    N_Vector AlgebraicVariables_PreviousTimeStep;
    
    /** Stores the user-specified Absolute tolerances for the analysis. This is an input required by the solver to generate data that affects a specific part. There is a value for each part in the system. N_Vector is a container designed by Sundials and its used by the package to store data

     @sa ODE_IDAS::RelativeTolerance
     */
    N_Vector SetOfAbsoluteTolerances;
    
    /** Stores the user-specified Relative tolerance for the analysis. This is an input required by the solver to generate data that affects all parts.        
     @sa ODE_IDAS::SetOfAbsoluteTolerances
     */
    realtype RelativeTolerance;
    
    /** Stores the user-specified time to start the analysis.  It is not related to wall-clock time.  Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_IDAS::Start()
     @sa ODE_IDAS::Time_Global_Current
     @sa ODE_IDAS::Time_Stop
     */
    realtype Initial_Time;
    
    /** Stores the user-specified time to stop the analysis.  It is not related to wall-clock time.  Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_IDAS::Start()
     @sa ODE_IDAS::Time_Global_Current
     @sa ODE_IDAS::Initial_Time
     */
    realtype Time_Stop;
    
    /** Stores the current simulation time.  It is not related to wall-clock time. Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_IDAS::Start()
     @sa ODE_IDAS::Time_Stop
     @sa ODE_IDAS::Initial_Time
     */
    realtype Time_Global_Current;
    
    /** Stores the last time step.  Time_Global_LastTimeStep is assigned the value of Time_Global_Current just before Time_Current is updated.
     @sa ODE_IDAS::Time_Global_Current
     */
    realtype Time_Global_LastTimeStep;
    
    /** This is a pointer to a memory block where the IDAS operations are done and the data is stored
     */
    void *ida_mem;
    
    /** This integer is used to return a value that gives information about a IDAS function. Its used to determine if the IDAS method did what is supposed to and if not it gives information of what went wrong according to the value it returns.
     */
    int ida_status;
    
    /** Stores the number of equations of the system.
     */
    int NumberOfEquations;
    
    
    /** Contains all the equations of the system. Its used as an input to initiate IDAS (IDAInit). It returns an integer with value 0.
     */
    static int Function_Converted(realtype t, N_Vector Algebraic, N_Vector Differential, N_Vector Residual, void *user_data);

    /** The variables and Equations stored in the IDAS data structures are linked with muParser
     */
    void Function_Initialization();
    
    /** A muParser object that contains the mapping between equations and variables in the system, this are evaluated and return a double by doing the calcuation from the equation and its current values
     */
    std::vector<mu::Parser> muExpression;
    
    /** Set of values that muparser assigns to the variables in the muExpressions
     */
    std::vector<double> muValues;
    
    /** Strings of the identifiers of the Variables in the Equations
     */
    std::vector<std::string> muVariables;
    
    /** Strings of the System of Equations
     */
    std::vector<std::string> muEquations;
};

#endif	/* ODECVODEDENSE_H */

