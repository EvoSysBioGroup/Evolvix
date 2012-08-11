//
//  SDM_Exception_Initialize.cpp
//  SSA_SDM
//
//  Created by Kurt on 8/9/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "SDM_Exception_Initialize.h"

SDM_Exception_Initialize::SDM_Exception_Initialize() 
: std::runtime_error("Initialization of the sorting direct method (SDM) did not complete.  Unspecified Error."),
    ExceptionID(0){}

SDM_Exception_Initialize::SDM_Exception_Initialize(const std::string& Message_rpar, uint64_t ExceptionID_vpar)
: std::runtime_error("Initialization of the sorting direct method (SDM) did not complete." + Message_rpar), 
    ExceptionID(ExceptionID_vpar) {}