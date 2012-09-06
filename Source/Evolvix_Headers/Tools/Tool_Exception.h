//
//  Tool_Exception.h
//  SSA_SDM
//
//  Created by Kurt on 8/9/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef SSA_SDM_Tool_Exception_h
#define SSA_SDM_Tool_Exception_h

#include <stdexcept>
#include <iostream>
#include <string>
#include <sstream>

class Tool_Exception : public std::runtime_error {
    public:
        /** Default constructor.
        */
        Tool_Exception();
    
        /** Non-default constructor that accepts a message.
        @param Message_rpar of type std::string
        */
        Tool_Exception(const std::string &);
    
        /** Returns the message that is displayed when the exception is thrown.
         @return Message of type std::string.
         @sa Tool_Exception::Message
        */
};

#endif
