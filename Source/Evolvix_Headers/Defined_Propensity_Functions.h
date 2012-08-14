//
//  Defined_Propensity_Functions.h
//  SSA_SDM
//
//  Created by Kurt on 8/14/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef SSA_SDM_Defined_Propensity_Functions_h
#define SSA_SDM_Defined_Propensity_Functions_h


//does not work is r_vpar == 0
static double nCr(double n_vpar, double r_vpar) {
    double Answer = 1;
    
    if(n_vpar < r_vpar) {
        Answer = 0;
    } else {
        while(r_vpar != 1) {
            Answer *= n_vpar--/r_vpar--;
        }
    }
    Answer *= n_vpar;
    
    return Answer;
};


#endif
