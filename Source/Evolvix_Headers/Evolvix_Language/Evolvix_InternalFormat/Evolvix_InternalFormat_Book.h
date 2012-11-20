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
#include "../../../Libraries/Evolvix_Language/Evolvix_InternalFormat/ProtocolBuffers/Evolvix_InternalFormat_Proto.h"


using namespace std;







class Evolvix_InternalFormat_Book {
    
    /*
    
    /// Parse
    /// Read Evolvix File using ANTLR and store it in the InternalFormat.
    Parse_Evolvix_File (string Filename_vpar);
    
    
    
    Save (string Filename_vpar) {};  // Save internal state completely
    Load (string Filename_vpar) {};  // restore internal state completely
    
    
    /// Export to various formats
    /// 
    Output_Proto_Text (string Filename_vpar) {};
    Output_BioPEPA (string Filename_vpar) {};
    Output_BioNetGen (string Filename_vpar) {};
    Output_Kappa (string Filename_vpar) {};
    Output_SBML (string Filename_vpar) {};



    /// Provide methods that point to internal tables for direct access if needed.
    
    TimeSeriesCount_Container() {}; // returns a pointer to the table
    
    TimeSeriesCount( Evolvix_ID ID_vpr) {}; //  Returns 
    
    
    
    
    
    
    
    // Ideal access patterns examples:
    
    
    // e->Action->ID(5)->Internal()->ProtoBuffDirectAccess
    
    
    // e->Action->UserIndex("4")-> HighLevel_Transaction_MethodOfWrapperClass
    
    


private:
    
    /// Each table gets a pointer here


     Evolvix_Proto::Evolvix_InternalFormat__Table__Query_TimeSeriesCount         TimeSeriesCount_Container;
     Evolvix_Proto::Evolvix_InternalFormat__Table__Model_Action                 Actions_Container;


*/





}; // end of class declaration




#endif // DEFINED___Evolvix_InternalFormat_Book_____lwke489382kdlfk203klsdfhlsj02lajd
