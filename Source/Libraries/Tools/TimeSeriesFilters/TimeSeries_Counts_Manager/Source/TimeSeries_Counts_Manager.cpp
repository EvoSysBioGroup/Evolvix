/* 
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

TimeSeries_Counts_Manager::TimeSeries_Counts_Manager(std::vector<double>Time_Min_vpar,
                                       std::vector<double>Time_Max_vpar,
                                       std::vector<uint64_t> Part_ID_Container_vpar,
                                       std::vector<int> Part_Type_Container_vpar) {

    Clean_Vectors(); //Clear Vectors;
    
    /* START TSR Initialization
     * Creates the TimeSeries_Reporter objects that are needed. Depending on the limits
     * set by the user, the TimeSeries_Reporter object can be initiated in 2 different ways
     * 
     * Case 0 : No Time Limits
     * Case 1 : Time Limits
     * Case 2 : Part Limits
     * Case 3 : Time & Part Limits
     * 
     *  
     * A shared_ptr vector called TSR is created, this is the main vector of pointers. If needed,
     * other vectors will call TSR to copy its pointer. This is different depending on the case    
     */ 
    
        
    int iterate = 0;
    for (std::vector<int>::iterator it = Part_Type_Container_vpar.begin();
            it != Part_Type_Container_vpar.end(); it++) {


        switch (Part_Type_Container_vpar.at(iterate)) {

            case 0:
                TSR.push_back(TSR_ptr(new TimeSeries_Count_Reporter(Part_ID_Container_vpar.at(iterate),
                        Part_Type_Container_vpar.at(iterate))));

                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;

            case 1:
                TSR.push_back(TSR_ptr(new TimeLimits_Reporter(Part_ID_Container_vpar.at(iterate),
                        Part_Type_Container_vpar.at(iterate),
                        Time_Min_vpar.at(iterate), 
                        Time_Max_vpar.at(iterate))));
                
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                TSR_Time_print_ptr.push_back(TSR_ptr(TSR.back()));
                break;
                
            case 2:
                break;
        }
        iterate++;
    }           
}

TimeSeries_Counts_Manager::~TimeSeries_Counts_Manager() {
}

void TimeSeries_Counts_Manager::Report_All_Counts(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& Model_rpar) {

    Check_Active_TimeSeries(Time_Global_Current_rpar, Model_rpar);
    Report_Active_TimeSeries(Time_Global_Current_rpar, Model_rpar);
}

void TimeSeries_Counts_Manager::Report_Active_TimeSeries(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& Model_rpar) {

    for (std::vector<TSR_ptr>::iterator it = TSR_No_Time_Limits_ptr.begin();
            it != TSR_No_Time_Limits_ptr.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar, Model_rpar);
    }

    for (TSR_Active_heap::iterator it = TSR_Time_Active_heap.begin(); it != TSR_Time_Active_heap.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar, Model_rpar);
    }
}

void TimeSeries_Counts_Manager::Check_Active_TimeSeries(const double& Time_Global_Current_rpar, const ModelAnalyzer_abstract& Model_rpar) {

    while (!TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()) {

        TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top());
        TSR_Time_Inactive_heap.pop();
    }

    while (!TSR_Time_Active_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time()) {

        TSR_Time_Active_heap.top()->Reporting_Exit(Model_rpar);
        TSR_Time_Active_heap.pop();
    }
}

void TimeSeries_Counts_Manager::Clean_Vectors() {

    TSR.clear();
    TSR_No_Time_Limits_ptr.clear();
    TSR_Time_Active_heap.clear();
    TSR_Time_Inactive_heap.clear();
}

void TimeSeries_Counts_Manager::Print_Results(){

    std::string TSR_Name = "TimeSeries";
    
    for(int i = 0; i < TSR_No_Time_Limits_ptr.size(); i++ ) {
       
        std::stringstream string_ID;
        std::string string_type = "_No_Limits_";
        string_ID << 1;
        std::string mystr = string_type + string_ID.str() + ".txt";
      
        std::string TSR_Filename = TSR_Name+mystr;

       
    TSR_No_Time_Limits_ptr.at(i)->print_csv(TSR_Filename);
    }
    
     for(int i = 0; i < TSR_Time_print_ptr.size(); i++ ) {
       
        std::stringstream string_ID;
        std::string string_type = "_Time_Limits_";
        string_ID << i;
        std::string mystr = string_type + string_ID.str() + ".txt";
      
        std::string TSR_Filename = TSR_Name+mystr;

       
    TSR_Time_print_ptr.at(i)->print_csv(TSR_Filename);
    }
}

