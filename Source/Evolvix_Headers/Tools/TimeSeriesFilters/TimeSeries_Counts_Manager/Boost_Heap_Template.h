/* 
 * File:   Heap_Template.h
 * Author: Owner
 *
 * Created on September 11, 2012, 8:38 PM
 */

#ifndef HEAP_TEMPLATE_H
#define	HEAP_TEMPLATE_H

#include "TimeSeries_Count_Reporter.h"
#include "TimeSeries_Counts_Manager.h"

class TimeSeries_Count_Reporter;
class TimeSeries_Counts_Manager;

template <class Arg1, class Arg2, class Result>
  struct binary_function {
    typedef Arg1 first_argument_type;
    typedef Arg2 second_argument_type;
    typedef Result result_type;
};


template <class T> struct TSR_sorting : binary_function <T,T,bool> {
    
    bool operator() (const T& x, const T& y) const
    { return (x->Get_TSReport_Limit_Max_Time() > y->Get_TSReport_Limit_Max_Time());}
    
};




#endif	/* HEAP_TEMPLATE_H */

