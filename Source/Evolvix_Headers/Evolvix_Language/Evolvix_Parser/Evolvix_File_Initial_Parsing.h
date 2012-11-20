//
//  Evolvix_File_Initial_Parsing.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/17/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef	DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
#define  DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai


#ifdef __cplusplus
extern "C" {
#endif


// The whole model is parsed in one go by this function, which 
// 1. constructs the ANTLR lexer and parser
// 2. calls the code that parses everything into internal memory
// 3. destructs all parsing structures as they are no longer needed.
// 4. If there are any errors, they are returned as a c-string
//



// #include "../../../Dependencies/Free/ANTLR_C_Library/libantlr3c-3.4/include/antlr3.h"

// original return
// int ANTLR3_CDECL
// Evolvix_File_Initial_Parsing_glob (char Filename_rPar[] ) ; // default should be == NULL


// ANTLR_call_to_start_parsing
    
char *
Evolvix_File_Initial_Parsing_glob   (
     char  Filename_Specified_ByUser_rpar[],  // What the User wanted
     char  Filename_Default_Backup_rpar []    // e.g. "./e.txt" needs to be defined by the calling code
);
    
    




#ifdef __cplusplus
}
#endif

#endif	//DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
