//
//  Tool_Exception.cpp
//  SSA_SDM
//
//  Created by Kurt on 8/9/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Tool_Exception.h"

Tool_Exception::Tool_Exception() : std::runtime_error("Encountered an error while running an Evolvix tool.") {}

Tool_Exception::Tool_Exception(const std::string& Message_rpar) 
: std::runtime_error(Message_rpar) {}