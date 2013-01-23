/* 
 * File:   ODE_CVODES.h
 * Author: Iratxo Flores-Lorca
 *
 * Created on Jan 8, 2013, 12:22 PM
 */

/** ODE_CVODES is a derived class of ModelAnalyzer_abstract and it implements the DENSE solver from the SUNDIALS package CVODE. This is a solver for Ordinary differential Equations (ODE).
 @sa ModelAnalyzer_abstract
 */

#ifndef ODECVODES_H
#define	ODECVODES_H

#include <vector>
#include <fstream>
#include <stdio.h>
#define Data_container(v,i)    NV_Ith_S(v,i-1)

#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ODE_Input_Index.cpp"

#include <cvodes/cvodes.h>             /* prototypes for CVODESfcts. and consts. */
#include <cvodes/cvodes_dense.h>       /* prototype for CVDense */
#include <cvodes/cvodes_band.h>       /* prototype for CVBand */
#include <cvodes/cvodes_spbcgs.h>       /* prototype for CV */
#include <cvodes/cvodes_spgmr.h>       /* prototype for CVDense */
#include <cvodes/cvodes_sptfqmr.h>       /* prototype for CVDense */

#include <nvector/nvector_serial.h>  /* serial N_Vector types, functions, and macros */
#include <sundials/sundials_dense.h> /* definitions DlsMat and DENSE_ELEM */
#include <sundials/sundials_types.h> /* definition of type realtype */
#include <sundials/sundials_math.h>  /* definition of ABS */

class ModelAnalyzer_abstract;

class ODE_CVODES: public ModelAnalyzer_abstract {
public:
    /** The constructor sets all of the data members to their default values.  The actual work of initializing all of the data members to their proper values is done by Initialize().
     @sa ODE_CVODES::Initialize()
     */
    ODE_CVODES();
    
    /** All of the dynamically allocated memory is handled by Boost shared pointers and STL objects, so the destructor does not have to do any work.  The other clean-up work (e.g. saving the last bit of data) is done by Finalize().
     @sa ODE_CVODES::Finalize()
     */
    virtual ~ODE_CVODES();
    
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
     @sa ODE_CVODES::Analyze()
     @sa ODE_CVODES::::PauseFlag
     */
    virtual void PrepareForPause();
    
    /** Finalize() cleans up and takes care of any loose ends after Start() completes or is interrupted.  If Start() completes normally, the caller of Start() should then call
     Finalize().  If the caller of Start() wishes to interrupt and stop the simulation, it should set PauseFlag and then call Finalize().
     @sa ODE_CVODES::Start()
     */
    virtual void Finalize();
    
    /** Get_Progress() should report a percent progress in the form of ##.####...  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  This specific analyzer returns Time_Global_Current / Time_Stop.
     @return A double given by Time_Global_Current / Time_Stop
     @sa ODE_CVODES::Time_Global_Current
     @sa ODE_CVODES::Time_Stop
     */
    virtual double Get_Progress() const {return 0;}
    
    /** Sets Time_Global_Current.
     @param Time_Global_Current of type const double
     @sa ODE_CVODES::Time_Global_Current
     */
    virtual void Set_Time_Current(const double value) {Time_Global_Current = value;}
    
    /** Returns Time_Global_Current.
     @return Time_Global_Current of type double
     @sa ODE_CVODES::Time_Global_Current
     */
    virtual double Get_Time_Current() const {return Time_Global_Current;}
    
    /** Sets Time_Stop.
     @param Time_Stop_vpar of type const double
     @sa ODE_CVODES::Time_Stop
     */
    virtual void Set_Time_Stop(const double);
    
    /** Returns Time_Stop.
     @return Time_Stop of type double
     @sa ODE_CVODES::Time_Stop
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
    
    /** Contains pointers to all of the current counts of the Parts. N_Vector is a container designed by Sundials and its used by the package to store data
        @sa ODE_CVODES::SetOfCounts_PreviousTimeStep
     */
    N_Vector SetOfCounts;
    
    /** Contains pointers to all of the counts of the previous step of the Parts. N_Vector is a container designed by Sundials and its used by the package to store data
        @sa ODE_CVODES::SetOfCounts
     */
    N_Vector SetOfCounts_PreviousTimeStep;
    
    /** Stores the user-specified Absolute tolerances for the analysis. This is an input required by the solver to generate data that affects a specific part. There is a value for each part in the system. N_Vector is a container designed by Sundials and its used by the package to store data

     @sa ODE_CVODES::RelativeTolerance
     */
    N_Vector SetOfAbsoluteTolerances;
    
    /** Stores the user-specified Relative tolerance for the analysis. This is an input required by the solver to generate data that affects all parts.        
     @sa ODE_CVODES::SetOfAbsoluteTolerances
     */
    realtype RelativeTolerance;
    
    /** Stores the user-specified time to start the analysis.  It is not related to wall-clock time.  Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_CVODES::Start()
     @sa ODE_CVODES::Time_Global_Current
     @sa ODE_CVODES::Time_Stop
     */
    realtype Initial_Time;
    
    /** Stores the user-specified time to stop the analysis.  It is not related to wall-clock time.  Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_CVODES::Start()
     @sa ODE_CVODES::Time_Global_Current
     @sa ODE_CVODES::Initial_Time
     */
    realtype Time_Stop;
    
    /** Stores the current simulation time.  It is not related to wall-clock time. Start() runs until Time_Global_Current exceeds Time_Stop.
     @sa ODE_CVODES::Start()
     @sa ODE_CVODES::Time_Stop
     @sa ODE_CVODES::Initial_Time
     */
    realtype Time_Global_Current;
    
    /** Stores the last time step.  Time_Global_LastTimeStep is assigned the value of Time_Global_Current just before Time_Current is updated.
     @sa ODE_CVODES::Time_Global_Current
     */
    realtype Time_Global_LastTimeStep;
    
    /** This is a pointer to a memory block where the CVODES operations are done and the data is stored
     */
    void *cvode_mem;
    
    /** This integer is used to return a value that gives information about a CVODES function. Its used to determine if the CVODES method did what is supposed to and if not it gives information of what went wrong according to the value it returns.
     */
    int CVODE_status;
    
    /** Stores the number of equations of the system.
     */
    int NumberOfEquations;
    
    /** Stores the upper half-bandwidth of the problem Jacobian (or of the approximation of it).
     */
    int Upper_Band;
    
    /** Stores the lower half-bandwidth of the problem Jacobian (or of the approximation of it)..
     */
    int Lower_Band;
    
    /** Stores the type of CVODES solver that will be used.
     */
    int Solver_type;
    
    /** Contains all the equations of the system. Its used as an input to initiate CVODE (CVodeInit). It returns an integer with value 0.
     */
    static int Function_Converted(realtype t, N_Vector y, N_Vector ydot, void *user_data);

    /** Selects the Solver that will be used by CVODES. These are the options
     1 = CVDense
     2 = CVBand
     3 = CVSpbcg
     4 = CVSpgmr
     5 = CVSptfqmr
     
     @sa ODE_CVODES::Time_Global_Current
     */
    int CVodeSolver(int Solver_type_vpar);
};

#endif	/* ODECVODEDENSE_H */

