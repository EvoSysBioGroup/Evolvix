/* 
 * File:   TimeSeries_Manager.h
 * Author: Iratxo Flores Lorca
 *
 * Created on August 29, 2012, 4:24 PM
 */


#ifndef TIMESERIES_MANAGER_H
#define	TIMESERIES_MANAGER_H

#include <vector>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/heap/fibonacci_heap.hpp>

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Boost_Heap_Template.h"


class TimeSeries_Count_Reporter;
class Heap_Template;
typedef boost::shared_ptr<TimeSeries_Count_Reporter> TSR_ptr;

class ModelAnalyzer_abstract;

class TimeSeries_Counts_Manager {
public:
    
typedef boost::heap::fibonacci_heap< TSR_ptr, 
        boost::heap::compare<TSR_sorting<TSR_ptr> > > TSR_heap;

    
    TimeSeries_Counts_Manager(std::vector<double> Time_Min_vpar,
            std::vector<double> Time_Max_vpar,
            std::vector<int> Part_ID_Container_vpar,
            std::vector<int> Part_Mode_Container_vpar);

    ~TimeSeries_Counts_Manager();
    void Report_All_Counts(double& Time_Global_Current_rpar, ModelAnalyzer_abstract& TSM_Model_rpar);
    void Print_Results();
    double Time_Global_Current;

private:

    std::vector<TSR_ptr> TSR;  
    std::vector<TSR_ptr> TSR_No_Time_Limits_ptr;

    std::vector<TSR_ptr> TSR_Time_Inactive_ptr;
    std::vector<TSR_ptr> TSR_Time_Active_ptr;
    
    TSR_heap TSR_boost;
    
    
    void Iterate_No_Time_Limit_Vector(ModelAnalyzer_abstract& Model_rpar);
    void Check_Time_Limit();
    void Iterate_Time_Active_Vector();
    void Clean_Vectors();
    static bool Sorting_Function_Min(TSR_ptr i_rpar, TSR_ptr j_rpar);
    static bool Sorting_Function_Max(TSR_ptr i_rpar, TSR_ptr j_rpar);

};

#endif	/* TIMESERIES_MANAGER_H */

