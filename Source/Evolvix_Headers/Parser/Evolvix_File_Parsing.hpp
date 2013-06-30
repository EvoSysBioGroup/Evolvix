//
//  Evolvix_File_Initial_Parsing.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/17/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef	DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
#define  DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai

#include <string>

#include "Evolvix_Protobuf_Full.pb.h"
namespace EPB = Evolvix::Internal_Rep::Protobuf;

// The whole model is parsed in one go by this function, which 
// 1. constructs the ANTLR lexer and parser
// 2. calls the code that parses everything into internal memory
// 3. destructs all parsing structures as they are no longer needed.
// 4. If there are any errors, they are returned as a c-string
//


// ANTLR_call_to_start_parsing
    
EPB::Quest* Evolvix_File_Parsing_glob(const std::string);
    
    


#endif	//DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
