//
//  Evolvix_File_Initial_Parsing.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/17/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef	DEFINED_Evolvix_File_Initial_Parsing_glob_H
#define  DEFINED_Evolvix_File_Initial_Parsing_glob_H


#ifdef __cplusplus
extern "C" {
#endif


// The whole model is parsed in one go by this function, which 
// 1. constructs the ANTLR lexer and parser
// 2. calls the code that parses everything into internal memory
// 3. destructs all parsing structures (No longer needed). 
//
#include "../../../Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/antlr3.h"


int ANTLR3_CDECL


// ANTLR_call_to_start_parsing
Evolvix_File_Initial_Parsing_glob (char Filename_racha[] ) ; // default should be == NULL




#ifdef __cplusplus
}
#endif

#endif	//DEFINED_Evolvix_File_Initial_Parsing_glob_H
