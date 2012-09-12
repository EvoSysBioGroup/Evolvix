/* 
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

TimeSeries_Counts_Manager::TimeSeries_Counts_Manager(std::vector<double>Time_Min_vpar,
                                       std::vector<double>Time_Max_vpar,
                                       std::vector<int> Part_ID_Container_vpar,
                                       std::vector<int> Part_Type_Container_vpar) {

    Clean_Vectors(); //Clear Vectors;
    
    /* START TSR Initialization
     * Creates the TimeSeries_Reporter objects that are needed. Depending on the limits
     * set by the user, the TimeSeries_Reporter object can be initiated in 2 different ways
     * 
     * Case 0 : No Time Limits
     * Case 1 : Time Limits
     * 
     * A shared_ptr vector called TSR is created, this is the main vector of pointers. If needed,
     * other vectors will call TSR to copy its pointer. This is different depending on the case
    */ 
    
        
    int iterate = 0;
    for (std::vector<int>::iterator it = Part_ID_Container_vpar.begin();
            it != Part_ID_Container_vpar.end(); it++) {


        switch (Part_Type_Container_vpar.at(iterate)) {

            case 0:
                TSR.push_back(TSR_ptr(new TimeSeries_Count_Reporter(Part_ID_Container_vpar.at(iterate),
                        Part_Type_Container_vpar.at(iterate))));

                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;

            case 1:
                TSR.push_back(TSR_ptr(new TimeSeries_Count_Reporter( Time_Min_vpar.at(iterate), 
                        Time_Max_vpar.at(iterate),
                        Part_ID_Container_vpar.at(iterate),
                        Part_Type_Container_vpar.at(iterate))));
                
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                            
                break;
        }
        iterate++;
    }
    

    TSR_test.push_back(TSR_Time_Inactive_heap.top());
    
    //Time Limit Vectors are sorted in ascending order depending their Min and Max Time Values

    
    //END TSR Initialization
/*
    while( !TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current >= TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()){
    
    std::cout << TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time() << " ";
    std::cout << TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Max_Time() << " ";
    std::cout << TSR_Time_Inactive_heap.top()->Get_Part_ID() << " ";    
    std::cout << std::endl;
    TSR_Time_Inactive_heap.pop();

        }
  */ 
}

TimeSeries_Counts_Manager::~TimeSeries_Counts_Manager() {
}


void TimeSeries_Counts_Manager::Report_All_Counts(double& Time_Global_Current_rpar, ModelAnalyzer_abstract& TSM_Model_rpar) {

    Time_Global_Current = Time_Global_Current_rpar; 
    
    Iterate_No_Time_Limit_Vector(TSM_Model_rpar);
    Check_Time_Limit();
    Iterate_Time_Active_Vector(TSM_Model_rpar);

}

void TimeSeries_Counts_Manager::Iterate_No_Time_Limit_Vector(ModelAnalyzer_abstract& Model_rpar) {
        
    TSR_No_Time_Limits_ptr.begin();
    
    for(int i = 0; i < TSR_No_Time_Limits_ptr.size(); i++ ) {
        
        TSR_No_Time_Limits_ptr.at(i)->Report_Count(Time_Global_Current, Model_rpar);

    }
}

void TimeSeries_Counts_Manager::Check_Time_Limit() {

    while (!TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current >= TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()) {

        TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top());
        TSR_Time_Inactive_heap.pop();

    }

    while (!TSR_Time_Active_heap.empty() &&
            Time_Global_Current >= TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time()) {

        TSR_Time_Active_heap.pop();
    }
}

void TimeSeries_Counts_Manager::Iterate_Time_Active_Vector(ModelAnalyzer_abstract& Model_rpar) {
    
    for( typename boost::heap::PriorityQueue::iterator it = begin; it != end; it++){
        it->Report_Count(Time_Global_Current, Model_rpar);
    }
}


bool TimeSeries_Counts_Manager::Sorting_Function_Min(TSR_ptr i_rpar,
        TSR_ptr j_rpar) {

    return (i_rpar->Get_TSReport_Limit_Min_Time() > j_rpar->Get_TSReport_Limit_Min_Time());

}

bool TimeSeries_Counts_Manager::Sorting_Function_Max(TSR_ptr i_rpar,
        TSR_ptr j_rpar) {

    return (i_rpar->Get_TSReport_Limit_Max_Time() > j_rpar->Get_TSReport_Limit_Max_Time());

}

void TimeSeries_Counts_Manager::Clean_Vectors() {

    typename boost::heap::PriorityQueue::iterator begin = TSR_Time_Active_heap.begin();
    typename boost::heap::PriorityQueue::iterator end = TSR_Time_Active_heap.end();

    TSR.clear();
    TSR_No_Time_Limits_ptr.clear();

}

void TimeSeries_Counts_Manager::Print_Results(){
      
    std::string TSR_Name = "_TimeSeries.txt";
    
    for(int i = 0; i < TSR_No_Time_Limits_ptr.size(); i++ ) {

        std::stringstream ss;
        ss << i;
        std::string mystr = ss.str();
      
        std::string TSR_Filename = mystr+TSR_Name;

       
    TSR_No_Time_Limits_ptr.at(i)->print_csv(TSR_Filename);
    }
}

