///////////////////////////////////////////////////////
//
// Filename:		Evolvix_Worker_Main.cpp
//
// Purpose:			Define the overall main loop for the Evolvix worker.
//
// Context:			2012 Evolvix_InternalFormat_Proto
//
// Current owner:	Laurence Loewe (LLoewe)
// Contributors:	
//
// License:			BSD
//
///////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>

#include "Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"


//////////////////////////////////////////////////////////////////////////////////////////
// 
// Main function:   
//    1.  Basic infrastructure setup etc.
//    2.  Determine which file to parse.
//    3.  Parse the file by calling the Evolvix_Parser library that uses ANTLR.
//    4.  After parsing everything should be stored in the internal representation. 
//    5.  As evidence of this, generate 
//          - proto text output of everything
//          - lists of selected high level entries (e.g. actions, parts, laws)
//          - summaries of how many entries are in each table (this will stay)
//    6.  Do all necessary model transformations to prepare for handing data over to analyzers.
//    7.  Call analyzers to have them get the data they need for performing their analyses.
//    8.  Call analyzers to have them perform their analysis.
//    9.  Finalize output.
//    10. Shutdown
//

int main(int argc, char* argv[]) {

    // 1. Basic infrastructure setup etc.

    std::cout    << "Welcome to Evolvix!\n"
            << "Version 0.0.1 is setting up work ... " << std::endl ;


    // 2. Determine which file to parse.
    
	  if (argc > 2) {
		std::cerr << "\nUsage:  " << argv[0] << "    Name_Of_Your_Evolvix_File" << std::endl;
		return -1;
	  }

    
    std::cout   
    << "Processing file specified at command line or else \"e.txt\" in current folder ..." << std::endl ;
    
    // std::cout   
    //<< "File specified at command line (if any): " << argv[1] << std::endl << std::endl ;

    
    // 3. Parse the file by calling the Evolvix_Parser library that uses ANTLR.
    
    std::string Parser_Result_Description = "";
    
    int returnCode = -1;
    
    // Parser_Result_Description
    std::cout << "<<======= Parsing started ..." << std::endl;

    returnCode = Evolvix_File_Parsing_glob(argv[1] , "./e.txt");
    
    std::cout << "<<======= Parsing completed. Result: " <<  returnCode << std::endl;

  return 0;
}
