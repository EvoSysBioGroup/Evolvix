//
//  SDM_Exception_Initialize.cpp
//  SSA_SDM
//
//  Created by Kurt on 8/9/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "SDM_Exception_Initialize.h"

SDM_Exception_Initialize::SDM_Exception_Initialize() {}

SDM_Exception_Initialize::SDM_Exception_Initialize(const std::string& Message_rpar) {
    
    std::ostringstream Error_Stream;
    Error_Stream << "Initializing the sorting direct method (SDM) did not complete." << std::endl << Message_rpar;
    Tool_Exception(Error_Stream.str());
}