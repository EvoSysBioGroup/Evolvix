/////////////////////////////////////////////////////////////////
// file     EEParameterEnums.h
// purpose  basic defintions of global enumerations for all controller parameter spaces
//			- String space of EEControllerWorker
//			- 
//          
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe Apr 27, 2008 9:46:31 PM 
// modified lloewe Apr 30, 2008 9:46:31 PM 
// 
/////////////////////////////////////////////////////////////////


#if !defined(AFX_EEDEFINEEEParameterEnums_H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_)
#define AFX_EEDEFINEEEParameterEnums_H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_

 


///////////////////////////////////////////////////////////////////////////////
// 
// Declaration of general enumerations 
// 
// 


	
	// DATATYPES ///////////////////////////////////////////////////////////////
	// the following three enumerations describe the simple, complex and other
	// datatypes possible in the e-framework. 
	// They are used to apply the right constraints when interpreting parameters.
	
	typedef enum  {
		// is used in EEParameter, to apply the right constraints
			Bool_eni,							// boo
			Char_eni,							// cha
			CharUnsigned_eni,					// chu
			EEint8_eni,							// i8
			EEint8Unsigned_eni,					// u8
			EEint16_eni,						// i16
			EEint16Unsigned_eni,				// u16
			EEint32_eni,						// i32
			EEint32Unsigned_eni,				// u32
			EEint64Unsigned_eni,				// u64
			EEfloat32_eni,						// f32
			EEfloat64_eni,						// f64
			EEDate_eni,							// dat
			EEDistributionNormalObserve_eni , 	// gauo
			EEDistributionNormalInput_eni , 	// gaui
			EETimeseriesOfValues_eni,  			// tsv
			EETimeseriesOfDistributions_eni , 	// tsd
			EEHistogram_eni , 					// his
			EERegressionAnalysis_eni , 			// reg
			EEMultiRunResultsParameterAnalysis_eni , // mlt
			String_eni							// str
	} EEDataTypeID_enu ;
	



	// ACCESSLEVELS of parameters and commands
	// are used to apply the right constraints regarding security
	// to avoid erroneous results of evolution by bad interactive
	// commands during evolution. Constraints apply to set, not to print
	// (every parameter can be printed, since this can not cause problems)
	// They apply also to all commands that may change certain parameters
	

	typedef enum  {
		FirstAccessLevelIDMinusOne_eni,        		// Iterator start
		
			Hot_InternalNotVisibleToUser_eni,       // Internal use to compute simulation 
			Hot_SystemConfiguration_eni,     		// Configure RAM size etc... that affects ability to simulate
			Hot_OutputCanThreatenObservationIntegrity_eni, // Changes can introduce errors in output results 
			Hot_InputCanChangeEvolution_eni,	    // Changes can introduce errors in interpretation of what really happened (affects input parameters)
		
		Hot_AccessLevelIDsAreSmaller_eni,       	// Easily seperate hot and "cold" Levels
		
			Cold_ChangesOutputFormat_eni,	        // More or less results are reported in different formats
			Cold_InformesAboutProgress_eni,	        // This parmameter conveys information on progress of the simulation
			Cold_InformesAboutStateOfSimulator_eni, // Any other information (e.g. RAM left, running time etc.)
			Cold_GUI_Eyecandy_eni,					// Any GUI configuration parameter that does not affect any science
			Cold_DummyParameter_eni	,				// This parameter merely structures parameter space

		LastAccessLevelIDPlusOne_eni			  	// Iterator end
	} EEAccessLevelID_enu;

			

	
	
	// CERTAINTY LEVEL
	// simple indicator on probability that something happens (wait-for-user, HD, ...)
	typedef enum  {
			                                          // interpretation
			                                          
			P0_NeverHappens_eni,                  // Iterator start = event can be excluded
			
				P01_IsVeryImprobable_eni,                  // = less than ca. 1 %
				P25_IsImprobable_eni,                      // = less than ca. 25 %
				P50_CanHappen_eni,                         // =  ca. 25 % - 75%
				P75_IsProbable_eni,                        // = more than ca. 75 %
				P99_IsVeryProbable_eni,                    // = more than ca. 99 %

			P1_AlwaysHappens_eni			            // Iterator end = event is absolutely shure
			
	} EECertaintyLevel_enu;


	
	
	
	
	
	
	
	

///////////////////////////////////////////////////////////////////////////////
// enum for indexing of EEControllerWorkerStringParameter (needed for reading results)
// 
// 
	
	// CodeID_uoi32 list of the string parameter space defined by EEControllerWorker
	// Initialization of the corresponding vector in 
	// EEControllerWorker.ParameterListInitializeDefaults_str()
	// while reading from the config file.
	// The list of string parameterIDs is used to generate TabResults; 

	
	typedef enum  {
	
	
		// leave this here! This dummy parameter is needed to
		// make simple iterators over StringParametersVector!
		FirstEEControllerWorkerStringParameterMinusOne_eni , 
			
			ProjectID_EvoHo_SimulatorSpecific_EEWork_eni,
			
			
			
//			
//			
//			// rest needs cleaning up...
//			SimulatorID_eni , 
//			ReleaseID_eni , 
//			TargetID_eni , 
//			ResultComputationEraID_eni , 
//			ProjectID_eni , 
//			
//			// TODO adjust the following..... 
//						
//			// make shure the following are free of tabs entered by user
//			enuS005strGroupName ,
//			enuS005strPersonalName ,
//			enuS005strGroupPIN ,
//			enuS005strPersonalPIN ,
//			enuS005strWebsite ,
//			enuS005strNation ,
//			enuS005strAnsiCPU ,
//			enuS005strAnsiOS ,
//			enuS005strCustomHardwareDescription ,
//			
//			// include in TabResults just for curiosity
//			enuS005f64ParticipantsMachineCPUTimeInDays ,
//			enuS005f64ParticipantsMachineWorkInGigaIndividuals ,
//			enuS005f64ParticipantsMachineSingleRunID ,
//	
	
		// leave this here! This dummy parameter is needed to
		// make simple iterators over StringParametersVector!
		LastEEControllerWorkerStringParameterPlusOne_eni
	
		
			
	}  EEControllerWorkerStringParameterID_enu;
	




	
	





















// VERBOSITYLEVELS
// how many messages shall the user get via console and/or logfile?
typedef enum  {
	
	
//	TODO adjust the following names to final naming scheme  
	
	
		EEeniLowestVerbosityLevelIDMinusOne,    // Iterator start
		
			EEeniSayNothing,		             // no information is printed
		
			EEeniPrio0,               // as little as possible information is printed 
			EEeniPrio1,               // hottest information is printed
			EEeniPrio2,               // important information is printed
			EEeniPrio3,               // interesting information is printed
			EEeniPrio4,               // more interesting information is printed
			EEeniPrio5,               // still more interesting information is printed
					
		norm,          // i.e. default = short for EEeniStandardverbositylevel
		               // *ALL* interesting information is printed
		
			EEeniDebugPrio1,               // hottest debugging information is printed
			EEeniDebugPrio2,               // important debugging information is printed
			EEeniDebugPrio3,               // interesting debugging information is printed
			EEeniDebugPrio4,               // more interesting debugging information is printed
			EEeniDebugPrio5,               // still more interesting debugging information is printed
			
			EEeniSayEverything,		         // all debugging etc. information is printed

		EEeniHighestVerbosityLevelIDPlusOne			// Iterator end
} EEVerbosityLevelID_enu;




// NUMERICAL QUALITY CONTROL
// simple general indicator on integrity of calculated results
typedef enum  {
	
	//	TODO adjust the following names to final naming scheme  
		
		EEeniBestNumericalQualityIDMinusOne,     // Iterator start
		
		                                          // char abbreviations
			EEeniTopOKValue,                        // = "t"
			EEeniGuesstimate,                       // = "g"  // facilitate intelligent guesses
			EEeniTrueValueIsLarger,                 // = "l"
			EEeniTrueValueIsSmaller,                // = "s"
			EEeniRoundingProblemOccurred,           // = "r"
			EEeniInfinityPositive,                  // = "i"
			EEeniInfinityNegative,                  // = "j"		
			EEeniZeroDivisionOccurred,              // = "z"
			EEeniBadValue,                          // = "b"  // for any reason
			EEeniNoValue,                           // = "n"

		EEeniWorstNumericalQualityIDPlusOne			  // Iterator end
} EENumericalQualityID_enu;


// simple specific indicator for rounding error integrity of EEGaussSimple results
// the higher the number the worse the error
// epsilon stands for the numerical accuracy of EEfloat64
//      
//      Why should this work?
//      
//      example: if small numbers are added to a sum that is too large, then
//      the sum will no longer increase, if the small numbers are smaller than
//      the smallest fraction representable by the sum variable (= epsilon) 
//      
//      Such rounding errors can be detected when analyzing the distribution:
//      in such a situation the sum would no longer increase, where as the number
//      of observations would (at least as long as less than ca. 5 PetaObservations 
//      are made).
//      
//      ==> if the current mean is computed, it will be smaller than the true
//      ==> if then the (bad) mean / sum  comes close to epsilon, then it should 
//          do so faster than if it where the true mean.
//      
//      Such categorial information can be easily supplemented by computation of 
//         RoundingErrorEstimatorWorst = epsilon / (SquaredMin / SumOfSquared);
//      This is the most sensitive point in the standard analysis. This estimator
//      gives something << 1 if accuracy is OK. Otherwise values rise above 0.1
//      
typedef enum  {
	
	//	TODO adjust the following names to final naming scheme  
		
		EEeniNoGaussSimpleRoundingErrorIDMinusOne = -1,         // Iterator start
		
		                                       // definition in EEGaussSimple - terms:
			EEeniGaussSimpleOK = 0,                  // = SquaredMin/SumOfSquared > 10 epsilon
			EEeniGaussSimpleStdDevHasSmallError = 1, // = SquaredMin/SumOfSquared < 10 epsilon
			EEeniGaussSimpleStdDevHasLargeError = 2, // = SquaredMean/SumOfSquared < 10 epsilon
			EEeniGaussSimpleMeanHasSmallError = 3,   // = Min/Sum > 10 epsilon
			EEeniGaussSimpleMeanHasLargeError = 4,   // = Mean/Sum > 10 epsilon
			EEeniGaussSimpleMeanIsCompletelyBad = 5, // = Mean/Sum > 1 epsilon


		EEeniWorstGaussSimpleRoundingErrorIDPlusOne	= 6 		  // Iterator end
} EEGaussSimpleRoundingErrorNumericalQualityID_enu;



// TODO make an array of EEModelDefs some time to allow iteration over all the models of a simulator.
		// Include: ModelID, ModelNameShort, ModelNameLong, ModelDescription, 
						


// TODO reconcile these comments ...

// This approach is the current one:

// ID code of the sub-parameter space that this parameter belongs to
// "all"	= this parameter belongs to all models => always read and written
// "1 4 3 sle bo" this parameter belongs to the models 1,4,3, sel and bo, but not to other models
// The model identifiers are treated as text and are expected to be unique (chek that in a potential EEModelSpaceOverview array)
// It does not matter, if model names repeat each other here and one can always enter "all" in addition to make something global
// This code merely determines which parameters are shown, when condensed output is produced.
// ALL parameters are visible to the code ALL the time and ALL can be read in from file, even if not needed.
// ==> All parameter names and IDs MUST be simulator-unique ! ***********************
// ==> No 2 models can have parameters with different meaning, but same IDs ! *******
// EEchar*     ParameterSpaceIDCode_uacha;           // denotes the sub-parameter space that this parameter belongs to

							// The apporach below is superseeded now.

							// ParameterSpace_IDs //////////////////////////////////////////////////////
							// Each parameter gets a model ID, which is specific to a model INSIDE of the simulator.
							// Some simulators have only 1 model, while others have many.
							// All simulators have input and output parameters that are model independent and 
							// that need not be redefined for every model. 
							// ParameterSpace_IDs for general parameters of a simulator have IDs < 0 and the 
							//          enums are defined here.
							// ParameterSpace_IDs for models specific parameters have IDs > 0 and need to be 
							//          defined in an untyped enum in that simulators code.
							// ParameterSpace_ID == 0 is reserved for dummy parameters that act as separators in parameter space. 
							// 
							// Rules about ParameterSpace_IDs and ParameterSpace organization:
							//  - ParameterSpace_IDs can have any value as long as the requrements above are satisfied.
							//    For example they need not to enumerate models consecutively
							//    (after defining ParameterSpace_IDs 1, ParameterSpace_IDs 200 could follow).
							//  - When organizing parameter space, make sure that ParameterSpace_IDs follow one after another in the big array.
							//    This allows for parameter space iterators to allow simple construction of a list.
								//typedef enum  {
								//	FirstMParameterSpaceIDCodeGeneralMinusOne_eni = -1000,       	// Iterator start
								//	
								//	ParameterSpaceID_GeneralGlobalComputingParameter_eni = -500,	// global computing book keeping 
								//	ParameterSpaceID_GeneralErrorParameter_eni = -400,       		// general simulation error handling 
								//	ParameterSpaceID_GeneralInputParameter_eni = -300,       		// input parameters universal to all other models 
								//	ParameterSpaceID_GeneralOutputParameter_eni = -200,       		// output parameters universal to all other models 
								//	ParameterSpaceID_Default_ThisSimulatorHasOnlyOneModel_eni = -1,	// the distinction above is not made, as this simulator has only one model 
								//	ParameterSpaceID_DummyToDenoteParametersThatSeparateSubParameterspaces_eni = 0,  // These parameters help structuring parameter space 
								//	ParameterSpaceID_DummyThatStandsForTheFirstSpecificModel_eni = 1,			  	 // Iterator end
								//	
								//	LastParameterSpaceIDCodeGeneralPlusOne_eni = 1			  		// Iterator end
								//} ;  // ParameterSpaceIDCode_enu   
							// do not make this a type, as it needs to be mixed with simulator specific ModelIDCodes in the final array def.
							// Final array definition in EEParameterSingle:   EEint32     ModelIDCode_uoi32;        





#endif // !defined(AFX_EEDEFINEEEParameterEnums_H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_)
