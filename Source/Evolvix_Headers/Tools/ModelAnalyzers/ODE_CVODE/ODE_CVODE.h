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

class ODE_CVODE: public ModelAnalyzer_abstract {
public:
    ODE_CVODE();
    virtual ~ODE_CVODE();
    
    void Initiate_CVODE(const char * input);
    void Iterate_CVODE(TimeSeries_Counts_Manager& TSM_rpar);
    
    void Initialize(const Evolvix_Parsed_Model&);
    void Start(TimeSeries_Counts_Manager& TSM_rpar);
    void PrepareForPause();
    void Finalize();
    void Set_Time_Stop(const double);
    void Set_Time_Current(const double value) {Time_Global_Current = value;}    
    double Get_Progress() const {return 0;}
    double Get_Time_Current() const {return Time_Global_Current;}
    double Get_Time_LastTimeStep() const {return Time_Global_LastTimeStep;}
    double Get_Time_Stop()const {return 0;}   
    double Get_Part_Counter(const uint64_t Part_ID) const ;
    double Get_Part_Counter_LastTimeStep(const uint64_t Part_ID) const;
    
 
    std::vector<double>timesv;
    std::vector<double>partsv;
    
private:
    
    double Time_Global_Current;
    double PartCounter_Current;
    double PartCounter_LastTimeStep;
    double Time_Global_LastTimeStep;


    

};

#endif	/* ODECVODE_H */

