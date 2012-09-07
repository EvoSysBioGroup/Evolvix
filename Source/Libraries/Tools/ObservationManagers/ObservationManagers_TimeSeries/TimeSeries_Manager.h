/* 
 * File:   TimeSeries_Manager.h
 * Author: Owner
 *
 * Created on August 29, 2012, 4:24 PM
 */


#ifndef TIMESERIES_MANAGER_H
#define	TIMESERIES_MANAGER_H
#include "TimeSeries_Reporter.h"
#include "Cvodex.h"


class TimeSeries_Reporter;
typedef boost::shared_ptr<TimeSeries_Reporter> TSR_ptr;

class Cvodex;

class TimeSeries_Manager {
public:

    TimeSeries_Manager(std::vector<double> Time_Min_vpar,
            std::vector<double> Time_Max_vpar,
            std::vector<int> Part_ID_Container_vpar,
            std::vector<int> Part_Mode_Container_vpar);

    ~TimeSeries_Manager();
    void Report_All_Counts(double& Time_Global_Current_rpar, Cvodex& TSM_Model_rpar);
    void Print_Results();
    double Time_Global_Current;
    

private:

    std::vector<TSR_ptr> TSR;  
    std::vector<TSR_ptr> TSR_No_Time_Limits_ptr;
    std::list<TSR_ptr> TSR_Time_Min_Stack_ptr;
    std::list<TSR_ptr> TSR_Time_Max_Stack_ptr;

    
    std::vector<TimeSeries_Reporter*> TSR_Time_Limits_ptr;
    std::vector<TimeSeries_Reporter*> TSR_Container_ptr;


    void Iterate_No_Time_Limit_Vector(Cvodex& Model_rpar);
    void Check_Time_Limit();
    void Iterate_Time_Limit_Vector();
    void Clean_Vectors();
    static bool Sorting_Function_Min(TSR_ptr i_rpar, TSR_ptr j_rpar);
    static bool Sorting_Function_Max(TSR_ptr i_rpar, TSR_ptr j_rpar);
};

#endif	/* TIMESERIES_MANAGER_H */

