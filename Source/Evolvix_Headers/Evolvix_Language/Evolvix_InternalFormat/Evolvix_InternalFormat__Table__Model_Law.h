///////////////////////////////////////////////////////
//
// Filename:		Evolvix_InternalFormat__Table__Model_Law.h
//
// Purpose:			Declare Evolvix_InternalFormat__Table__Model_Law, 
//					which encapsulates everything about a law.
//
///////////////////////////////////////////////////////

// Change Log
// 2012-11-15 LLoewe: Created this file
//


// Todo
// - 



#ifndef DEFINED___Evolvix_InternalFormat__Table__Model_Law_____lwke489382kdlfk203klsdfhlsj02lajd
#define DEFINED___Evolvix_InternalFormat__Table__Model_Law_____lwke489382kdlfk203klsdfhlsj02lajd



#include <iostream>
#include <string>
// #include "Evolvix_InternalFormat__Table__Model_Law.pb.h"
#include "../../Shared.hpp"
using namespace std;







class Evolvix_InternalFormat__Table__Model_Law {

	// Accesspattern:
	// eBook.Model_Law.WhatIwantToDoWithTheLaw (Law_ID, other params as needed). 
	//                 The method takes the Law_ID, finds the right record and does it.
	//                 =====> no need for extra access methods. 
	//
	
	
	// Method for access to individual laws based on various IDs.
	// ID        (Evolvix_ID ID_vpar) {}; No longer needed. Always transfer this ID along with any request.
	Evolvix_ID 	UserIndex (string UserIndex_vpar) {}; // search for longer string ID and return short int ID
	Evolvix_ID	UserName  (string UserIndex_vpar) {}; // search for longer string ID and return short int ID
	
	
	// To make debugging easy
	inline string DebugString_Proto_Formatted_Table () {
		return Proto_Internal_Law_Table.DebugString() ; 
	}
	
	
	
		
	
	
	
	


	
	
	
	
	// Emergency access to ProtocolBuffers basic Keyword Element in Container
	inline ::Evolvix_Proto::Evolvix_Proto__Model_Law*    			Internal ( Evolvix_ID Law_ID_vpar) {
//		return *Proto_Internal_Law->mutable_law( static_cast<int>(Law_ID_vpar) );
	};
	
	// Emergency access to ProtocolBuffers Container 
	inline ::Evolvix_Proto::Evolvix_Proto__Model_Law_Table*   	Internal_Table () {
	// 	return *Proto_Internal_Law_Table;
	};
	
private:

    // define the internal protocol buffers structure
	::Evolvix_Proto::Evolvix_Proto__Model_Law_Table     Proto_Internal_Law_Table ;


}; // end of class declaration Evolvix_InternalFormat__Table__Model_Law




#endif // DEFINED___Evolvix_InternalFormat__Table__Model_Law_____lwke489382kdlfk203klsdfhlsj02lajd
