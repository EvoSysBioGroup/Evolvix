/////////////////////////////////////////////////////////////////
// file     TokenTranslator.h
// purpose  Everything needed for translating the ANTLR3 C target 
//          Token ID numbers into readable token-names.
//          Define  InitializationData structure and TokenDescription class
//          for each Lexer.
//          
// purpose  Include in the TokenTranslator.cpp as part of an initialization method.
//          implement the method that defines the WHOLE parameter space
//          as a local array of the EEControllerWorker Simulator core.
//          
//          See EEParameterEnums.h ParameterSpaceIDCode_enu for more explanations
//          on how to organize the layout in the presence of different models.
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008, 2017 Laurence Loewe
//
/////////////////////////////////////////////////////////////////
//
// created  lloewe Apr 30, 2008 9:32:16 PM 
// modified lloewe Nov 12, 2017 9:32:16 PM 
// 
/////////////////////////////////////////////////////////////////

#ifndef AFX_TokenTranslator_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_
#define AFX_TokenTranslator_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_



#include "EEDefineFoundations.h"
#include "TokenDescriptionEnums.h"
#include <string>





TODO:   ---- File is KO---(NN never completed) 2017-11-17 Lion ---------






// The basic element for defining string-ParameterSpaces in code
// ParameterIDCode_uoi32 serves as an identifier and is defined below
struct EEParameterStringInitializationData {

            counthere

            enum_from ANTLR
            
            Text of EnumFromAntlr
            
            GroupOf TypeOfSymbiol (enum Punct, bracket, copntrol, letter, digit...)
            
            Symbol itself
            
            ASCII designation
            Unicode designation
            Also known as
            
            B
            E
            S
            T
            Aliases names....
            Counts so far in file?
            Counts in all files?
            
            Errors associated with this symbol?


	///////////////////////////////////////////////////////////////////////////////////////////
	//////////////DONT EVER CHANGE THE THE SEQUENCE OF DEFINITIONS BELOW///////////////////////
	//////////////THIS WOULD MAKE ALL ParametersList DEFINITIONS INVALID///////////////////////


		// NAME AND DOCUMENTATION  /////////////////////////////////////////////////
		// ID codes, access strings and help texts 
		
		// fast access to parameter in code
		EEint32           ParameterIDCode_uoi32;            	// ID to check consistency of position in array
		
		// fast acces for user from console + tab results tables 	
		const EEchar*     NameShortID_uacha;         			// e.g. "lniow" (Abbbreviation, max 6 Letters)

		// readable identifier (same name as in code, only as string, => readable lable)	
		const EEchar*     NameLongID_uacha;       			// e.g. "LongNameInOneWord"
		
		// output identifiers 
		const EEchar*     LabelNiceList_uacha;      			// "Description of parameter (exactl. 55 letters).........:" 
		const EEchar*     LabelAxisGUI_uacha;    				// for nice buttons and graphics (1 line, < 55 letters)
		
		// parameter documentation (ascii only!)
		const EEchar*     Meaning_uacha;           			// Description for MultiRunAnalysis,1 line,any length
		const EEchar*     HelpShort_uacha;         			// QuickTip max 55 chars without repeating name(s)
		// Message format:  Any length allowed. No artificial newlines, except
		//  - for a new paragraph
		//  - before and after a subheading.
		//  - before and after each item in an enumeration like this one (always use " - ").
		const EEchar*     HelpLongWithFAQ_uacha;   // General description of parameter + questions about it
		const EEchar*     HelpPotentialUserErrors_uacha;     	// what can go wrong with it
		const EEchar*     HelpAdvancedProgrammer_uacha;  		// Eepsilons inner details about it
		const EEchar*     HelpBugsKnown_uacha;         		// "none" else description of bug(s)

	
		// DEFAULT AND OTHER SPECIAL VALUES  ///////////////////////////////////////
		
		const EEchar*     StringDefault_uacha;      // In absence of user info etc, use this
		EEint32             StringMaxLength_uoi32;    // maximal length of the string that is supported  
		EEint32             StringMinLength_uoi32;    // minimal length; shorter strings can exist but are known to be non-sense 
		const EEchar*     StringInvalid_uacha;      // this is *added* to invalidate a string
		const EEchar*     StringMissing_uacha;      // if a string contains only this then it means that its content is missing and not deliberately "".


		// access level for interactive users (top secret, hot, changable...)
		// in this case this is not determined by private, public, protected.
		// EVERYTHING is accessible to the programmer, however, this is the 
		// place where it is stored, what accessability should be granted to a user
		// during evolution etc...
		EEAccessLevelID_enu     AccessSecurityLevel_uoenu;

		// enum on how to interprete the data in the Value stored below 
		EEDataTypeID_enu    	DataTypeID_uoenu;   // so far only String_eni envisaged.

		// Here the actual current value of the parameter is stored
		const EEchar* 				Value_uacha;

		// Here the an auxilliary float as some EEControllerWorkerParameters do have a simple numerical meaning.
		double 					Value_uof64;

	
	
} ;





// The basic element of live string-ParameterSpaces
// ParameterIDCode_uoi32 serves as an identifier and is defined below
class EEParameterString {

public:
	///////////////////////////////////////////////////////////////////////////////////////////
	//////////////DONT EVER CHANGE THE THE SEQUENCE OF DEFINITIONS BELOW///////////////////////
	//////////////THIS WOULD MAKE ALL ParametersList DEFINITIONS INVALID///////////////////////


		// NAME AND DOCUMENTATION  /////////////////////////////////////////////////
		// ID codes, access strings and help texts 
		
		// fast access to parameter in code
		EEint32     ParameterIDCode_uoi32;            	// ID to check consistency of position in array
		
		// fast acces for user from console + tab results tables 	
		string     NameShortID_uostr;         			// e.g. "lniow" (Abbbreviation, max 6 Letters)

		// readable identifier (same name as in code, only as string, => readable lable)	
		string     NameLongID_uostr;       			// e.g. "LongNameInOneWord"
		
		// output identifiers 
		string     LabelNiceList_uostr;      			// "Description of parameter (exactl. 55 letters).........:" 
		string     LabelAxisGUI_uostr;    				// for nice buttons and graphics (1 line, < 55 letters)
		
		// parameter documentation (ascii only!)
		string     Meaning_uostr;           			// Description for MultiRunAnalysis,1 line,any length
		string     HelpShort_uostr;         			// QuickTip max 55 chars without repeating name(s)
		// Message format:  Any length allowed. No artificial newlines, except
		//  - for a new paragraph
		//  - before and after a subheading.
		//  - before and after each item in an enumeration like this one (always use " - ").
		string     HelpLongWithFAQ_uostr;   // General description of parameter + questions about it
		string     HelpPotentialUserErrors_uostr;     	// what can go wrong with it
		string     HelpAdvancedProgrammer_uostr;  		// Eepsilons inner details about it
		string     HelpBugsKnown_uostr;         		// "none" else description of bug(s)

	
		// DEFAULT AND OTHER SPECIAL VALUES  ///////////////////////////////////////
		
		// TODO harmonize these two lists.
		string     StringDefault_uostr;      // In absence of user info etc, use this
		EEint32     StringMaxLength_uoi32;    // maximal length of the string that is supported  
		EEint32     StringMinLength_uoi32;    // minimal length; shorter strings can exist but are known to be non-sense 
		string     StringInvalid_uostr;      // this is *added* to invalidate a string
		string     StringMissing_uostr;      // if a string contains only this then it means that its content is missing and not deliberately "".


		// access level for interactive users (top secret, hot, changable...)
		// in this case this is not determined by private, public, protected.
		// EVERYTHING is accessible to the programmer, however, this is the 
		// place where it is stored, what accessability should be granted to a user
		// during evolution etc...
		EEAccessLevelID_enu     AccessSecurityLevel_uoenu;

		// enum on how to interprete the data in the Value stored below 
		EEDataTypeID_enu    	DataTypeID_uoenu;   // so far only String_eni envisaged.

		// Here the actual current value of the parameter is stored
		string 				Value_uostr;

		// Here the an auxilliary float as some EEControllerWorkerParameters do have a simple numerical meaning.
		double 					Value_uof64;

	
	
} ;












































class TokenTranslator {

	
	// Construct the actively used parameter space from the static arrays
	// that are stored in this method. 
	// Set all current values to their compile time default.
	// The resulting active parameter space is specific to EEControllerWorker.
	virtual string ParameterListInitializeDefaults_str();
	



}



// Construct the actively used parameter space from the static arrays
// that are stored in this method. 
// Set all current values to their compile time default.
// The resulting active parameter space is general for all models of all simulators.
string TokenTranslator::ParameterListInitializeDefaults_str () {

	// Since the parameter space definition is very large, it was moved to a separate file:
	
	#include "TokenDescriptionTable.h"
		
	// TODO check the integrity of that parameter space before initializing!
	
	
	for (int i = FirstEEControllerWorkerStringParameterMinusOne_eni; i <= LastEEControllerWorkerStringParameterPlusOne_eni; i++) {
		
		EEParameterString NextElement_loPar; 

		NextElement_loPar.ParameterIDCode_uoi32 = ParameterInitialization_laPar[i].ParameterIDCode_uoi32;
		NextElement_loPar.NameShortID_uostr = ParameterInitialization_laPar[i].NameShortID_uacha;
		NextElement_loPar.NameLongID_uostr = ParameterInitialization_laPar[i].NameLongID_uacha;
		NextElement_loPar.LabelNiceList_uostr = ParameterInitialization_laPar[i].LabelNiceList_uacha;
		NextElement_loPar.LabelAxisGUI_uostr = ParameterInitialization_laPar[i].LabelAxisGUI_uacha;
		NextElement_loPar.Meaning_uostr = ParameterInitialization_laPar[i].Meaning_uacha;
		NextElement_loPar.HelpShort_uostr = ParameterInitialization_laPar[i].HelpShort_uacha;
		NextElement_loPar.HelpLongWithFAQ_uostr = ParameterInitialization_laPar[i].HelpLongWithFAQ_uacha;
		NextElement_loPar.HelpPotentialUserErrors_uostr = ParameterInitialization_laPar[i].HelpPotentialUserErrors_uacha;
		NextElement_loPar.HelpAdvancedProgrammer_uostr = ParameterInitialization_laPar[i].HelpAdvancedProgrammer_uacha;
		NextElement_loPar.HelpBugsKnown_uostr = ParameterInitialization_laPar[i].HelpBugsKnown_uacha;
		NextElement_loPar.StringDefault_uostr = ParameterInitialization_laPar[i].StringDefault_uacha;
		NextElement_loPar.StringMaxLength_uoi32 = ParameterInitialization_laPar[i].StringMaxLength_uoi32;
		NextElement_loPar.StringMinLength_uoi32 = ParameterInitialization_laPar[i].StringMinLength_uoi32;
		NextElement_loPar.StringInvalid_uostr = ParameterInitialization_laPar[i].StringInvalid_uacha;
		NextElement_loPar.StringMissing_uostr = ParameterInitialization_laPar[i].StringMissing_uacha;
		NextElement_loPar.AccessSecurityLevel_uoenu = ParameterInitialization_laPar[i].AccessSecurityLevel_uoenu;
		NextElement_loPar.DataTypeID_uoenu = ParameterInitialization_laPar[i].DataTypeID_uoenu;
		NextElement_loPar.Value_uostr = ParameterInitialization_laPar[i].Value_uacha;
		NextElement_loPar.Value_uof64 = ParameterInitialization_laPar[i].Value_uof64;
		
		Parameter.insert(Parameter.end(), NextElement_loPar);
	}
	
	
	return "OK";
}





#endif //AFX_TokenTranslator_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_
