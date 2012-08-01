/* 
 * File:   TimeSeriesObserver.cpp
 * Author: Owner
 * 
 * Created on July 10, 2012, 10:03 PM
 */


#include "Cvodex.h"
#include "TimeSeriesObserver.h"

TimeSeriesObserver::TimeSeriesObserver() {

    setTime_Global_Current(0);
    setPartCounter_Current(0);

}

TimeSeriesObserver::~TimeSeriesObserver() {
}

void TimeSeriesObserver::InitializeTimeSeriesObserver() {

    TSReport_Limit_Min_Time_Container.push_back(5);
    TSReport_Limit_Max_Time_Container.push_back(10);

}

void TimeSeriesObserver::Get_Part_Counts(const Cvodex* mem1) {
    setPartCounter_Current(mem1->Cvodex::getPartCounter_Current());
}

void TimeSeriesObserver::Record_Counts(double time, const Cvodex* mem1) {
    
    if (time < TSReport_Limit_Min_Time_Container.at(0)){
    
    setTime_Global_Current(mem1->Cvodex::getTime_Global_Current());
    
    Get_Part_Counts(mem1);
    
    }
}
