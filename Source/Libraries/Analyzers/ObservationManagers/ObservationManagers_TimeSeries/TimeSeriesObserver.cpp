/* 
 * File:   TimeSeriesObserver.cpp
 * Author: Owner
 * 
 * Created on July 10, 2012, 10:03 PM
 */


//#include "Cvodex.h"
#include "TimeSeriesObserver.h"

TimeSeriesObserver::TimeSeriesObserver() {

    setTime_Global_Current(0);
    setPartCounter_Current(0);

}

TimeSeriesObserver::~TimeSeriesObserver() {
}

void TimeSeriesObserver::Record_Counts(const Cvodex* mem1) {
    setPartCounter_Current(mem1->Cvodex::getPartCounter_Current());
}

void TimeSeriesObserver::Record_Time(const Cvodex* mem1) {
    setTime_Global_Current(mem1->Cvodex::getTime_Global_Current());
}

void TimeSeriesObserver::Record_TimeSeries(const int ID) {

}