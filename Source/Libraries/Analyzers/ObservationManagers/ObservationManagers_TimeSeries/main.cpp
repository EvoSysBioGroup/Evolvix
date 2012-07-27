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

    Cvodex mem;
    TimeSeriesReporter TSR(0);
    mem.read_csv(argv[1], atoi(argv[2]));
    
    
    mem.send_data();

    
    return 0;
}

