/////////////////////////////////////////////////////////////////
// file     EEControllerWorkerParameterSpace.h
// purpose  Include in the EEControllerWorker.cpp as part of an initialization method.
//          implement the method that defines the WHOLE parameter space
//          as a local array of the EEControllerWorker Simulator core.
//          
//          See EEParameterEnums.h ParameterSpaceIDCode_enu for more explanations
//          on how to organize the layout in the presence of different models.
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe May 2, 2008 7:41:38 PM 
// modified lloewe May 2, 2008 7:41:38 PM 
// 
/////////////////////////////////////////////////////////////////


// all necessary includes are at the beginning of EEControllerWorker.cpp


#ifndef AFX_EEControllerWorkerParameterSpace_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_
#define AFX_EEControllerWorkerParameterSpace_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_

// 	WARNING: The following code is local to an initialization method of EEControllerWorker

// All includes should have been imported above at the top of EEControllerWorker.h, before the class definition is started.
// #include "EEParameterString.h"


// Access to parameter space:
// Is only possible within EEControllerWorker and its friends:
//   - Parameter[0].Value
//   - Parameter[PlanEndSimulationAt_Time_S006eni].GetLabelNiceList_str()


EEParameterStringInitializationData ParameterInitialization_laPar []  ={
// This array is local to an initialization method and needs to be transferred to the real thing.
// LastEEControllerWorkerStringParameterPlusOne_eni gives access to the element after the last official one
// but does not give the number of elements of the array. 
		// remember:     arr[5] => first element = a[0] to last = a[4]  
		//               enums without anything start with 0,1,2,3...

// Leave the dummy parameter below in place! They are needed to make simple iterators over parameter space(s). 
		
		
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	FirstEEControllerWorkerStringParameterMinusOne_eni ,  		// ParameterIDCode_uoi32
	"1rstGenParM1_OrShorter",									// NameShortID_uacha 
	"FirstGeneralWorkerParameterMinusOne",						// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"DescriptionDummyParameter_exactly_55_letters ....... : ", 	// LabelNiceList_uacha;      			
	"Description_of_Dummy_AxisGUI_Shorter_Than_55_letters___", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Meaning_described_in_1_line_without_CRLFTAB_any_length_",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"HelpShort_described_in_shorter_than_55_letters_________",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	"This parameter merely helps structuring parameter space." 
	""	,														// HelpLongWithFAQ_uacha					
	"none" ,  													// HelpPotentialUserErrors_uacha
	"Use the corresponding enum-item to loop " 
	"over many parameters automatically in C++." ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	""	,														// StringDefault_uacha - In absence of user info etc, use this
	1000000	,													// StringMaxLength_uoi32 - maximal length of the string that is supported  
	0	,														// StringMinLength_uoi32 - minimal length; shorter strings are non-sense 
	""	,														// StringInvalid_uacha - this is *added* to invalidate a string
	""	,														// StringMissing_uacha - if "" is not enough to indicate missing content
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	"", 									// Value_str  <========================================= HOT
	0 															// Value_f64  
},  ////////////////////////////////////////////////////////////////////////////







{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	ProjectID_EvoHo_SimulatorSpecific_EEWork_eni ,  			// ParameterIDCode_uoi32
	"ProjectID",												// NameShortID_uacha 
	"SimulatorSpecificProjectID",								// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"ProjectID specific to this simulator ............... : ", 	// LabelNiceList_uacha;      			
	"ProjectID specific to this simulator", 					// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Counter of simulation projects for this simulator to help manage results.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"Counter of simulation projects for this simulator",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	"Counter of simulation projects for this simulator to help manage results." 
	""	,														// HelpLongWithFAQ_uacha					
	"Keeping numbers of different projects separate is the "
	"responsibility of the user. If this is not done, results "
	"of different questions can be mixed up." ,  				// HelpPotentialUserErrors_uacha
	"Import ProjectID with the work units"
	"\nOpen Question: Should it be allowed to store "
	"SpeakingNameProjectIDs? Current Answer: No." ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"0"	,														// StringDefault_uacha - In absence of user info etc, use this
	1000	,													// StringMaxLength_uoi32 - maximal length of the string that is supported  
	0	,														// StringMinLength_uoi32 - minimal length; shorter strings are non-sense 
	""	,														// StringInvalid_uacha - this is *added* to invalidate a string
	""	,														// StringMissing_uacha - if "" is not enough to indicate missing content
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	"0", 									// Value_str  <========================================= HOT
	0 															// Value_f64  
},  ////////////////////////////////////////////////////////////////////////////


























//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strSimulatorID ; 
//											loparDefaultOfNextElement.uostrTabID    =    "SimID" ; 
//											loparDefaultOfNextElement.uostrName     =    "SimulatorID" ; 
//											loparDefaultOfNextElement.uostrValue    =    "S005"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005i32ReleaseID ; 
//											loparDefaultOfNextElement.uostrTabID    =    "RelID" ; 
//											loparDefaultOfNextElement.uostrName     =    "ReleaseID" ; 
//											loparDefaultOfNextElement.uostrValue    =    "0"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strTargetID ; 
//											loparDefaultOfNextElement.uostrTabID    =    "TarID" ; 
//											loparDefaultOfNextElement.uostrName     =    "TargetID" ; 
//											loparDefaultOfNextElement.uostrValue    =    ""  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005i32ResultComputationEraID ; 
//											loparDefaultOfNextElement.uostrTabID    =    "EraID" ; 
//											loparDefaultOfNextElement.uostrName     =    "ResultComputationEraID" ; 
//											loparDefaultOfNextElement.uostrValue    =    ""  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
									//											                	
									//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005i32ProjectID ; 
									//											loparDefaultOfNextElement.uostrTabID    =    "ProjID" ; 
									//											loparDefaultOfNextElement.uostrName     =    "ProjectID" ; 
									//											loparDefaultOfNextElement.uostrValue    =    "0"  ;   
									//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strGroupName ; 
//											loparDefaultOfNextElement.uostrTabID    =    "Group" ; 
//											loparDefaultOfNextElement.uostrName     =    "GroupName" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strPersonalName ; 
//											loparDefaultOfNextElement.uostrTabID    =    "Person" ; 
//											loparDefaultOfNextElement.uostrName     =    "PersonalName" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strGroupPIN ; 
//											loparDefaultOfNextElement.uostrTabID    =    "GroupPIN" ; 
//											loparDefaultOfNextElement.uostrName     =    "GroupPIN" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strPersonalPIN ; 
//											loparDefaultOfNextElement.uostrTabID    =    "PersPIN" ; 
//											loparDefaultOfNextElement.uostrName     =    "PersonalPIN" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strWebsite ; 
//											loparDefaultOfNextElement.uostrTabID    =    "Website" ; 
//											loparDefaultOfNextElement.uostrName     =    "Website" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strNation ; 
//											loparDefaultOfNextElement.uostrTabID    =    "Nation" ; 
//											loparDefaultOfNextElement.uostrName     =    "Nation" ; 
//											loparDefaultOfNextElement.uostrValue    =    "anonymous"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strAnsiCPU ; 
//											loparDefaultOfNextElement.uostrTabID    =    "AnsiCPU" ; 
//											loparDefaultOfNextElement.uostrName     =    "AnsiCPU" ; 
//											loparDefaultOfNextElement.uostrValue    =    ""  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strAnsiOS ; 
//											loparDefaultOfNextElement.uostrTabID    =    "AnsiOS" ; 
//											loparDefaultOfNextElement.uostrName     =    "AnsiOS" ; 
//											loparDefaultOfNextElement.uostrValue    =    ""  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005strCustomHardwareDescription ; 
//											loparDefaultOfNextElement.uostrTabID    =    "ManualCPU" ; 
//											loparDefaultOfNextElement.uostrName     =    "CustomHardwareDescription" ; 
//											loparDefaultOfNextElement.uostrValue    =    "unknown"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005f64ParticipantsMachineCPUTimeInDays ; 
//											loparDefaultOfNextElement.uostrTabID    =    "pmCPUtim" ; 
//											loparDefaultOfNextElement.uostrName     =    "ParticipantsMachineCPUTimeInDays" ; 
//											loparDefaultOfNextElement.uostrValue    =    "0"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005f64ParticipantsMachineWorkInGigaIndividuals ; 
//											loparDefaultOfNextElement.uostrTabID    =    "pmwork" ; 
//											loparDefaultOfNextElement.uostrName     =    "ParticipantsMachineWorkInGigaIndividuals" ; 
//											loparDefaultOfNextElement.uostrValue    =    "0"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005f64ParticipantsMachineSingleRunID ; 
//											loparDefaultOfNextElement.uostrTabID    =    "pmruns" ; 
//											loparDefaultOfNextElement.uostrName     =    "ParticipantsMachineSingleRunID" ; 
//											loparDefaultOfNextElement.uostrValue    =    "0"  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                                      	
//											loparDefaultOfNextElement.uoi32CodeID   =    enuS005LastGeneralStringParameterPlusOne ; 
//											loparDefaultOfNextElement.uostrTabID    =    "" ; 
//											loparDefaultOfNextElement.uostrName     =    "enuS005LastGeneralStringParameterPlusOne" ; 
//											loparDefaultOfNextElement.uostrValue    =    ""  ;   
//											eGeneralStringParameter.insert(eGeneralStringParameter.end(), loparDefaultOfNextElement);
//											                          
//											
//											
//											
//											















{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	LastEEControllerWorkerStringParameterPlusOne_eni ,  		// ParameterIDCode_uoi32
	"LastGenParP1_OrShorter",									// NameShortID_uacha 
	"LastGeneralWorkerParameterPlusOne",						// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"DescriptionDummyParameter_exactly_55_letters ....... : ", 	// LabelNiceList_uacha;      			
	"Description_of_Dummy_AxisGUI_Shorter_Than_55_letters___", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Meaning_described_in_1_line_without_CRLFTAB_any_length_",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"HelpShort_described_in_shorter_than_55_letters_________",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	"This parameter merely helps structuring parameter space."\
	""	,														// HelpLongWithFAQ_uacha					
	"none" ,  													// HelpPotentialUserErrors_uacha
	"Use the corresponding enum-item to loop "\
	"over many parameters automatically in C++." ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	""	,														// StringDefault_uacha - In absence of user info etc, use this
	1000000	,													// StringMaxLength_uoi32 - maximal length of the string that is supported  
	0	,														// StringMinLength_uoi32 - minimal length; shorter strings are non-sense 
	""	,														// StringInvalid_uacha - this is *added* to invalidate a string
	""	,														// StringMissing_uacha - if "" is not enough to indicate missing content
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	"", 									// Value_str  <========================================= HOT
	0 															// Value_f64  
}  /////////////////////////////////////////////////////////////////////////////



// Leave the dummy parameter above in place! They are needed to make simple iterators over parameter space(s). 



	
	
	
}; // end of the huge parameter space definition array








#endif //AFX_EEControllerWorkerParameterSpace_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_
