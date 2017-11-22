/////////////////////////////////////////////////////////////////
// file     S006SingleRunParameterSpace.h
// purpose  Include in the S006SingleRun.cpp as part of an initialization method.
//          implement the method that defines the WHOLE parameter space
//          as a local array of the S006SingleRun Simulator core.
//          
//          See EEParameterEnums.h ParameterSpaceIDCode_enu for more explanations
//          on how to organize the layout in the presence of different models.
//          
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe May 1, 2008 2:37:34 PM 
// modified lloewe May 7, 2008 2:37:34 PM 
// modified lloewe 2009 Nov 12  2:37:34 PM 
// 
/////////////////////////////////////////////////////////////////


// all necessary includes are at the beginning of S006SingleRun.cpp


#ifndef AFX_S006SingleRunParameterSpace__H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_
#define AFX_S006SingleRunParameterSpace__H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_

// 	WARNING: The following code is local to an initialization method of S006SingleRun

// All includes should have been imported above at the top of S006SingleRun.h, before the class definition is started.
// #include "EEParameterSimple.h"


// Access to parameter space:
// Is only possible within S006SingleRun and its friends:
//   - Parameter[0].Value
//   - Parameter[PlanEndSimulationAt_Time_S006eni].GetLabelNiceList_str()


EEParameterSimple ParameterInitialization_laPar []  ={
		// This array is local to an initialization method and needs to be transferred to the real thing.
		// LastSimulatorParameterPlusOne_S006eni gives access to the element after the last official one
		// but does not give the number of elements of the array. 
				// remember:     arr[5] => first element = a[0] to last = a[4]  
				//               enums without anything start with 0,1,2,3...
		
		
		
// This array is local to an initialization method and needs to be transferred to the real thing.
	

// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
		
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	FirstSimulatorParameterMinusOne_S006eni ,  					// ParameterIDCode_uoi32
	"1rstSimParM1_OrShorter",									// NameShortID_uacha 
	"FirstSpecificParameterMinusOne",							// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"DescriptionDummyParameter_exactly_55_letters ....... : ", 	// LabelNiceList_uacha;      			
	"Description_of_Dummy_AxisGUI_Shorter_Than_55_letters___", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Description_of_Dummy_Units_Much_Shorter_Than_55_letters", 	// Units_uacha (ascii only, 1 line, < 55 letters)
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
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	0, 					// limit-max    ValueValidMaximum_uof64
	0, 					// default 		ValueDefault_uof64
	0, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	1e300, 				// min 			CurrentMinimum_uof64
	-1e300 				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		VerbosityLevel_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"Verbos",														// NameShortID_uacha 
		"VerbosityLevel",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"VerbosityLevel...................................... : ", 	// LabelNiceList_uacha;      			
		"VerbosityLevel ID", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"VerbosityLevel is an integer that indicates how much output should be produced during a simulation. Lower numbers = less ouput.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Used to help organise screen output as desired.",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		"Files in the central data repository are organized according to ProjectIDs "\
		"to speed up access to results." ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Cold_InformesAboutStateOfSimulator_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1000, 				// limit-max    ValueValidMaximum_uof64
		1000, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		1000, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		WorkUnitProjectID_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"ProjID",														// NameShortID_uacha 
		"ProjectID",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"ProjectID of this work unit ........................ : ", 	// LabelNiceList_uacha;      			
		"ProjectID of this work unit", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"ID of the computing project that this work unit belongs to",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Used to order simulation results for one simulator",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		"Files in the central data repository are organized according to ProjectIDs "\
		"to speed up access to results." ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	

	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		SeedForRandomNumberGenerator_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"RNGseed",														// NameShortID_uacha 
		"SeedForRandomNumberGenerator",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"SeedForRandomNumberGenerator ....................... : ", 	// LabelNiceList_uacha;      			
		"SeedForRandomNumberGenerator", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"SeedForRandomNumberGenerator gives seconds since epoch (1 Jan 1970). If set to 0, then a new seed is generated from the current time in sec + subseconds.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"SeedForRandomNumberGenerator",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e10, 				// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		SeedForRandomNumberGeneratorSubSec_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"RNGseedSubSec",														// NameShortID_uacha 
		"SeedForRandomNumberGeneratorSubSeconds",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"SeedForRandomNumberGeneratorSubSeconds ....................... : ", 	// LabelNiceList_uacha;      			
		"SeedForRandomNumberGeneratorSubSeconds", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"SeedForRandomNumberGeneratorSubSeconds gives the subseconds since the last second started. Usually (on MacOSX) these are microseconds.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"SeedForRandomNumberGeneratorSubSeconds",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e10, 				// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Workunit_FirstRun_SeedForRandomNumberGenerator_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"WUfirstRNGSeed",														// NameShortID_uacha 
		"Workunit_FirstRun_SeedForRandomNumberGenerator",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Workunit_FirstRun_SeedForRandomNumberGenerator ....................... : ", 	// LabelNiceList_uacha;      			
		"Workunit_FirstRun_SeedForRandomNumberGenerator", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Workunit_FirstRun_SeedForRandomNumberGenerator gives the seed that starts the DME bootstrap chain for producing input parameters.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Workunit_FirstRun_SeedForRandomNumberGenerator",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e10, 				// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Workunit_NumberOfRun_ForComparingRNGSeeds_S006eni_i32 ,  							// ParameterIDCode_uoi32
		"WUrunID",														// NameShortID_uacha 
		"Workunit_NumberOfRun_ForComparingRNGSeeds",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Workunit_NumberOfRun_ForComparingRNGSeeds ....................... : ", 	// LabelNiceList_uacha;      			
		"Workunit_NumberOfRun_ForComparingRNGSeeds", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Workunit_NumberOfRun_ForComparingRNGSeeds gives the number of the current run in the DME bootstrap chain (to help see whether input parameters are from the same chain).",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Workunit_NumberOfRun_ForComparingRNGSeeds",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e10, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Workunit_RandomNumberVariateDME_LowLevel_s_S006eni ,  							// ParameterIDCode_uoi32
		"WuDMEs",														// NameShortID_uacha 
		"Workunit_RandomNumberVariateDME_LowLevel_s",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Workunit_RandomNumberVariateDME_LowLevel_s ....................... : ", 	// LabelNiceList_uacha;      			
		"Workunit_RandomNumberVariateDME_LowLevel_s", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Workunit_RandomNumberVariateDME_LowLevel_s gives the actual s drawn from the specified DME for this run. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Workunit_RandomNumberVariateDME_LowLevel_s",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e10, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Workunit_RandomNumberVariateDME_AffectedParameterNumber_S006eni ,  							// ParameterIDCode_uoi32
		"WuDMEparID",														// NameShortID_uacha 
		"Workunit_RandomNumberVariateDME_AffectedParameterNumber",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Workunit_RandomNumberVariateDME_AffectedParameterNumber ....................... : ", 	// LabelNiceList_uacha;      			
		"Workunit_RandomNumberVariateDME_AffectedParameterNumber", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Workunit_RandomNumberVariateDME_AffectedParameterNumber gives the low level input parameter that was changed by a factor of (1 + s) where s = Workunit_RandomNumberVariateDME_LowLevel_s. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"Workunit_RandomNumberVariateDME_AffectedParameterNumber",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1e300, 					// invalid 		ValueInvalid_uof64
		-1e301, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e100, 			// min 			CurrentMinimum_uof64
		-1e100				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	

{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	SimulationPlanEndTime_S006eni ,  							// ParameterIDCode_uoi32
	"Tend",														// NameShortID_uacha 
	"SimulationPlanEndTime",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Planned end of simulation at time .................. : ", 	// LabelNiceList_uacha;      			
	"Time planned end of simulation", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[simulated time units]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Simulator will stop once this time is reached",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"Use to put an upper limit on the length of your runs",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	"If no other termination criterion is employed, this one is mandatory."\
	""	,														// HelpLongWithFAQ_uacha					
	"Measure computing time before entering large values" ,  	// HelpPotentialUserErrors_uacha
	"Incomplete runs will end before this time."\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	123, 					// default 		ValueDefault_uof64
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	123, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////



	
	
	
	
	
	
	
	
	
// 	Simulation_Measured_CPUTime_sec_S006eni,		// seconds it took this simulation to compute in microsec resolution
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Simulation_Measured_CPUTime_sec_S006eni ,  							// ParameterIDCode_uoi32
	"CPUTime",														// NameShortID_uacha 
	"Simulation_Measured_CPUTime_sec",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Simulation_Measured_CPUTime_sec ................................. : ", 	// LabelNiceList_uacha;      			
	"Simulation_Measured_CPUTime_sec", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[sec]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Simulation_Measured_CPUTime_sec should have microseconds resolution. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e15, 				// limit-max    ValueValidMaximum_uof64
	0, 					// default 		ValueDefault_uof64
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////


	
	
	// Simulation_Measured_RAMTimeCourse_Bytes_S006eni, // is a good indicator of overall RAM needs of the simulation (this can grow infinitely)
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Simulation_Measured_RAMTimeCourse_Bytes_S006eni ,  							// ParameterIDCode_uoi32
		"RAMbytes",														// NameShortID_uacha 
		"Simulation_Measured_RAMTimeCourse_Bytes",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Simulation_Measured_RAMTimeCourse_Bytes ................................. : ", 	// LabelNiceList_uacha;      			
		"Simulation_Measured_RAMTimeCourse_Bytes", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[bytes]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Simulation_Measured_RAMTimeCourse_Bytes is a good indicator of overall RAM needs of the simulation (this can grow infinitely). ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e15, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// Simulation_Measured_TimePointsComputed_FromStart2Finish_Count_S006eni, // is a good indicator of overall RAM needs of the simulation (this can grow infinitely)
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Simulation_Measured_TimePointsComputed_FromStart2Finish_Count_S006eni ,  							// ParameterIDCode_uoi32
		"TpointCnt",														// NameShortID_uacha 
		"Simulation_Measured_TimePointsComputed_FromStart2Finish_Count",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Simulation_Measured_TimePointsComputed_FromStart2Finish_Count ................................. : ", 	// LabelNiceList_uacha;      			
		"Simulation_Measured_TimePointsComputed_FromStart2Finish_Count", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Simulation_Measured_TimePointsComputed_FromStart2Finish_Count shows how many stops are computed by StochKit (directly related to RAM in Timecourse). ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e15, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// SimulationActualEndTime_S006eni,  // when did stochkit actually stop
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		SimulationActualEndTime_S006eni ,  							// ParameterIDCode_uoi32
		"TendObs",														// NameShortID_uacha 
		"SimulationActualEndTime",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"SimulationActualEndTime ................................. : ", 	// LabelNiceList_uacha;      			
		"SimulationActualEndTime", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"SimulationActualEndTime shows when did stochkit actually stop. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e15, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 	Simulation_DurationOfLastTimeStep_AsProposedByStochKit_S006eni, // What was the last update by StochKit? 
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Simulation_DurationOfLastTimeStep_AsProposedByStochKit_S006eni ,  							// ParameterIDCode_uoi32
		"DurLastStepStochKit",														// NameShortID_uacha 
		"Simulation_DurationOfLastTimeStep_AsProposedByStochKit",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Simulation_DurationOfLastTimeStep_AsProposedByStochKit ................................. : ", 	// LabelNiceList_uacha;      			
		"Simulation_DurationOfLastTimeStep_AsProposedByStochKit", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Simulation_DurationOfLastTimeStep_AsProposedByStochKit shows what stochkit did to reach the current time (i.e. how big was the last step?). ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e15, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// Simulation_DurationOfNextTimeStep_AsProposedByStochKit_S006eni,  // What whould stochkit have done next? 
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Simulation_DurationOfNextTimeStep_AsProposedByStochKit_S006eni ,  							// ParameterIDCode_uoi32
		"DurNextStepStochKit",														// NameShortID_uacha 
		"Simulation_DurationOfNextTimeStep_AsProposedByStochKit",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Simulation_DurationOfNextTimeStep_AsProposedByStochKit ................................. : ", 	// LabelNiceList_uacha;      			
		"Simulation_DurationOfNextTimeStep_AsProposedByStochKit", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Simulation_DurationOfNextTimeStep_AsProposedByStochKit shows What whould stochkit have done next (i.e. how big would the next step have been). ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e15, 				// limit-max    ValueValidMaximum_uof64
		0, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		0, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		SizeOfSystem_Omega_S006eni ,  							// ParameterIDCode_uoi32
		"Omega",														// NameShortID_uacha 
		"SizeOfSystem_Omega",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"SizeOfSystem_Omega ................................. : ", 	// LabelNiceList_uacha;      			
		"SizeOfSystem_Omega", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecules approx count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Linearly scales the number of molecules in the system",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
																		

						
						{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
							Hack_Copy_of_Key_Output_S006eni ,  							// ParameterIDCode_uoi32
							"Hack_Copy_of_Key_Output",														// NameShortID_uacha 
							"Hack_Copy_of_Key_Output",									// NameLongID_uacha 
							// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
							"Hack_Copy_of_Key_Output ............................ : ", 	// LabelNiceList_uacha;      			
							"Hack_Copy_of_Key_Output", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
							"[check code for units]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
							"Hack...",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
							"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
							// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
							// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
							""\
							""	,														// HelpLongWithFAQ_uacha					
							"" ,  	// HelpPotentialUserErrors_uacha
							""\
							"" ,				// HelpAdvancedProgrammer_uacha
							"none" ,													// HelpBugsKnown_uacha "none" else description
							"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
							"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
							Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
							EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
							0, 					// limit-min    ValueValidMinimum_uof64
							1e9, 				// limit-max    ValueValidMaximum_uof64
							-10, 					// default 		ValueDefault_uof64
							-1, 					// invalid 		ValueInvalid_uof64
							-10, 					// missing 		ValueMissing_uof64
							-10, 					// Value  <========================================= HOT
							0, 					// count 		CurrentNumberOfObservations_uof64
							0, 					// sum 			CurrentSumOfObservations_uof64
							0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
							0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
							0, 					// min 			CurrentMinimum_uof64
							0 					// max 			CurrentMaximum_uof64
						},  ////////////////////////////////////////////////////////////////////////////
						


// MARK: Durations
						
	
	
//		Duration_1_InitialBurnIn_TimeUnits_Input_S006eni ,  							// _Dur1BurnIn
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_1_InitialBurnIn_TimeUnits_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur1BurnIn",														// NameShortID_uacha 
		"Duration_1_InitialBurnIn_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_1_InitialBurnIn_TimeUnits........... : ", 	// LabelNiceList_uacha;      			
		"Duration_1_InitialBurnIn_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[simulated hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Allow initial artifacts to pass away before calibrating.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		48, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		48, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 		Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_Input_S006eni , 			// _Dur2Thres

	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur2Thres",														// NameShortID_uacha 
		"Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits ..: ", 	// LabelNiceList_uacha;      			
		"Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Just measure the minimum + maximum in this time to estimate thresholds. If 0 or negative, then absolute thesholds have to be given by the parameters, if positive, the thresholds are given as relative percentages, where 0% = minimum and 100% is the maximum.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		48, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		48, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 				Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts_Input_S006eni, 	// _Dur3BurnInCycl  Code requires >=2
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur3BurnInCycl",														// NameShortID_uacha 
		"Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts : ", 	// LabelNiceList_uacha;      			
		"Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[External or Internal CycleCounts]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Default = 2, which is how many cycles need to be observed before observations are free from weird initial effects. Applies to Internal and External equally.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		2, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		2, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 						Duration_3_MeasureEventsOfCycle_Observe_CycleCounts_Input_S006eni	// _Dur3ObsCycl - set to 1 to avoid dubious averaging

	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_3_MeasureEventsOfCycle_Observe_CycleCounts_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur3ObsCycl",														// NameShortID_uacha 
		"Duration_3_MeasureEventsOfCycle_Observe_CycleCounts",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_3_MeasureEventsOfCycle_Observe_CycleCounts : ", 	// LabelNiceList_uacha;      			
		"Duration_3_MeasureEventsOfCycle_Observe_CycleCounts", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[External or Internal CycleCounts]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Default = 1, Observe only a single cycle to avoid weird averaging effects. Applies to Internal and External equally.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		1, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		1, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	// 		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits_Input_S006eni  ,   // _Dur3tStartInSync - set to 96h to avoid dubious averaging

	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur3tStartInSync",														// NameShortID_uacha 
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits ...: ", 	// LabelNiceList_uacha;      			
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The start time (4 days after start) for observations of the 3x3 fractions that quantify how well clocks are in sync. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		96, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		96, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
// 		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits_Input_S006eni  ,	// _Dur3tStopInSync - set to 120 to avoid dubious averaging
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits_Input_S006eni ,  							// ParameterIDCode_uoi32
		"Dur3tStopInSync",														// NameShortID_uacha 
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits ...: ", 	// LabelNiceList_uacha;      			
		"Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The stop time (5 days after start) for observations of the 3x3 fractions that quantify how well clocks are in sync. ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		120, 					// default 		ValueDefault_uof64
		-1, 					// invalid 		ValueInvalid_uof64
		-10, 					// missing 		ValueMissing_uof64
		120, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// MARK: CycleLength + Thresholds
	
 	
	// CycleLength_TimeUnits_Input_S006eni , 				 // _IntCycLenCalib  // _ExtCycLenCalib  //= 24 h  
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		CycleLength_TimeUnits_Input_S006eni ,  							// ParameterIDCode_uoi32
		"CycLenCalib",														// NameShortID_uacha 
		"CycleLengthCalibrationForComputingPhase_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"CycleLengthCalibrationForComputingPhase_TimeUnits .. : ", 	// LabelNiceList_uacha;      			
		"CycleLengthCalibrationForComputingPhase_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[hours]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"For circadian clocks this is simply the 24 h in each day. Is needed to specify the time of the day. While the code would allow this to be measured, this only introduces unnecessary noise.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		24, 					// limit-min    ValueValidMinimum_uof64
		24, 				// limit-max    ValueValidMaximum_uof64
		24, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		24, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
		// Threshold input parameters give
		//  - absolute values if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar <= 0
		//  - relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0
		// The external clock is the same for all molecules anyway => one universal set of parameters
		//	External_Threshold_MidLow_Input_S006eni ,    // _ExtThresLowIn	// = 25 %
		//	External_Threshold_MidHigh_Input_S006eni ,   // _ExtThresHiIn	// = 75 %
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		External_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"ExtThresLowIn",														// NameShortID_uacha 
		"External_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"External_Threshold_MidLow_Input .......................... : ", 	// LabelNiceList_uacha;      			
		"External_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[external variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e9, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		External_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"ExtThresHiIn",														// NameShortID_uacha 
		"External_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"External_Threshold_MidHigh_Input ......................... : ", 	// LabelNiceList_uacha;      			
		"External_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[external variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e9, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		75, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		75, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	// observations (just for a sanity check of the code)
	//	External_Threshold_MidLow_Used_S006eni ,   	// _ExtThresLowUsed
	//	External_Threshold_MidHigh_Used_S006eni ,	// _ExtThresHiUsed
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		External_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"ExtThresLowUsed",														// NameShortID_uacha 
		"External_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"External_Threshold_MidLow_Used .......................... : ", 	// LabelNiceList_uacha;      			
		"External_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Lower threshold  parameters actually used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e9, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		-1e300, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		-1e300, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		External_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"ExtThresHiUsed",														// NameShortID_uacha 
		"External_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"External_Threshold_MidHigh_Used ......................... : ", 	// LabelNiceList_uacha;      			
		"External_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Upper threshold  parameter actually used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		-1e9, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		1e300, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		1e300, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/// all internal clocks are different, so different thresholds are used for them with the species in their name.
	/// All thresholds should be estimated in test runs before the production runs.
	
	
	
	// MARK: Threshold management parameters for TOC1sum_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1sum_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1sum_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1sum_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1sum_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1sum_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1sum_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1sum_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1sum_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1sum_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1sum_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	// MARK: Threshold management parameters for LHYsum_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYsum_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYsum_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_LHYsum_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYsum_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYsum_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYsum_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYsum_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYsum_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYsum_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_LHYsum_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYsum_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYsum_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYsum_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYsum_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYsum_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	// MARK: Threshold management parameters for TOC1act_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1act_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1act_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_TOC1act_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1act_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1act_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1act_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1act_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1act_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1act_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_TOC1act_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1act_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1act_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1act_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1act_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1act_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	// MARK: Threshold management parameters for LHYnuc_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYnuc_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYnuc_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYnuc_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYnuc_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYnuc_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYnuc_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYnuc_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYnuc_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYnuc_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYnuc_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	// MARK: Threshold management parameters for TOC1rna_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1rna_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1rna_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1rna_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1rna_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1rna_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1rna_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1rna_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_TOC1rna_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2TOC1rna_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_TOC1rna_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	// MARK: Threshold management parameters for LHYrna_
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYrna_Internal_Threshold_MidLow_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYrna_IntThresLowIn",														// NameShortID_uacha 
		"Model_2_LHYrna_Internal_Threshold_MidLow_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYrna_Internal_Threshold_MidLow_Input .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYrna_Internal_Threshold_MidLow_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYrna_Internal_Threshold_MidHigh_Input_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYrna_IntThresHiIn",														// NameShortID_uacha 
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Input",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Input ... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Input", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[internal variable units OR percent]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold input parameters give (i) absolute values if HistoryDuration_2_InitialThresholdMeasurements_TimeUnits <= 0 OR (ii) relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYrna_Internal_Threshold_MidLow_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYrna_IntThresLowUsed",														// NameShortID_uacha 
		"Model_2_LHYrna_Internal_Threshold_MidLow_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYrna_Internal_Threshold_MidLow_Used ..... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYrna_Internal_Threshold_MidLow_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		25, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		25, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_LHYrna_Internal_Threshold_MidHigh_Used_S006eni ,  							// ParameterIDCode_uoi32
		"m2LHYrna_IntThresHiUsed",														// NameShortID_uacha 
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Used",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Used .... : ", 	// LabelNiceList_uacha;      			
		"Model_2_LHYrna_Internal_Threshold_MidHigh_Used", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[molecule count]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Threshold USED parameters give the absolute molecule counts acutally used in the simulation.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e9, 				// limit-max    ValueValidMaximum_uof64
		50, 					// default 		ValueDefault_uof64
		-1e100, 					// invalid 		ValueInvalid_uof64
		-1e300, 					// missing 		ValueMissing_uof64
		50, 					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		0, 					// min 			CurrentMinimum_uof64
		0 					// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	













/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  Separate General Parameters above from Modelspecific Parameters below ///////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	LastGeneralOutputParameterPlusOneOr_FirstSpecificModelParameterMinusOne_S006eni ,  					// ParameterIDCode_uoi32
	"SepGenFromSpecPar_OrShorter",								// NameShortID_uacha 
	"SeparateGeneralFromSpecificParameters",					// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"SeparateGeneralFromSpecificParameters .............. : ", 	// LabelNiceList_uacha;      			
	"SeparateGeneralFromSpecificParameters", 					// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Description_of_Dummy_Units_Much_Shorter_Than_55_letters", 	// Units_uacha (ascii only, 1 line, < 55 letters)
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
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	0, 					// limit-max    ValueValidMaximum_uof64
	0, 					// default 		ValueDefault_uof64
	0, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  Separate General Parameters above from Modelspecific Parameters below ///////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////








// MARK: Bio-PEPA model - initial concentrations



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The following parameters are the initial molecule counts for the Nov2009 Ostreococcus clock model of Carl Troein et al. 


{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_LightAccumulator_acc_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0acc",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_LightAccumulator_acc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_LightAccumulator_acc .. : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_LightAccumulator_acc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of light accumulator molecules in the system at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	0.99897249736755245, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses Acc = floor(0.99897249736755245*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.99897249736755245, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_TOC1_mRNA_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0TOC1_mRNA",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_TOC1_mRNA",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_TOC1_mRNA ............. : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_TOC1_mRNA", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of mRNA molecules of the TOC1 gene in the system at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	1.9315264449894309e-06, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Toc_mRNA) = floor(1.9315264449894309e-06*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	1.9315264449894309e-06, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_TOC1_inactive_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0TOC1_i",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_TOC1_inactive",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_TOC1_inactive ......... : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_TOC1_inactive", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of inactive TOC1 protein molecules in the system at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	0.34581773957827311, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Toc_1) = floor(0.34581773957827311*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.34581773957827311, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_TOC1_active_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0TOC1_a",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_TOC1_active_acc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_TOC1_active_acc ....... : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_TOC1_active_acc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of active TOC1 protein molecules in the system at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	0.47960829226604956, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Toc_2) = floor(0.47960829226604956*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.47960829226604956, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_CCA1_mRNA_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0CCA1_mRNA",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_CCA1_mRNA",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_CCA1_mRNA ............. : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_CCA1_mRNA", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of mRNA molecules of the CCA1 gene in the system at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	9.9999999999999995e-07, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Lhy_mRNA) = floor(9.9999999999999995e-07*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	9.9999999999999995e-07, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_CCA1_cytosolic_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0CCA1_c",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_CCA1_cytosolic",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_CCA1_cytosolic ......... : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_CCA1_cytosolic", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of CCA1 protein molecules in the cytosol at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	4.0361051173018776, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Lhy_c) = floor(4.0361051173018776*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	4.0361051173018776, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_InitialMoleculeCount_Species_CCA1_nuclear_S006eni ,  							// ParameterIDCode_uoi32
	"m2X0CCA1_n",														// NameShortID_uacha 
	"Model_2_InitialMoleculeCount_CCA1_nuclear",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_InitialMoleculeCount_CCA1_nuclear .......... : ", 	// LabelNiceList_uacha;      			
	"Model_2_InitialMoleculeCount_CCA1_nuclear", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary unit / omega]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of CCA1 protein molecules in the nucleous at the beginning of the simulation",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	6.7029410613103796e-06, 					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses (Lhy_n) = floor(6.7029410613103796e-06*omega); default omega = 50;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	6.7029410613103796e-06, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////














	// MARK: Bio-PEPA model input parameters 


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The following parameters are the kinetic parameters for the Nov2009 Ostreococcus clock model of Carl Troein et al. 





{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_General_mRNA_degradation_rate_modifier__d_mRNA_mod_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_mRNA_mod",														// NameShortID_uacha 
	"Model_2_Rate_General_mRNA_degradation_rate_modifier__d_mRNA_mod",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_General_mRNA_degradation_rate_modifier__d_mRNA_mod : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_General_mRNA_degradation_rate_modifier__d_mRNA_mod", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"This is a factor that can be used to modify mRNA degradation of ALL mRNA. If set to default = 1 then mRNA degradation is not modified. The factor needs to be positive (else the formalism is broken). Increases in degradation rate > 1; decreases in degradation rate < 1 (but >0) ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	1,					// default 		ValueDefault_uof64 //   //    m2d_mRNA_mod = 1
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	1, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////










{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_LightAccumulation__acc_rate_S006eni ,  							// ParameterIDCode_uoi32
	"m2acc_rate",														// NameShortID_uacha 
	"Model_2_Rate_LightAccumulation__acc_rate",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_LightAccumulation__acc_rate ........... : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_LightAccumulation__acc_rate", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[unknown units]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The basal rate of production and degradation of the light accumulator. Production is modulated by light.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e9, 				// limit-max    ValueValidMaximum_uof64
	0.085759993119922787,					// default 		ValueDefault_uof64  // Nov2009 Bio-PEPA model uses //    acc_rate = 0.085759993119922787,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.085759993119922787, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_HillKineticsExponent_CCA1_affects_TOC1_translation__h_toc_CCA1_S006eni ,  							// ParameterIDCode_uoi32
	"m2h_toc_CCA1",														// NameShortID_uacha 
	"Model_2_Rate_HillExp_CCA1_affects_TOC1_transl__h_toc_CCA1",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_HillExp_CCA1_affct_TOC1_transl__h_toc_CCA1: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_HillExp_CCA1_affects_TOC1_transl__h_toc_CCA1", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[effectively cooperating molecules?]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of CCA1 molecules that need to cooperate to block mRNA production for TOC1",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1, 					// limit-min    ValueValidMinimum_uof64
	100, 				// limit-max    ValueValidMaximum_uof64
	2.4786793492076216,					// default 		ValueDefault_uof64				//    h_toc_lhy = 2.4786793492076216,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	2.4786793492076216, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_HillKineticsBase__CCA1_affects_TOC1_translation__r_toc_CCA1_S006eni ,  							// ParameterIDCode_uoi32
	"m2r_toc_CCA1",														// NameShortID_uacha 
	"Model_2_Rate_HillBase_CCA1_affct_TOC1_transl__r_toc_CCA1",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_HillBase_CCA1_affct_TOC1_transl_r_toc_CCA1: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_HillBase_CCA1_affct_TOC1_transl__r_toc_CCA1", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Inhibition constant that governs the Hill dynamics of the CCA1 blocking production of TOC1 mRNA.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-50, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.80473130211377397,					// default 		ValueDefault_uof64		//    r_toc_lhy = 0.80473130211377397,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.80473130211377397, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_BaseTranscription__l_toc_S006eni ,  							// ParameterIDCode_uoi32
	"m2l_toc",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_BaseTranscription__l_toc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_BaseTranscription__l_toc ....(1/h) : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_BaseTranscription__l_toc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which TOC1 mRNA is produced "
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.0001028030683282734, 					// default 		ValueDefault_uof64    	//    l_toc = 0.0001028030683282734,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.0001028030683282734,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_LightAccuDependentTranscription__r_toc_acc_S006eni ,  							// ParameterIDCode_uoi32
	"m2r_toc_acc",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_LightAccuDependentTranscription__r_toc_acc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_LightAccuDepTranscript__r_toc_acc  : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_LightAccuDependentTranscription__r_toc_acc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The rate (perHour) at which mRNA is degraded ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.40030354494924164,					// default 		ValueDefault_uof64 //    r_toc_acc = 0.40030354494924164,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.40030354494924164, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_mRNA_degradation__d_mrna_toc_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_mrna_toc",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_mRNA_degradation__d_mrna_toc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_mRNA_degradation__d_mrna_toc  : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_mRNA_degradation__d_mrna_toc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.33395900070057227,					// default 		ValueDefault_uof64 //   //    d_mrna_toc = 0.33395900070057227, 
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.33395900070057227, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_mRNA_translation__t_toc_S006eni ,  							// ParameterIDCode_uoi32
	"m2t_toc",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_mRNA_translation__t_toc",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_mRNA_translation__t_toc  : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_mRNA_translation__t_toc", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.65069237578254624,					// default 		ValueDefault_uof64 //   //    //    t_toc = 0.65069237578254624,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.65069237578254624, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_activation_in_light__di_toc_12_l_S006eni ,  							// ParameterIDCode_uoi32
	"m2di_toc_12_l",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_activation_in_light__di_toc_12_l",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_activation_in_light__di_toc_12_l . : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_activation_in_light__di_toc_12_l", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.11696163098006726,					// default 		ValueDefault_uof64 //   //    //    //    di_toc_12_l = 0.11696163098006726,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.11696163098006726,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1_activation_in_dark__di_toc_12_d_S006eni ,  							// ParameterIDCode_uoi32
	"m2di_toc_12_d",														// NameShortID_uacha 
	"Model_2_Rate_TOC1_activation_in_dark__di_toc_12_d",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1_activation_in_dark__di_toc_12_d .. : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1_activation_in_dark__di_toc_12_d", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.34434576584349563,					// default 		ValueDefault_uof64 //   //    //    //    //    di_toc_12_d = 0.34434576584349563,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.34434576584349563,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1active_degradation_in_light_d_toc_2_l_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_toc_2_l",														// NameShortID_uacha 
	"Model_2_Rate_TOC1active_degradation_in_light_d_toc_2_l",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1active_degradation_in_light_d_toc_2_l ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1active_degradation_in_light_d_toc_2_l", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.53999998111757508,					// default 		ValueDefault_uof64 //   //    d_toc_2_l = 0.53999998111757508,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.53999998111757508,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_TOC1active_degradation_in_dark__d_toc_2_d_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_toc_2_d",														// NameShortID_uacha 
	"Model_2_Rate_TOC1active_degradation_in_dark__d_toc_2_d",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_TOC1active_degradation_in_dark__d_toc_2_d ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_TOC1active_degradation_in_dark__d_toc_2_d", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Need to do comment------ ",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.3587344573844497,					// default 		ValueDefault_uof64 //   //    d_toc_2_d = 0.3587344573844497,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.3587344573844497,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////








{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_HillKineticsExponent__TOC1_affects_CCA1_translation__h_CCA1_toc_S006eni ,  							// ParameterIDCode_uoi32
	"m2h_CCA1_toc",														// NameShortID_uacha 
	"Model_2_Rate_HillExp_TOC1_affects_CCA1_transl__h_toc_CCA1",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_HillExp_TOC1_affct_CCA1_transl__h_toc_CCA1: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_HillExp_TOC1_affects_CCA1_transl__h_toc_CCA1", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[effectively cooperating molecules?]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The number of TOC1 protein molecules that need to cooperate to block mRNA production for the gene CCA1",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1, 					// limit-min    ValueValidMinimum_uof64
	100, 				// limit-max    ValueValidMaximum_uof64
	2.4123768479176113,					// default 		ValueDefault_uof64				//    h_lhy_toc = 2.4123768479176113,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	2.4123768479176113, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_HillKineticsBase__TOC1_affects_CCA1_translation_in_light__r_CCA1_toc_2_l_S006eni ,  							// ParameterIDCode_uoi32
	"m2r_CCA1_toc_2_l",														// NameShortID_uacha 
	"Model2_HillBase_TOC1_affct_CCA1_trnsl_light_r_CCA1_toc_2_l",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model2_HillBs_TOC1_affct_CCA1_trnsl_light_r_CCA1_toc_2_l ", 	// LabelNiceList_uacha;      			
	"Model2_HillBase_TOC1_affct_CCA1_trnsl_light_r_CCA1_toc_2_l", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Inhibition constant that governs the Hill dynamics of the TOC1 that blocks the production of CCA1 mRNA in the light.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-50, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	3.3859126401378155,					// default 		ValueDefault_uof64		//   r_lhy_toc_2_l = 3.3859126401378155,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	3.3859126401378155, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_HillKineticsBase__TOC1_affects_CCA1_translation_in_light__r_CCA1_toc_2_d_S006eni ,  							// ParameterIDCode_uoi32
	"m2r_CCA1_toc_2_d",														// NameShortID_uacha 
	"Model2_HillBase_TOC1_affct_CCA1_trnsl_dark_r_CCA1_toc_2_d",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model2_HillBs_TOC1_affct_CCA1_trnsl_dark_r_CCA1_toc_2_d ", 	// LabelNiceList_uacha;      			
	"Model2_HillBase_TOC1_affct_CCA1_trnsl_dark_r_CCA1_toc_2_d", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Inhibition constant that governs the Hill dynamics of the TOC1 that blocks the production of CCA1 mRNA in the dark.",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-50, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	1.1074418532202324,					// default 		ValueDefault_uof64		//    r_lhy_toc_2_d = 1.1074418532202324,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	1.1074418532202324, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_CCA1_mRNA_degradation__d_mrna_CCA1_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_mrna_CCA1",														// NameShortID_uacha 
	"Model_2_Rate_CCA1_mRNA_degradation__d_mrna_CCA1",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_CCA1_mRNA_degradation__d_mrna_CCA1 ...... : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_CCA1_mRNA_degradation__d_mrna_CCA1", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which CCA1 mRNA is degraded "
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	1.9405472466939, 					// default 		ValueDefault_uof64    	//    d_mrna_lhy = 1.9405472466939;
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	1.9405472466939,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_CCA1_mRNA_translation__t_CCA1_S006eni ,  							// ParameterIDCode_uoi32
	"m2t_CCA1",														// NameShortID_uacha 
	"Model_2_Rate_CCA1_mRNA_translation__t_CCA1",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_CCA1_mRNA_translation__t_CCA1 ........... : ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_CCA1_mRNA_translation__t_CCA1", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which CCA1 mRNA is translated into the protein CCA1 in the cytosol."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	6.5204407183218498, 					// default 		ValueDefault_uof64    	//     t_lhy = 6.5204407183218498,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	6.5204407183218498,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_CCA1_transport_into_nucleus__di_CCA1_cn_S006eni ,  							// ParameterIDCode_uoi32
	"m2di_CCA1_cn",														// NameShortID_uacha 
	"Model_2_Rate_CCA1_transport_into_nucleus__di_CCA1_cn",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_CCA1_transport_into_nucleus__di_CCA1_cn ..: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_CCA1_transport_into_nucleus__di_CCA1_cn", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which CCA1 is transported from the cytosol into the nucleous."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	7.0630744698933485, 					// default 		ValueDefault_uof64    	//     di_lhy_cn = 7.0630744698933485,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	7.0630744698933485,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////







{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_CCA1_degradation_in_dark__d_CCA1_d_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_CCA1_d",														// NameShortID_uacha 
	"Model_2_Rate_CCA1_degradation_in_dark__d_CCA1_d",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_CCA1_degradation_in_dark__d_CCA1_d .......: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_CCA1_degradation_in_dark__d_CCA1_d", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which CCA1 is degraded in the dark."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.21098655584281875, 					// default 		ValueDefault_uof64    	//      d_lhy_d = 0.21098655584281875,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.21098655584281875,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_Rate_CCA1_degradation_in_light__d_CCA1_l_S006eni ,  							// ParameterIDCode_uoi32
	"m2d_CCA1_l",														// NameShortID_uacha 
	"Model_2_Rate_CCA1_degradation_in_light__d_CCA1_l",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_Rate_CCA1_degradation_in_light__d_CCA1_l .......: ", 	// LabelNiceList_uacha;      			
	"Model_2_Rate_CCA1_degradation_in_light__d_CCA1_l", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[arbitrary concentration/h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The base rate (perHour) at which CCA1 is degraded in the dark."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0.34866585983482207,					// default 		ValueDefault_uof64    	//      d_lhy_l = 0.34866585983482207,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	0.34866585983482207,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////







{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_DawnStart_HourOfDay__tdawn_S006eni ,  							// ParameterIDCode_uoi32
	"m2tdawn",														// NameShortID_uacha 
	"Model_2_DawnStart_HourOfDay__tdawn",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_DawnStart_HourOfDay__tdawn ..................: ", 	// LabelNiceList_uacha;      			
	"Model_2_DawnStart_HourOfDay__tdawn", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours of the day, when dawn happens (i.e. light is instantly switched on)."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	6,					// default 		ValueDefault_uof64    	//       tdawn = 6,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	6,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_DuskStart_HourOfDay__tdusk_S006eni ,  							// ParameterIDCode_uoi32
	"m2tdusk",														// NameShortID_uacha 
	"Model_2_DuskStart_HourOfDay__tdusk",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_DuskStart_HourOfDay__tdusk .............: ", 	// LabelNiceList_uacha;      			
	"Model_2_DuskStart_HourOfDay__tdusk", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours of the day, when dawn happens (i.e. light is instantly switched on)."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_InputCanChangeEvolution_eni ,							// AccessSecurityLevel_uoenu 
	EEfloat64_eni, 												// DataTypeID_uoenu;
	1e-10, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	1,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	-10, 					// missing 		ValueMissing_uof64
	18,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////






























////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////                                                            ////////////////////////
///////////////////       Below is the big clock observe parameter space       /////////////////////////
//////////////////                                                            //////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////


// MARK: Output parameters


	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: TOC1sum_ observations (= sum of TOC1_active + TOC1_inactive )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for TOC1sum_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1sum_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1sum_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_TOC1sum_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for TOC1sum_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1sum_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	

	
	
	
	
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: LHYsum_ observations (= sum of LHY nuclear + LHY cytosolic )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for LHYsum_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYsum_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYsum_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_LHYsum_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for LHYsum_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYsum_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: TOC1act_ observations (=  TOC1_active  )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for TOC1act_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1act_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1act_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_TOC1act_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for TOC1act_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1act_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: LHYnuc_ observations (= nuclear LHY )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for LHYnuc_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYnuc_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYnuc_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_LHYnuc_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for LHYnuc_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYnuc_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: TOC1rna_ observations (= mRNA of TOC1 )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for TOC1rna_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1rna_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_TOC1rna_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_TOC1rna_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for TOC1rna_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_TOC1rna_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////
	////////  // MARK: LHYrna_ observations (= mRNA of LHY  )
	////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Potential Fitness Correlates for LHYrna_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	// 		Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntLoExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntLow_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntLoExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntLow_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntLoExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntLow_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntMiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntMid_ExtLow ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntMiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntMid_ExtMid ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntMiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntMid_ExtHigh ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternLow_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntHiExtLo",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternLow",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntHigh_ExtLow ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternLow", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternMid_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntHiExtMi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternMid",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntHigh_ExtMid ..: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternMid", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternHigh_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_SumTIntHiExtHi",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternHigh",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_IntHigh_ExtHigh ...: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternHigh", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_TimeSpentInAll9States_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_SumTTotal",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_TimeSpentInAll9States",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYrna_SumTime_TimeSpentInAll9States : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_TimeSpentInAll9States", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_FracTSync",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_SumTime_FractTime_InSync : ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_PFC_FracTAnti",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InAntiSync",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PFC_LHYrna_SumTime_FractOfTime_InAntiSync .: ", 	// LabelNiceList_uacha;      			
		"Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InAntiSync", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours summed over the whole observational period, where the internal and external clocks in the given low/mid/high range."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	//Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres	
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni ,  	// ParameterIDCode_uoi32
		"m2_LHYrna_SumTerrStartStopThres",														// NameShortID_uacha 
		"Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits",		// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits .: ", // LabelNiceList_uacha; 
		"Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"This should be 0. If it is not, then it gives the sum of time intervals that satisfy the following conditions (i) Duration 3t starts or stops in them AND (ii) any threshold is crossed in that time (int or ext, low or high). "
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEfloat64_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	// Phase and other basic clock observations for LHYrna_
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 						Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntCycLenMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 			Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntCycLenMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntCycLenMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 					Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntCycLenMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntTimeMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 				Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntTimeMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntTimeMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntTimeMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"The time in hours in the cycle at which the given event happens."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	// 			Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntValMin",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the minimal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 				Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntValMax",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"Stats on the maximal values of these type of cycle. ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	// 					Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_IntCycAmpl",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"How much absolute difference is there between min and max?."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	// 	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_TDiffIntHiExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	 Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_TDiffIntHiExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	// 	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_TDiffIntLoExtMid2Hi",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	// 	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
		Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
		"m2_LHYrna_TDiffIntLoExtMid2Lo",														// NameShortID_uacha 
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits",									// NameLongID_uacha 
		// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits .: ", 	// LabelNiceList_uacha;      			
		"Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
		"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
		"What is the time difference between internal clock events and external clock events (see name for types of events) ."
		"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
		"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
		// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
		// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
		""\
		""	,														// HelpLongWithFAQ_uacha					
		"" ,  	// HelpPotentialUserErrors_uacha
		""\
		"" ,				// HelpAdvancedProgrammer_uacha
		"none" ,													// HelpBugsKnown_uacha "none" else description
		"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
		"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
		Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
		EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
		0, 					// limit-min    ValueValidMinimum_uof64
		1e10, 				// limit-max    ValueValidMaximum_uof64
		0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
		-1, 					// invalid 		ValueInvalid_uof64
		0, 					// missing 		ValueMissing_uof64
		0,					// Value  <========================================= HOT
		0, 					// count 		CurrentNumberOfObservations_uof64
		0, 					// sum 			CurrentSumOfObservations_uof64
		0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
		0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
		+1e300, 			// min 			CurrentMinimum_uof64
		-1e300				// max 			CurrentMaximum_uof64
	},  ////////////////////////////////////////////////////////////////////////////
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	











































































//////////////////////////////////////////////////////////////////////////////////////////////////////
// Phase and other basic clock observations for the external clock (= gives measurement accuracy)
//////////////////////////////////////////////////////////////////////////////////////////////////////

		// Observe the external clock
		
			// FirstMinimum = First time in cycle when the new minimum is reached
			// FirstMaximum = First time in cycle when the new maximum is reached
			// FirstMidToHigh = First time in cycle when the mid-to-high-threshold is transitioned
			// FirstMidToLow = First time in cycle when the mid-to-low-threshold is transitioned
				// Do not observe the following transitions, as they cannot be reliably identified with reasonable effort
				//  - crossing threshold Low->Mid  (cannot be distinguished from random noise around the Mid->Low  transition)
				//  - crossing threshold High->Low (cannot be distinguished from random noise around the Mid->High transition)





// 						Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _ExtCycLenMin
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtCycLenMin",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////



// 			Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _ExtCycLenMax
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtCycLenMax",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




// 					Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _ExtCycLenMid2Hi
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtCycLenMid2Hi",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




// 					Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _ExtCycLenMid2Lo
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtCycLenMid2Lo",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours that is needed to walk along a full cycle starting and ending at the specified point."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////

















// 			Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _ExtTimeMin
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtTimeMin",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours in the cycle at which the given event happens."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





// 				Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _ExtTimeMax
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtTimeMax",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours in the cycle at which the given event happens."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





// 			Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _ExtTimeMid2Hi // Hot output parameter
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtTimeMid2Hi",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours in the cycle at which the given event happens."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





// 					Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _ExtTimeMid2Lo
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtTimeMid2Lo",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"The time in hours in the cycle at which the given event happens."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////











// 			Model_2_ObserveCycles_External_EventValue_Minimum_Output_S006eni , 	// _ExtValMin
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventValue_Minimum_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtValMin",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventValue_Minimum",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventValue_Minimum .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventValue_Minimum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Stats on the minimal values of these type of cycle. ."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////



// 				Model_2_ObserveCycles_External_EventValue_Maximum_Output_S006eni , 	// _ExtValMax
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_EventValue_Maximum_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtValMax",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_EventValue_Maximum",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_EventValue_Maximum .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_EventValue_Maximum", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"Stats on the maximal values of these type of cycle. ."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////





// 					Model_2_ObserveCycles_External_Cycle_Amplitude_Output_S006eni ,    	// _ExtCycAmpl
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	Model_2_ObserveCycles_External_Cycle_Amplitude_Output_S006eni ,  							// ParameterIDCode_uoi32
	"m2_ExtCycAmpl",														// NameShortID_uacha 
	"Model_2_ObserveCycles_External_Cycle_Amplitude",									// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"Model_2_ObserveCycles_External_Cycle_Amplitude .: ", 	// LabelNiceList_uacha;      			
	"Model_2_ObserveCycles_External_Cycle_Amplitude", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"[h]", 	// Units_uacha (ascii only, 1 line, < 55 letters)
	"How much absolute difference is there between min and max?."
	"",	// Meaning_uacha Description for MultiRunAnalysis,1 line,any length
	"",  // HelpShort_uacha  QuickTip max 55 chars without repeating name(s)
	// The last space of the previous label must be here --+  	(i.e. = pos. 55 of string)
	// The next messages: Any length allowed. No newlines, except for new paragraphs, subheadings, enumerations (which use "-")
	""\
	""	,														// HelpLongWithFAQ_uacha					
	"" ,  	// HelpPotentialUserErrors_uacha
	""\
	"" ,				// HelpAdvancedProgrammer_uacha
	"none" ,													// HelpBugsKnown_uacha "none" else description
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Hot_OutputCanThreatenObservationIntegrity_eni ,							// AccessSecurityLevel_uoenu 
	EEDistributionNormalObserve_eni, 												// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	1e10, 				// limit-max    ValueValidMaximum_uof64
	0,					// default 		ValueDefault_uof64    	//       tdusk = 18,
	-1, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0,					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	+1e300, 			// min 			CurrentMinimum_uof64
	-1e300				// max 			CurrentMaximum_uof64
},  ////////////////////////////////////////////////////////////////////////////




































// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s).   
{	//  A new parameter ///////////////////////////////////////////////////////////////////////////////////
	LastSimulatorParameterPlusOne_S006eni ,  					// ParameterIDCode_uoi32
	"LastSimParP1_OrShorter",									// NameShortID_uacha 
	"LastSimulatorParameterPlusOne",							// NameLongID_uacha 
	// The last space of the next label must be here ------+  	(i.e. = pos. 55 of string)
	"DescriptionDummyParameter_exactly_55_letters ....... : ", 	// LabelNiceList_uacha;      			
	"Description_of_Dummy_AxisGUI_Shorter_Than_55_letters___", 	// LabelAxisGUI_uacha      (1 line, < 55 letters)
	"Description_of_Dummy_Units_Much_Shorter_Than_55_letters", 	// Units_uacha (ascii only, 1 line, < 55 letters)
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
	"none" ,													// AccuracyDependencies_uacha "none" or "unspecified" else description
	"",															// "", "all", or list ModelIDsThatThisParameterBelongsTo_uacha
	Cold_DummyParameter_eni ,									// AccessSecurityLevel_uoenu 
	Bool_eni, 													// DataTypeID_uoenu;
	0, 					// limit-min    ValueValidMinimum_uof64
	0, 					// limit-max    ValueValidMaximum_uof64
	0, 					// default 		ValueDefault_uof64
	0, 					// invalid 		ValueInvalid_uof64
	0, 					// missing 		ValueMissing_uof64
	0, 					// Value  <========================================= HOT
	0, 					// count 		CurrentNumberOfObservations_uof64
	0, 					// sum 			CurrentSumOfObservations_uof64
	0, 					// sumi 		CurrentSumOfInvertedObservations_uof64
	0, 					// ssq 			CurrentSumOfSquaredObservations_uof64
	1e300, 				// min 			CurrentMinimum_uof64
	-1e300 				// max 			CurrentMaximum_uof64
}  ////////////////////////////////////////////////////////////////////////////




	
	
	
}; // end of the huge parameter space definition array







#endif //AFX_S006SingleRunParameterSpace__H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_
