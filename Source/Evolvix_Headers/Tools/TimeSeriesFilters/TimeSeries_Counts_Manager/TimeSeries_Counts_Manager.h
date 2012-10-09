/* 
 * File:   TimeSeries_Manager.h
 * Author: Iratxo Flores Lorca
 *
 * Created on August 29, 2012, 4:24 PM
 */


#ifndef TIMESERIES_MANAGER_H
#define	TIMESERIES_MANAGER_H

#include <vector>
#include <list>
#include <sstream>
#include <boost/shared_ptr.hpp>
#include <boost/heap/fibonacci_heap.hpp>

#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Count_Reporter.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
#include "Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Source/MultiIndex.cpp"


class TS_NoLimits_Reporter;
class ModelAnalyzer_abstract;

template <class Arg1, class Arg2, class Result>
  struct binary_function {
    typedef Arg1 first_argument_type;
    typedef Arg2 second_argument_type;
    typedef Result result_type;
};
template <class T> struct TSR_Sorting_Inactive : binary_function <T,T,bool> {
    bool operator() (const T& x, const T& y) const
    { return (x->Get_TSReport_Limit_Min_Time() > y->Get_TSReport_Limit_Min_Time());}  
};
template <class T> struct TSR_Sorting_Active : binary_function <T,T,bool> {
    bool operator() (const T& x, const T& y) const
    { return (x->Get_TSReport_Limit_Max_Time() > y->Get_TSReport_Limit_Max_Time());}  
};

typedef boost::shared_ptr<TS_NoLimits_Reporter> TSR_ptr;
typedef boost::shared_ptr<std::ofstream> TS_container;
typedef boost::heap::fibonacci_heap< TSR_ptr,
boost::heap::compare<TSR_Sorting_Inactive<TSR_ptr> > > TSR_Inactive_heap;
typedef boost::heap::fibonacci_heap< TSR_ptr,
boost::heap::compare<TSR_Sorting_Active<TSR_ptr> > > TSR_Active_heap;
   
class TimeSeries_Counts_Manager {
public:
     TimeSeries_Counts_Manager(const ModelAnalyzer_abstract& Model_rpar, TS_set& TSR_rpar);
     TimeSeries_Counts_Manager(const ModelAnalyzer_abstract& Model_rpar);
    ~TimeSeries_Counts_Manager();
    void Report_Requested_Counts(const double& Time_Global_Current_rpar);
  //  double Get_Part_Count(const uint64_t Part_ID_vpar, int Data_Type);
    void Print_Result(uint64_t TS_ID_vpar, double& ReportTime_rpar, double& ReportCount_rpar);
private:
    const ModelAnalyzer_abstract* Model_ref;
    std::vector<TS_container> TS_Files;
    TSR_Inactive_heap TSR_Time_Inactive_heap;
    TSR_Active_heap TSR_Time_Active_heap;
    
    std::string Name_File(uint64_t TS_ID_vpar, uint64_t Part_ID_vpar);
};

#endif	/* TIMESERIES_MANAGER_H */

