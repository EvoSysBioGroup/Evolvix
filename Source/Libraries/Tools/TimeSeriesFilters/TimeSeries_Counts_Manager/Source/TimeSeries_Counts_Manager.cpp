/* 
 * File:   TimeSeries_Manager.cpp
 * Author: Iratxo Flores Lorca
 * 
 * Created on August 29, 2012, 4:24 PM
 */



#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

TimeSeries_Counts_Manager::TimeSeries_Counts_Manager(const ModelAnalyzer_abstract& Model_rpar,
        std::vector<double>Time_Min_vpar,
        std::vector<double>Time_Max_vpar,
        std::vector<double> PartCount_Min_vpar,
        std::vector<double> PartCount_Max_vpar,
        std::vector<uint64_t> Part_ID_Container_vpar,
        std::vector<int> Part_Type_Container_vpar) {

    /* START TSR Initialization
     * Creates the TimeSeries_Reporter objects that are needed. Depending on the limits
     * set by the user, the TimeSeries_Reporter object can be initiated in 4 different ways
     * 
     * Case 0 : No Time Limits
     * Case 1 : Time Limits
     * Case 2 : Part Limits
     * Case 3 : Time & Part Limits
     * 
     * A shared_ptr vector called TSR is created, this is the main vector of pointers. If needed,
     * other vectors will call TSR to copy its pointer. This is different depending on the case    
     */ 
/*             
    uint64_t iterate = 0;
    for (std::vector<int>::iterator it = Part_Type_Container_vpar.begin();
            it != Part_Type_Container_vpar.end(); it++) {
     
        switch (Part_Type_Container_vpar.at(iterate)) {

            case 0:
                TSR.push_back(TSR_ptr(new TS_NoLimits_Reporter(Part_ID_Container_vpar.at(iterate),
                        Model_rpar)));

                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;

            case 1:
                TSR.push_back(TSR_ptr(new TS_NoLimits_Reporter(Part_ID_Container_vpar.at(iterate),
                        Time_Min_vpar.at(iterate), 
                        Time_Max_vpar.at(iterate),
                        Model_rpar)));
                
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                TSR_Time_print_ptr.push_back(TSR_ptr(TSR.back()));
                break;
                
            case 2:
                TSR.push_back(TSR_ptr(new TS_PartLimits_Reporter(Part_ID_Container_vpar.at(iterate),
                        PartCount_Min_vpar.at(iterate), 
                        PartCount_Max_vpar.at(iterate),
                        Model_rpar)));
                
                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;
            case 3:
                TSR.push_back(TSR_ptr(new TS_PartLimits_Reporter(Part_ID_Container_vpar.at(iterate),
                        Time_Min_vpar.at(iterate), 
                        Time_Max_vpar.at(iterate),
                        PartCount_Min_vpar.at(iterate), 
                        PartCount_Max_vpar.at(iterate),
                        Model_rpar)));
                
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                TSR_Time_print_ptr.push_back(TSR_ptr(TSR.back()));
                break;
        }
        iterate++;
    }
  */  
}

TimeSeries_Counts_Manager::TimeSeries_Counts_Manager(const ModelAnalyzer_abstract& Model_rpar, TSR_set& TSR_rpar) {

    const Multi_Parts_ByPartID_type& Parts_ByPartID_ref = TSR_rpar.get < 0 > ();

    for (TSR_set::iterator it = Parts_ByPartID_ref.begin();
            it != Parts_ByPartID_ref.end();
            it++) {
        switch (it->TSR_type) {
            case 0:
                TSR.push_back(TSR_ptr(new TS_NoLimits_Reporter(it->PartID, it->TSRID,
                        Model_rpar)));
                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;
            case 1:
                TSR.push_back(TSR_ptr(new TS_NoLimits_Reporter(it->PartID, it->TSRID,
                        it->Limit_Min, it->Limit_Max, Model_rpar)));
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                TSR_Time_print_ptr.push_back(TSR_ptr(TSR.back()));
                break;
            case 2:
                TSR.push_back(TSR_ptr(new TS_PartLimits_Reporter(it->PartID, it->TSRID,
                        it->Limit_Min, it->Limit_Max, Model_rpar)));
                TSR_No_Time_Limits_ptr.push_back(TSR_ptr(TSR.back()));
                break;
            case 3:
                TSR.push_back(TSR_ptr(new TS_PartLimits_Reporter(it->PartID, it->TSRID,
                        it->Time_Min, it->Time_Max, 
                        it->Count_Min, it->Count_Max,
                        Model_rpar)));
                
                TSR_Time_Inactive_heap.push(TSR_ptr(TSR.back()));
                TSR_Time_print_ptr.push_back(TSR_ptr(TSR.back()));                
                break;
        }
    }
}
    

TimeSeries_Counts_Manager::~TimeSeries_Counts_Manager() {
}

void TimeSeries_Counts_Manager::Report_All_Counts(const double& Time_Global_Current_rpar) {

    Check_Active_TimeSeries(Time_Global_Current_rpar);
    Report_Active_TimeSeries(Time_Global_Current_rpar);
}

void TimeSeries_Counts_Manager::Check_Active_TimeSeries(const double& Time_Global_Current_rpar) {

    while (!TSR_Time_Inactive_heap.empty() &&
            Time_Global_Current_rpar > TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time()) {
        TSR_Time_Active_heap.push(TSR_Time_Inactive_heap.top());
        TSR_Time_Inactive_heap.top()->ReportRegion_Time(Time_Global_Current_rpar,
                TSR_Time_Inactive_heap.top()->Get_TSReport_Limit_Min_Time());
        TSR_Time_Inactive_heap.pop();
    }

    while (!TSR_Time_Active_heap.empty() &&
            Time_Global_Current_rpar >= TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time()) {
        TSR_Time_Active_heap.top()->ReportRegion_Time(Time_Global_Current_rpar,
                TSR_Time_Active_heap.top()->Get_TSReport_Limit_Max_Time());
        TSR_Time_Active_heap.pop();
    }
}

void TimeSeries_Counts_Manager::Report_Active_TimeSeries(const double& Time_Global_Current_rpar) {
    for (std::list<TSR_ptr>::iterator it = TSR_No_Time_Limits_ptr.begin();
            it != TSR_No_Time_Limits_ptr.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar);
    }
    for (TSR_Active_heap::iterator it = TSR_Time_Active_heap.begin(); it != TSR_Time_Active_heap.end(); it++) {
        TSR_ptr(*it)->Report_Count(Time_Global_Current_rpar);
    }
}

void TimeSeries_Counts_Manager::Print_Results(){
    int i = 0;
    std::string TSR_Name = "TimeSeries";
    for (std::list<TSR_ptr>::iterator it = TSR_No_Time_Limits_ptr.begin();
            it != TSR_No_Time_Limits_ptr.end(); it++) {
        std::stringstream string_TSR_ID;
        std::stringstream string_Part_ID;
        std::string string_type = "_No_Limits_";
        string_TSR_ID << TSR_ptr(*it)->Get_TSR_ID();
        string_Part_ID << TSR_ptr(*it)->Get_Part_ID();
        std::string mystr = string_type + string_TSR_ID.str() + "_" + string_Part_ID.str() + ".txt";
        std::string TSR_Filename = TSR_Name+mystr;
        i++;
    TSR_ptr(*it)->print_csv(TSR_Filename);
    }
    i = 0;
    for (std::list<TSR_ptr>::iterator it = TSR_Time_print_ptr.begin();
            it != TSR_Time_print_ptr.end(); it++) {
        std::stringstream string_TSR_ID;
        std::stringstream string_Part_ID;
        std::string string_type = "_Time_Limits_";
        string_TSR_ID << TSR_ptr(*it)->Get_TSR_ID();
        string_Part_ID << TSR_ptr(*it)->Get_Part_ID();
        std::string mystr = string_type + string_TSR_ID.str() + "_" + string_Part_ID.str() + ".txt";
        std::string TSR_Filename = TSR_Name+mystr;
        i++;
    TSR_ptr(*it)->print_csv(TSR_Filename);
    }
}

