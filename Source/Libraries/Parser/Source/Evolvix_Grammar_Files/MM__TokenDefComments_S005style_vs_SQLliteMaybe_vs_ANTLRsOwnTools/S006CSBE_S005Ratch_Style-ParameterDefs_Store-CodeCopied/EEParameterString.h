/////////////////////////////////////////////////////////////////
// file     EEParameterString.h
// purpose  Everything needed for accessing the string parameter spaces.
//          Define a InitializationData structure and a EEParameter class
//          for each type of parameter that will get its own parameter space. 
//          Here:
//           - EEParameterString in EEControllerWorker 
//          
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe Apr 30, 2008 9:32:16 PM 
// modified lloewe May 2, 2008 9:32:16 PM 
// 
/////////////////////////////////////////////////////////////////

#ifndef AFX_EEEEParameterString_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_
#define AFX_EEEEParameterString_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_



#include "EEDefineFoundations.h"
#include "EEParameterEnums.h"
#include <string>











// The basic element for defining string-ParameterSpaces in code
// ParameterIDCode_uoi32 serves as an identifier and is defined below
struct EEParameterStringInitializationData {


	///////////////////////////////////////////////////////////////////////////////////////////
	//////////////DONT EVER CHANGE THE THE SEQUENCE OF DEFINITIONS BELOW///////////////////////
	//////////////THIS WOULD MAKE ALL ParametersList DEFINITIONS INVALID///////////////////////


		// NAME AND DOCUMENTATION  /////////////////////////////////////////////////
		// ID codes, access strings and help texts 
		
		// fast access to parameter in code
		EEint32     ParameterIDCode_uoi32;            	// ID to check consistency of position in array
		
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
		EEint32     StringMaxLength_uoi32;    // maximal length of the string that is supported  
		EEint32     StringMinLength_uoi32;    // minimal length; shorter strings can exist but are known to be non-sense 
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



 	
//	TODO the following ideas may have some merit
//         - melt the design below and the latest EEParameterSimple Query methods to a full EEParameterString String class.
//class EEParameterString {
////******************************************************************************
////***
////*** Class:           EEParameterString                    Version:  1.0
////*** Filename:        EEParameterString                    (*.h / *.cpp)
////*** Project:         EEPSLION EEModuleBasicLibrary
////*** InitialDesign:   11 Aug 2001		
////*** LastDesignCheck: 11 Aug 2001		
////*** Owner:           Laurence Loewe
////*** Description:     facilitate storing of single run results in RAM and XML
////***                  
////******************************************************************************
//public: 
//
//  EEParameterString() {   ParameterName_postr = ""; Content_postr = "";  };
//  ~EEParameterString() {};
//  
//  
//  
//  bool 		ContentIsInteresting_boo() { if (Content_postr == "") { return false;} else { return true;}  };
//  string  	GetParameterName_str() { return ParameterName_postr;};   
//  string  	GetContent_str() { return Content_postr;};
//  
//  void    voiPutContent(const string& crostrNewContent) { 
//         	    // this element names should conform to any enconding!
//         	    EEstrCheckTabFreeLineFor7BitAndXMLPurity(crostrNewContent, true) ;
//         	    postrContent = crostrNewContent;
//  };   
//  
//  void    voiPutParameterName(const string& crostrNewName) { 
//
//         	    // is the name submitted a single word?
//         	    istringstream lostmNameTest(crostrNewName);
//         	    string lostrNameReRead;
//         	    lostmNameTest >> lostrNameReRead;
//         	    if (lostrNameReRead != crostrNewName)
//         	    { // whitespace was in name
//         	     	throw EEError("Parameter name \""+crostrNewName+"\" included spaces!" 
//         	    				,0,"",0);
//         	    }
//         	    // this element names should conform to any enconding!
//         	    EEstrCheckTabFreeLineFor7BitAndXMLPurity(crostrNewName, true) ;
//         	    
//         	    postrParameterName = crostrNewName;
//  };   
//  
//
//  
//private:
//
//
// /// properties ///////////////////
//  string      postrParameterName;
//  string      postrContent;
//
////******************************************************************************
////***                        End of Declaration of EEParameterString
////******************************************************************************
//};





	
	
//
//	
//	TODO the following idea may have some merit
//
//
//	class EEParameterGaussShortMultiRun {
//	//******************************************************************************
//	//***
//	//*** Class:           EEParameterGaussShortMultiRun         Version:  1.0
//	//*** Filename:        EEParameterGaussShortMultiRun         (*.h / *.cpp)
//	//*** Project:         EEPSLION EEModuleBasicLibrary
//	//*** InitialDesign:   11 Aug 2001		
//	//*** LastDesignCheck: 11 Aug 2001		
//	//*** Owner:           Laurence Loewe
//	//*** Description:     facilitate storing of simple gauss distributions MRR 
//	//***                  observations in RAM and XML
//	//***                  
//	//***                  This class extents GaussShort to the analysis of multiruns.
//	//***                  Thus
//	//***                    - one distribution is for combining the
//	//***                      distributions of all single runs
//	//***                    - then each xml value of GaussShort gets its own
//	//***                      GaussShort distribution
//	//***                  
//	//******************************************************************************
//	public: 
//
//	  EEParameterGaussShortMultiRun() { };
//	  
//	  ~EEParameterGaussShortMultiRun() {};
//	  
//	  bool booContentIsInteresting() {
//	      if (CombinedDistribution.f64GetNumberOfObservations() == 0)  
//	         { return false;} else { return true;}
//	  };
//	  
//	  // initializes the names of the EEParameterGaussShort objects by adding
//	  // TheGeneralOriginalParameterName + Property (Mean StdDev...)
//	  void voiPrepareMultiRunResultStructure(const string& crostrParameterName);
//
//	  // adds a SingleRunResult to the MRR structure and computes all values
//	  void voiAddSingleRunResultParameterGaussSimple(  
//	        const EEParameterGaussShort& crogauSingleRunObservationGaussSimple);
//	  
//	  // add a MRR to this MRR to allow combination of various MRRs
//	  // after MRRs are combined this way, it is assumed that no SRRs will follow.
//	  void voiAddMultiRunResultParameterGaussSimple(  
//	        const EEParameterGaussShortMultiRun& crogauMultiRunObservationGaussSimple);
//	  
//	  
//
//	  //////// properties /////////////////////////////////////////
//	  string      postrParameterName;
//	  
//	  // compute what would result, if all single observations would be combined
//	  EEParameterGaussShort CombinedDistribution;
//	  
//	  
//	  // compute a distribution for each one of the various types of values in 
//	  // the distributions combined. 
//	  EEParameterGaussShort DistributionOfMean;
//	  EEParameterGaussShort DistributionOfStandardDeviation;
//	  EEParameterGaussShort DistributionOfCoefficientOfVariation;
//	  EEParameterGaussShort DistributionOfCoefficientOfVariation;
//	  EEParameterGaussShort DistributionOfStandardError;
//	  EEParameterGaussShort DistributionOfpof64MinimumObserved;
//	  EEParameterGaussShort DistributionOfMaximumObserved;
//	  EEParameterGaussShort DistributionOfValueOfLastObservation;
//	  EEParameterGaussShort DistributionOfSumOfObservations;
//	  EEParameterGaussShort DistributionOfSumOfSquaredObservations;
//	  EEParameterGaussShort DistributionOfRoundingErrorIndicator;
//	  EEParameterGaussShort DistributionOfRoundingErrorEstimatorWorst;
//	  EEParameterGaussShort DistributionOfDistributionsCombined;
//	    
//	  
//
//	//******************************************************************************
//	//***                        End of Declaration of EEParameterGaussShortMultiRun
//	//******************************************************************************
//	};
//
//







#endif //AFX_EEEEParameterString_H__F6892584_20BC_11D3_A665_78CD00C10000__INCLUDED_
