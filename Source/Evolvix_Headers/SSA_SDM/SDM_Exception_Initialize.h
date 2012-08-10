//
//  Header.h
//  SSA_SDM
//
//  Created by Kurt on 8/9/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef SSA_SDM_Exception_Initialize_h
#define SSA_SDM_Exception_Initialize_h
    
#include "Tool_Exception.h"

class SDM_Exception_Initialize : public Tool_Exception {
    public:
        /** The default constructor does not add any extra text to the message that is displayed when the exception is thrown.
        @sa SDM_Exception_Initialize:Message
        @sa Tool_Exception
        */
        SDM_Exception_Initialize();
    
        /** The non-default constructor adds the parameter to the message.
        @param Message_To_Add_rpar A string that is added to the message that displayed when the exception is thrown.
        @sa SDM_Exception_Initialize:Message
        @sa Tool_Exception
        */
        SDM_Exception_Initialize(const std::string&);
};
#endif
