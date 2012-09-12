/* 
 * File:   TimeSeries_Manager.h
 * Author: Iratxo Flores Lorca
 *
 * Created on August 29, 2012, 4:24 PM
 */


#ifndef TIMESERIES_MANAGER_H
#define	TIMESERIES_MANAGER_H

#include <vector>
#include <sstream>
#include <boost/shared_ptr.hpp>
#include <boost/heap/fibonacci_heap.hpp>

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"

class TimeSeries_Count_Reporter;
typedef boost::shared_ptr<TimeSeries_Count_Reporter> TSR_ptr;


class ModelAnalyzer_abstract;

template <class Arg1, class Arg2, class Result>
  struct binary_function {
    typedef Arg1 first_argument_type;
    typedef Arg2 second_argument_type;
    typedef Result result_type;
};

template <class T> struct TSR_Sorting_min : binary_function <T,T,bool> {
    bool operator() (const T& x, const T& y) const
    { return (x->Get_TSReport_Limit_Min_Time() > y->Get_TSReport_Limit_Min_Time());}  
};

template <class T> struct TSR_Sorting_max : binary_function <T,T,bool> {
    bool operator() (const T& x, const T& y) const
    { return (x->Get_TSReport_Limit_Max_Time() > y->Get_TSReport_Limit_Max_Time());}  
};

class TimeSeries_Counts_Manager {

public:
    
typedef boost::heap::fibonacci_heap< TSR_ptr, 
        boost::heap::compare<TSR_Sorting_min<TSR_ptr> > > TSR_Min_heap;
typedef boost::heap::fibonacci_heap< TSR_ptr, 
        boost::heap::compare<TSR_Sorting_max<TSR_ptr> > > TSR_Max_heap;

    
    TimeSeries_Counts_Manager(std::vector<double> Time_Min_vpar,
            std::vector<double> Time_Max_vpar,
            std::vector<int> Part_ID_Container_vpar,
            std::vector<int> Part_Mode_Container_vpar);

    ~TimeSeries_Counts_Manager();
    void Report_All_Counts(double& Time_Global_Current_rpar, ModelAnalyzer_abstract& TSM_Model_rpar);
    void Print_Results();
    double Time_Global_Current;

private:
    std::vector<TSR_ptr> TSR_test;
    std::vector<TSR_ptr> TSR;  
    std::vector<TSR_ptr> TSR_No_Time_Limits_ptr;
    
    TSR_Min_heap TSR_Time_Inactive_heap;
    TSR_Max_heap TSR_Time_Active_heap;    
    
    void Iterate_No_Time_Limit_Vector(ModelAnalyzer_abstract& Model_rpar);
    void Check_Time_Limit();
    void Iterate_Time_Active_Vector(ModelAnalyzer_abstract& Model_rpar);
    void Clean_Vectors();
    static bool Sorting_Function_Min(TSR_ptr i_rpar, TSR_ptr j_rpar);
    static bool Sorting_Function_Max(TSR_ptr i_rpar, TSR_ptr j_rpar);

};


#endif	/* TIMESERIES_MANAGER_H */

