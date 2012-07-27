/* 
 * File:   Analyzer_CVODE.h
 * Author: Owner
 *
 * Created on July 10, 2012, 10:03 PM
 */

#ifndef ANALYZER_CVODE_H
#define	ANALYZER_CVODE_H
#include "Package_CVODE.h"
#include "TimeSeriesObserver.h"
#include "cplusplus.h"


class Analyzer_CVODE {
public:
    Analyzer_CVODE(); //Default Constructor
    Analyzer_CVODE(const Analyzer_CVODE& orig);
    virtual ~Analyzer_CVODE(); //Destructor
    
    int Model_NumberOfParts;
    realtype Time_Global_Current;    
    realtype TimeInit;
    N_Vector Model_Counts;


       
private:
    int check_flag(void *flagvalue, char *funcname, int opt);
    void PrintFinalStats(void *cvode_mem);
    void PrintOutput(realtype Time_Global_Current, realtype y1, realtype y2, realtype y3);
    int f(realtype Time_Global_Current, N_Vector y, N_Vector ydot, void *user_data);
    
    void *cvode_mem;
    int flag;

    realtype TimeStop;
    realtype ToleranceRelative;
    N_Vector ToleranceVectorAbsolute;
    realtype TimeStep;

    #define Ith(v,i)    NV_Ith_S(v,i-1)       /* Ith numbers components 1..NEQ */
    
};

#endif	/* ANALYZER_CVODE_H */
