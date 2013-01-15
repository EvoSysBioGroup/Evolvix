/* 
 * File:   Cvodex.h
 * Author: Owner
 *
 * Created on July 18, 2012, 4:12 PM
 */

#ifndef ODECVODE_H
#define	ODECVODE_H

#include <vector>
#include <fstream>


#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
//#include "Dependencies/Free/cvode/cvode-2.7.0/install/include/cvode/cvode_band.h"
#include "cvode/cvode_dense.h"
#include "sundials/sundials_types.h"

class ModelAnalyzer_abstract;

class ODE_CVode: public ModelAnalyzer_abstract {
public:
    ODE_CVode();
    virtual ~ODE_CVode();
    
    void Initiate_CVODE(const char * input);
    void Initialize();
    virtual void Initialize(const Evolvix_Internal_Representation&);
    virtual void Start(TimeSeries_Counts_Manager& TSM_rpar);
    virtual void PrepareForPause();
    virtual void Finalize();
    virtual double Get_Progress() const {return 0;}
    
    virtual void Set_Time_Current(const double value) {Time_Global_Current = value;}
    virtual double Get_Time_Current() const {return Time_Global_Current;}
    
    virtual void Set_Time_Stop(const double);
    virtual double Get_Time_Stop()const {return 0;}
    
    double Get_Time_PreviousTimeStep() const {return Time_Global_LastTimeStep;}
    
    virtual double Get_Part_Count(const size_t Part_ID_vpar) const ;
    virtual double Get_Part_Count_PreviousTimeStep(const size_t Part_ID_vpar) const;

    virtual double Get_Interpolated_Time( const size_t Part_ID_vpar, const double Count_Input_vpar);
    virtual double Get_Interpolated_Count( const size_t Part_ID_vpar, const double Time_Input_vpar);

private:
    int Time_Step;
    double Time_Global_Current;
    double Time_Global_LastTimeStep;
    std::vector<std::vector<double> > Data_container;
    
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
            double NextPoint_b, double LastPoint_b);
};

#endif	/* ODECVODE_H */

