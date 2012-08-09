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
    TimeSeriesReporter TSR[3];
    
    
    for( int i = 0; i<3; i++){
    TSR[i].Initialize(0,i);
    }
    
   
    CVODE.Initiate_CVODE(argv[1], atoi(argv[2])); 
    CVODE.Iterate_CVODE(TSR[0]);
    TSR[0].print_csv("timeseries1.txt", 0);

    
    return 0;
}

