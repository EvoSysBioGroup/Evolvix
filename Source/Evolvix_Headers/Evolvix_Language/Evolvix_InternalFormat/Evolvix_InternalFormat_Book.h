///////////////////////////////////////////////////////
//
// Filename:        Evolvix_InternalFormat_Book.h
//
// Purpose:         Declare Evolvix_InternalFormat_Book, 
//                  which encapsulates everything that Evolvix can specify in one class.
//                  A Book is a unit of related Models, Queries and Tasks, where
//                  Tasks are defined as what a human wants to be done.
//                  WorkUnits are defined by computers automatically based on tasks,
//                  to make it easier to schedule computations.
//
//
// Context:         2012 Evolvix_InternalFormat
//
// Current owner:   Laurence Loewe (LLoewe)
// Contributors: 
//
// License:         BSD
//
///////////////////////////////////////////////////////
///////////////////////////////////////////////////////

// Change Log
// 2012-11-15 LLoewe: Created this file
//


// Todo
// - 

#ifndef DEFINED___Evolvix_InternalFormat_Book_____lwke489382kdlfk203klsdfhlsj02lajd
#define DEFINED___Evolvix_InternalFormat_Book_____lwke489382kdlfk203klsdfhlsj02lajd



// See README.txt for information and build instructions.

#include <iostream>
#include <string>

// Include all the ProtocolBuffer dependencies that define the InternalFormat.
// #include "../../../Evolvix_Headers/Evolvix_Language/Evolvix_InternalFormat/Evolvix_InternalFormat_Proto.h"
#include "Evolvix_InternalFormat_Proto.h"






// Include all Wrapper Classes for the Proto_Tables
#include "Evolvix_InternalFormat__Table__Data_Variable.h"
#include "Evolvix_InternalFormat__Table__Model_Action.h"
#include "Evolvix_InternalFormat__Table__Model_Law.h"
#include "Evolvix_InternalFormat__Table__Model_Link_Action_To_Part.h"
#include "Evolvix_InternalFormat__Table__Model_Part.h"
#include "Evolvix_InternalFormat__Table__Query_TimeSeriesCount.h"
#include "Evolvix_InternalFormat__Table__Query.h"
#include "Evolvix_InternalFormat__Table__Task.h"
#include "Evolvix_InternalFormat__Table__WorkUnit.h"



using namespace std;







class Evolvix_InternalFormat_Book {

  public:


	// Workflow related transformations of the whole Book.
	// All return a string to facilitate extensive error reporting.
	// "" = empty string indicates everything is OK. 
	string WorkFlow_Resolve_ReversibleActions() {};
	string WorkFlow_Compile_SSA_ActionLaws_From_Actions_And_Laws() {};




    // Checkpointing capability functions. 
    // Return a message stating how many bytes were used or an error message. 
    string Save (string Filename_vpar) {};  // Save internal state completely
    string Load (string Filename_vpar) {};  // Restore internal state completely

    string Output_Proto_DebugText (  //later move to cpp file and write to file ---  string Filename_vpar
    ) {
    	string Reply; 
//    	Reply = Reply.append( Law.DebugText_Proto_Formatted_Table() );
    
    	return Reply;
    };





							/*
								/// Export to various formats
								/// 
								Output_BioPEPA (string Filename_vpar) {};
								Output_BioNetGen (string Filename_vpar) {};
								Output_Kappa (string Filename_vpar) {};
								Output_SBML (string Filename_vpar) {};
							*/


    
    
    
    // Parse not defined here.
    // Parsing needs a working eBook to get started, so setting up the eBook should not depend on parsing code.
    
    
    // Access patterns:
    //
    // Ideal object oriented design:
    //   eBook.Keyword.HighLevelTask( Evolvix_ID  Row_in_Table, other parameters)
    //
    // Emergency:
    //   eBook.Keyword.Internal(Evolvix_ID  Row_in_Table)->ProtocolBuffers_MutablePointer_Access...
    //   eBook.Keyword.Internal_Table->ProtocolBuffers_MutablePointer_Access...
    //
    // We decided against the use of pointers as we did not see any need for them.
    

	/////// The various Tables that provide access to all data //////////
	Evolvix_InternalFormat__Table__Data_Variable    	            Variable;
 	Evolvix_InternalFormat__Table__Model_Action    	                Action;
	Evolvix_InternalFormat__Table__Model_Law    	                Law;
	Evolvix_InternalFormat__Table__Model_Link_Action_To_Part    	Link_Action_To_Part;
	Evolvix_InternalFormat__Table__Model_Part    	                Part;
	Evolvix_InternalFormat__Table__Query_TimeSeriesCount    	    TimeSeriesCount;
	Evolvix_InternalFormat__Table__Query    	                    Query;
	Evolvix_InternalFormat__Table__Task    	                        Task;
	Evolvix_InternalFormat__Table__WorkUnit    	                    WorkUnit;
 	
	
	// Need to store WorkFlowState for the entire Book. 
	// Use the same ?? or Different enum as workflow state of WorkUnits. 
	
	
	
	private:
		// nothing at the moment.
		// We cannot guarantee that the rest of the code does not do something stupid with 
		// the internal representation. We will try to implement as many high level methods 
		// to automate as many tasks as we can, however, the need for low level access
		// to implement some new functionality somewhere is likely to persist. 
		// So instead of trying to restrict access and then have to declare many friend classes
		// we will directly allow access and use code review, automated tests, good design etc to catch errors.
		

}; // end of class declaration




#endif // DEFINED___Evolvix_InternalFormat_Book_____lwke489382kdlfk203klsdfhlsj02lajd
