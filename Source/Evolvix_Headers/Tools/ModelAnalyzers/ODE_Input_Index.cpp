/* 
 * File:   ODE_Input_Index.cpp
 * Author: Iratxo Flores-Lorca
 * 
 * Created on Jan 8, 2012, 3:05 PM
 */

#include <vector>
#if !defined(NDEBUG)
#define INDEX
#endif
        
struct ODE_Input_Index {
    
    size_t NumberOfEquations;                // number of equations
    std::vector<double> Initial_Counts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Initial_Time;                     // Initial Time
    double Time_Stop;                        // Stop Time
    int Solver;                              // CVODES Solver
    bool DAE;                                // IDAS = true or CVODES = false
    
    
    
    
    ODE_Input_Index(
                     size_t NumberOfEquations_vpar,
                     std::vector<double> Initial_Counts_vpar,      
                     std::vector<double> Absolute_Tolerance_vpar,  
                     double Relative_Tolerance_vpar,               
                     double Initial_Time_vpar,                     
                     double Time_Stop_vpar,
                     int Solver_vpar,
                     bool DAE_vpar
            ) 
    :
        NumberOfEquations (NumberOfEquations_vpar),
        Initial_Counts (Initial_Counts_vpar),
        Absolute_Tolerance (Absolute_Tolerance_vpar),
        Relative_Tolerance (Relative_Tolerance_vpar),
        Initial_Time (Initial_Time_vpar),
        Time_Stop (Time_Stop_vpar),
        Solver (Solver_vpar),
        DAE (DAE_vpar)
    {
    }
};