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

// Change Log
// 2012-11-18 LLoewe: Created this file
//


// Todo
// - All includes
//    3.  Parse the file by calling the Evolvix_Parser library that uses ANTLR.
//    4.  After parsing everything should be stored in the internal representation.
//    5.  As evidence of this, generate
//          - proto text output of everything
//          - lists of selected high level entries (e.g. actions, parts, laws)
//          - summaries of how many entries are in each table (this will stay)
// and then the rest until the first full simulatoin...




#include <iostream>
#include <fstream>
#include <string>

// include Evolvix_InternalFormat along with the lower level ProtocolBuffers definitions
#include "../Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Book.h"

// Include a function that does all Evolvix specific ANTLR parsing.
// This function is implemented by the Evolvix_Parser Library that takes care of all ANTLR details.
// The call to this function triggers all parsing and completes it. 
#include "../Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_File_Parsing.hpp"



using namespace std;


//////////////////////////////////////////////////////////////////////////////////////////


						/*
						// This function fills in an action name  based on user input.
						void PromptForName(Evolvix_Proto::Evolvix_Full_Model_Action* Action_rpar) {
						  cout << "Enter name of action: ";
						  getline(cin, * Action_rpar->mutable_action_username());
						
						}
						
						// Iterates though all action in the container and prints their name.
						void ListActions(const Evolvix_Proto::Evolvix_Full_Model_Actions_Container& Actions_Container) {
						  for (int i = 0; i < Actions_Container.action_size(); i++) {
							const Evolvix_Proto::Evolvix_Full_Model_Action& action = Actions_Container.action(i);
						
							cout << "Action_UserName() : " << action.action_username() << endl;
						
						  }
						}
						*/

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

//////////////////////////////////////////////////////////////////////////////////////////
//    1. Basic infrastructure setup etc.

  // Verify that the version of the library that we linked against is
  // compatible with the version of the headers we compiled against.
  GOOGLE_PROTOBUF_VERIFY_VERSION;
    
  cout    << "Welcome to Evolvix!\n"
            << "Version 0.001 will end after processing your file " << endl ;
            
            
  // set up the eBook that will manage all data
  Evolvix_InternalFormat_Book  eBook;
            
            

//////////////////////////////////////////////////////////////////////////////////////////
//    2. Determine which file to parse.

    // DEBUG:  cout    << "\tBinary: " << argv[0] << "\n\tFile to be processed: " << argv[1]<< "\n\tUnused extra arguments: " << argv[2] <<" "<< argv[3] <<" "<< argv[4] <<" \n"<<  endl;

	  if (argc > 2) {
		cerr << "\nUsage:  " << argv[0] << "    Name_Of_Your_Evolvix_File" << endl;
		return -1;
//	  } else {
//		  cout    << "Processing \""  << argv[1] <<  "\" ..." <<  endl;
	  }


//////////////////////////////////////////////////////////////////////////////////////////
//    3. Parse the file by calling the Evolvix_Parser library that uses ANTLR.
    
    string Parser_Result_Description = "";
    
    int returnCode = -1;
    
    
    // Parser_Result_Description  =   // returns char *
    returnCode = Evolvix_File_Parsing_glob	(
        argv[1] ,                // char  Filename_Specified_ByUser_rpar[],  // What the User wanted
         "./e.txt"  // char  Filename_Default_Backup_rpar []    // e.g. "./e.txt" needs to be defined by the calling code
    );
    
    std::cout << "Parsing completed. Result: " <<  returnCode << endl;
    
    
    
//////////////////////////////////////////////////////////////////////////////////////////
//    4. After parsing everything should be stored in the internal representation.
//    5. As evidence of this, generate 
//          - proto text output of everything
//          - lists of selected high level entries (e.g. actions, parts, laws)
//          - summaries of how many entries are in each table (this will stay)

	std::cout 	<< "Debug Proto Text Output Start--------------------------------\n"
                << eBook.Output_Proto_DebugText()
                << "Debug Proto Text Output End  --------------------------------\n"
                << endl;

	

									/*
									  Evolvix_Proto::Evolvix_Full_Model_Actions_Container Actions_Container;
									
									  {
										// Read the existing Actions_Container.
										fstream input(argv[1], ios::in | ios::binary);
										if (!input) {
										  cout << argv[1] << ": File not found.  Creating a new file." << endl;
										} else if (!Actions_Container.ParseFromIstream(&input)) {
										  cerr << "Failed to parse Actions_Container." << endl;
										  return -1;
										}
									  }
									
									  // Add an action.
									  PromptForName(Actions_Container.add_action());
									  
									  
									  
									  
										ListActions(Actions_Container);
									
									  
									  
									
									  {
										// Write the new Actions_Container back to disk.
										fstream output(argv[1], ios::out | ios::trunc | ios::binary);
										if (!Actions_Container.SerializeToOstream(&output)) {
										  cerr << "Failed to write Actions_Container." << endl;
										  return -1;
										}
									  }
									  
									  
									 */ 
									  
  
  
//    6. Do all necessary model transformations to prepare for handing data over to analyzers.
//			eBook.WorkFlow_Resolve_ReversibleActions()  ;
//			eBook.WorkFlow_Compile_SSA_ActionLaws_From_Actions_And_Laws() ;
  
  
//    7. Call analyzers to have them get the data they need for performing their analyses.
//    8. Call analyzers to have them perform their analysis.
//    9. Finalize output.  
  
//    10. Shutdown
  

  // Optional:  Delete all global objects allocated by libprotobuf.
  google::protobuf::ShutdownProtobufLibrary();

  return 0;
}
