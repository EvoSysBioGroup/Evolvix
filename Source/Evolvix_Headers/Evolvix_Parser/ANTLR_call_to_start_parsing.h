//
//  ANTLR_call_to_start_parsing.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/17/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef	DEFINED_ANTLR_CALL_TO_START_PARSING_H
#define  DEFINED_ANTLR_CALL_TO_START_PARSING_H


#if defined(__APPLE__) || defined(__DragonFly__) || defined(__OpenBSD__) || defined(__Bitrig__)
# undef HAVE_MALLOC_H
#endif

#ifdef __cplusplus
extern "C" {
#endif


// The whole model is parsed in one go by this function, which 
// 1. constructs the ANTLR lexer and parser
// 2. calls the code that parses everything into internal memory
// 3. destructs all parsing structures (No longer needed). 
//
#include    "antlr3.h"



int ANTLR3_CDECL


// ANTLR_call_to_start_parsing_glo
ParseModelDescriptionFile_g_funct_int	(char Filename_racha[] ) ; // default should be == NULL





#ifdef __cplusplus
}
#endif

#endif	//_ANTLR_CALL_TO_START_PARSING_H
