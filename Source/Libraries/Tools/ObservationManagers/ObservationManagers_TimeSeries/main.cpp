/* 
 * File:   main.cpp
 * Author: Owner
 *
 * Created on July 10, 2012, 9:29 PM
 */



#include "Cvodex.h"
#include "TimeSeries_Reporter.h"
#include "TimeSeries_Manager.h"
#include "cplusplus.h"

using namespace std;
using namespace boost;
/*
 * 
 */
int main(int argc, char* argv[]) {
//ObservationManager OBS(1,1,0,0,Part_ID_Container, 2);
    
    std::vector<int> Part_ID_Container;
    std::vector<int> Part_Type_Container;
    std::vector<double> Time_Max;
    std::vector<double> Time_Min;
    std::vector<double> Time_Container;
    
    int length = 15;    
    
    Part_ID_Container.resize(length);
    Part_Type_Container.resize(length);
    Time_Max.resize(length);
    Time_Min.resize(length);
    Time_Container.resize(2);
    

    for(int i = 0; i < length; i++){

        Part_ID_Container.at(i) = 1;
        Part_Type_Container.at(i) = 0;
        Time_Max.at(i) = 0;
        Time_Min.at(i) = 0;
    }
    
    Part_Type_Container.at(2) = 1;
    Time_Max.at(2) = 3;
    Time_Min.at(2) = 2;
    Part_Type_Container.at(3) = 1;
    Time_Max.at(3) = 10;
    Time_Min.at(3) = 8;
        Part_Type_Container.at(6) = 1;
    Time_Max.at(6) = 15;
    Time_Min.at(6) = 10;
    Part_Type_Container.at(7) = 1;
    Time_Max.at(7) = 20;
    Time_Min.at(7) = 10;
    Part_Type_Container.at(5) = 1;
    Time_Max.at(5) = 3;
    Time_Min.at(5) = 1;
    Part_Type_Container.at(8) = 1;
    Time_Max.at(8) = 7;
    Time_Min.at(8) = 2;

    
    Time_Container.at(0) = 4;    
    Time_Container.at(1) = 3;
         
    Cvodex CVODE;
   
    TimeSeries_Manager TSM(Time_Min, Time_Max, Part_ID_Container, Part_Type_Container);
    CVODE.Initiate_CVODE(argv[1], atoi(argv[2]));      
    CVODE.Iterate_CVODE(TSM);

    

    
    return 0;
}

