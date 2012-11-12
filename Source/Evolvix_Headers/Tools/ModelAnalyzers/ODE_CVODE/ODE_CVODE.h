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

class ModelAnalyzer_abstract;

class ODE_CVode: public ModelAnalyzer_abstract {
public:
    ODE_CVode();
    virtual ~ODE_CVode();
    
    void Initiate_CVODE(const char * input);
    void Initialize(const char * input);
    void Initialize(const Evolvix_Parsed_Model&);
    void Start(TimeSeries__Counts_Manager& TSM_rpar);
    void PrepareForPause();
    void Finalize();
    void Set_Time_Stop(const double);
    void Set_Time_Current(const double value) {Time_Global_Current = value;}    
    double Get_Progress() const {return 0;}
    double Get_Time_Current() const {return Time_Global_Current;}
    double Get_Time_PreviousTimeStep() const {return Time_Global_LastTimeStep;}
    double Get_Part_Count_PreviousTimeStep(const uint64_t Part_ID_vpar) const;
    double Get_Part_Count(const uint64_t Part_ID_vpar) const ;
    double Get_Time_Stop()const {return 0;}  
    double Get_Interpolated_Time( const uint64_t Part_ID_vpar, const double Count_Input_vpar);
    double Get_Interpolated_Count( const uint64_t Part_ID_vpar, const double Time_Input_vpar);



private:
    int Time_Step;
    double Time_Global_Current;
    double Time_Global_LastTimeStep;
    std::vector<std::vector<double> > Data_container;
    
    double Interpolate(double KnownLimit_a, double NextPoint_a, double LastPoint_a,
            double NextPoint_b, double LastPoint_b);
};

#endif	/* ODECVODE_H */

