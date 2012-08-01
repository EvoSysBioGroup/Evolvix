/* 
 * File:   main.cpp
 * Author: Owner
 *
 * Created on July 10, 2012, 9:29 PM
 */



#include "Cvodex.h"
#include "TimeSeriesReporter.h"


using namespace std;

/*
 * 
 */
int main(int argc, char* argv[]) {

    Cvodex CVODE;
    TimeSeriesObserver TSO;
    TimeSeriesReporter TSR(0);
    
    TSO.InitializeTimeSeriesObserver();
    CVODE.Initiate_CVODE(argv[1], atoi(argv[2]));
    
    CVODE.Iterate_CVODE(&TSO);
    //CVODE.send_data();

    
    return 0;
}

