/////////////////////////////////////////////////////////////////
// file     S006ParameterEnums.h
// purpose  List all enums of all Parameters of all models in one big enum collection.
//          
// 			All these model specific parameter spaces have their own begin-end elements.
// 			Use a EESingleRun specific function to return the appropriate begin-end indices
// 			for each of these (sub) parameter spaces. 
//          
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe May 1, 2008 3:29:10 PM 
// modified lloewe May 7, 2008 3:29:10 PM 
// 
/////////////////////////////////////////////////////////////////



#if !defined(AFX_S006PARAMETERENUMS_H__H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_)
#define AFX_S006PARAMETERENUMS_H__H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_




// The following list of simulator specific parameterIDs
// needs to be in the same order as the array defined in S000SingleRunParameterSpace.h
// else access in the code will be wrong.


typedef enum  {

//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
FirstSimulatorParameterMinusOne_S006eni,
//  
//	ParameterSpaceID_GeneralGlobalComputingParameter_eni  			// global computing book keeping 
//  
//
//		GC_CPUtimeInCurrentSingleRun_Seconds_S006eni,
//		GC_RAMconsumedInCurrentSingleRun_Bytes_S006eni,
//		GC_DISKconsumedInCurrentSingleRun_Bytes_S006eni,
//		GC_NETtrafficGeneratedByCurrentSingleRun_BytePerDay_S006eni,
//		
//		GC_FLOPS_PerformanceTestWheatstone_S006eni,
//		
//		GC_FLOPs_Predicted_TotalForThisSingleRun_S006eni,
//		GC_FLOPs_Observed_InThisSingleRun_S006eni,
//		
//		GC_PredictedEvolveBlocks_TotalForThisSingleRun_S006eni,
//		GC_CompletedEvolveBlocks_InThisSingleRun_S006eni,
//		GC_CPUtimeInLastEvolveBlock_Seconds_S006eni,
//
//		GC_SimulationStart_DaySince2000Jan1_S006eni,
//		GC_SimulationStart_SecondOfDay_S006eni,
//		GC_SimulationCumulativeWaitingTimeDuringInterrupts_Seconds_S006eni,
//		GC_SimulationBruttoTaskCompletionTimeStartToFinish_Seconds_S006eni,  // should be CPU-time + Waiting-time
//		GC_SimulationLastInterruptStart_DaySince2000Jan1_S006eni,			 // store End-date, if task is completed
//		GC_SimulationLastInterruptStart_SecondOfDay_S006eni,				 // store End-date, if task is completed

		
																			
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
		// LastGlobalComputingParameterPlusOneOr_FirstErrorParameterMinusOne_S006eni,
//
//	ParameterSpaceID_GeneralErrorParameter_eni 	  					// general simulation error handling 
//  


//		ERR_ErrorsDuringThisSingleRun_S006eni,								// affects the scientific integrity - make EEControler record the strings
//		ERR_NumberOfRestartsFromCheckpointFile_ForThisSingleRun_S006eni	,	// know the risks
		// ERR_ResultsIntegrityHashNumber32bit_S006eni						//  - move to EEControler ?
		// ERR_WarningsDuringThisSingleRun_S006eni							// NEEDED? // affects only smoothness of computing
		


		
		
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
		// LastErrorParameterPlusOneOr_FirstGeneralInputParameterMinusOne_S006eni,
//
//	ParameterSpaceID_GeneralInputParameter_eni 			      		// input parameters universal to all other models 
//

	VerbosityLevel_S006eni_i32,

	WorkUnitProjectID_S006eni_i32,


	SeedForRandomNumberGenerator_S006eni_i32,			 // main seconds counter (if this is 0, then draw new seed from time()
	SeedForRandomNumberGeneratorSubSec_S006eni_i32,		// additional subseconds counter to help randomise fractions of seconds
	
	Workunit_FirstRun_SeedForRandomNumberGenerator_S006eni_i32,			 // seed that starts the DME bootstrap chain for producing input parameters
	Workunit_NumberOfRun_ForComparingRNGSeeds_S006eni_i32,			 // the number of the current run in the DME bootstrap chain (to help see whether input parameters are from the same chain)
	Workunit_RandomNumberVariateDME_LowLevel_s_S006eni,		// the actual s drawn from the specified DME for this run
	Workunit_RandomNumberVariateDME_AffectedParameterNumber_S006eni,		// the low level input parameter that was changed by a factor of (1 + s)

	SimulationPlanEndTime_S006eni,

	
	Simulation_Measured_CPUTime_sec_S006eni,		// seconds it took this simulation to compute in microsec resolution
	Simulation_Measured_RAMTimeCourse_Bytes_S006eni, // is a good indicator of overall RAM needs of the simulation (this can grow infinitely)
	Simulation_Measured_TimePointsComputed_FromStart2Finish_Count_S006eni, // how many stops are computed by StochKit

	
	SimulationActualEndTime_S006eni,  // when did stochkit actually stop
	Simulation_DurationOfLastTimeStep_AsProposedByStochKit_S006eni, // What was the last update by StochKit? 
	Simulation_DurationOfNextTimeStep_AsProposedByStochKit_S006eni, // What whould stochkit have done next? 
	
	
																			//SimulationPlanEndOscillationsObserved_S006eni,
		
		SizeOfSystem_Omega_S006eni  ,
		
		
		
														//Hack
														Hack_Copy_of_Key_Output_S006eni , 
																			



		// Input parameters that are needed for the cycles observations /////////////////////////////////////////////////////////////

		// History of calibration + measurement is the same for all molecules anyway => one universal set of parameters
		Duration_1_InitialBurnIn_TimeUnits_Input_S006eni ,  							// _Dur1BurnIn
		Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_Input_S006eni , 			// _Dur2Thres
	
		Duration_3_MeasureEventsOfCycle_BurnIn_CycleCounts_Input_S006eni , 	// _Dur3BurnInCycl  Code requires >=2
		Duration_3_MeasureEventsOfCycle_Observe_CycleCounts_Input_S006eni ,	// _Dur3ObsCycl - set to 1 to avoid dubious averaging
	
		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Start_TimeUnits_Input_S006eni  ,   // _Dur3tStartInSync - set to 24h to avoid dubious averaging
		Duration_3t_MeasureFractionOfTimeCyclesAreInSync_Stop_TimeUnits_Input_S006eni  ,	// _Dur3tStopInSync - set to 24 to avoid dubious averaging
	

	
	
	// Cycle length input parameters (needed for computing phase, i.e. time of the day for an event). 
	// Their values have to be absolute values in [TimeUnits]. 
	// If calibrations are needed here, use another EEObserveCyclesInternExtern to measure this earlier.
	CycleLength_TimeUnits_Input_S006eni , 				 // _IntCycLenCalib  // _ExtCycLenCalib  //= 24 h  
	
	
	
	// external thresholds:
	
		// Threshold input parameters give
		//  - absolute values if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar <= 0
		//  - relative percentages (min = 0%, max = 100%) if Duration_2_InitialThresholdAutoCalibrateRough_TimeUnits_vpPar > 0
		// The external clock is the same for all molecules anyway => one universal set of parameters
		External_Threshold_MidLow_Input_S006eni ,    // _ExtThresLowIn	// = 25 %
		External_Threshold_MidHigh_Input_S006eni ,   // _ExtThresHiIn	// = 75 %
		
	
		// observations (just for a sanity check of the code)
		External_Threshold_MidLow_Used_S006eni ,   	// _ExtThresLowUsed
		External_Threshold_MidHigh_Used_S006eni ,	// _ExtThresHiUsed
	
	
	// all internal thresholds are specialised for each oscillating molecule they observe in production runs which use absolute molecule counts
	// for quick and dirty calibration runs they can be set to percentages to help find good estimates quickly
	
	Model_2_TOC1sum_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2TOC1sum_IntThresLowIn
	Model_2_TOC1sum_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2TOC1sum_IntThresHiIn
	Model_2_TOC1sum_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2TOC1sum_IntThresLowUsed
	Model_2_TOC1sum_Internal_Threshold_MidHigh_Used_S006eni  ,  	// _m2TOC1sum_IntThresHiUsed
	
	Model_2_LHYsum_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2LHYsum_IntThresLowIn
	Model_2_LHYsum_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2LHYsum_IntThresHiIn
	Model_2_LHYsum_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2LHYsum_IntThresLowUsed
	Model_2_LHYsum_Internal_Threshold_MidHigh_Used_S006eni  ,  	// _m2LHYsum_IntThresHiUsed
	
	Model_2_TOC1act_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2TOC1act_IntThresLowIn
	Model_2_TOC1act_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2TOC1act_IntThresHiIn
	Model_2_TOC1act_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2TOC1act_IntThresLowUsed
	Model_2_TOC1act_Internal_Threshold_MidHigh_Used_S006eni  ,  	// _m2TOC1act_IntThresHiUsed
	
	Model_2_LHYnuc_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2LHYnuc_IntThresLowIn
	Model_2_LHYnuc_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2LHYnuc_IntThresHiIn
	Model_2_LHYnuc_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2LHYnuc_IntThresLowUsed
	Model_2_LHYnuc_Internal_Threshold_MidHigh_Used_S006eni  ,  	// _m2LHYnuc_IntThresHiUsed
	
	Model_2_TOC1rna_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2TOC1rna_IntThresLowIn
	Model_2_TOC1rna_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2TOC1rna_IntThresHiIn
	Model_2_TOC1rna_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2TOC1rna_IntThresLowUsed
	Model_2_TOC1rna_Internal_Threshold_MidHigh_Used_S006eni  ,  	// _m2TOC1rna_IntThresHiUsed
	
	Model_2_LHYrna_Internal_Threshold_MidLow_Input_S006eni  ,		// _m2LHYrna_IntThresLowIn
	Model_2_LHYrna_Internal_Threshold_MidHigh_Input_S006eni ,		// _m2LHYrna_IntThresHiIn
	Model_2_LHYrna_Internal_Threshold_MidLow_Used_S006eni  ,		// _m2LHYrna_IntThresLowUsed
	Model_2_LHYrna_Internal_Threshold_MidHigh_Used_S006eni  ,		// _m2LHYrna_IntThresHiUsed
	
	
	
		

		
		
		
		
																	
																	

//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
		// LastGeneralInputParameterPlusOneOr_FirstGeneralOutputParameterMinusOne_S006eni,
//
//	ParameterSpaceID_GeneralOutputParameter_eni 			      		// output parameters universal to all other models 
//



//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Leave the dummy parameters in place! They are needed to make simple iterators over (sub) parameter space(s). 
LastGeneralOutputParameterPlusOneOr_FirstSpecificModelParameterMinusOne_S006eni,
//
//	ParameterSpaceID_DummyThatStandsForTheFirstSpecificModel_eni 		// after this one starts the list of specific models  
//																		// use simulator specific enums to distinguish these.

		
		Model_2_InitialMoleculeCount_Species_LightAccumulator_acc_S006eni	,
		Model_2_InitialMoleculeCount_Species_TOC1_mRNA_S006eni				,	
		Model_2_InitialMoleculeCount_Species_TOC1_inactive_S006eni			,
		Model_2_InitialMoleculeCount_Species_TOC1_active_S006eni			,
		Model_2_InitialMoleculeCount_Species_CCA1_mRNA_S006eni				,
		Model_2_InitialMoleculeCount_Species_CCA1_cytosolic_S006eni			,
		Model_2_InitialMoleculeCount_Species_CCA1_nuclear_S006eni			,


		Model_2_Rate_General_mRNA_degradation_rate_modifier__d_mRNA_mod_S006eni	,				//    d_mRNA_mod = 1, 

	
		Model_2_Rate_LightAccumulation__acc_rate_S006eni	, 					//    acc_rate = 0.085759993119922787,

		Model_2_Rate_HillKineticsExponent_CCA1_affects_TOC1_translation__h_toc_CCA1_S006eni,	//    h_toc_lhy = 2.4786793492076216,
		Model_2_Rate_HillKineticsBase__CCA1_affects_TOC1_translation__r_toc_CCA1_S006eni,		//    r_toc_lhy = 0.80473130211377397,

		Model_2_Rate_TOC1_BaseTranscription__l_toc_S006eni	,					//    l_toc = 0.0001028030683282734,
		Model_2_Rate_TOC1_LightAccuDependentTranscription__r_toc_acc_S006eni,	//    r_toc_acc = 0.40030354494924164,
		
		Model_2_Rate_TOC1_mRNA_degradation__d_mrna_toc_S006eni	,				//    d_mrna_toc = 0.33395900070057227, 
		Model_2_Rate_TOC1_mRNA_translation__t_toc_S006eni	,					//    t_toc = 0.65069237578254624,
		
		Model_2_Rate_TOC1_activation_in_light__di_toc_12_l_S006eni	,			//    di_toc_12_l = 0.11696163098006726,
		Model_2_Rate_TOC1_activation_in_dark__di_toc_12_d_S006eni	,			//    di_toc_12_d = 0.34434576584349563,
		
		Model_2_Rate_TOC1active_degradation_in_light_d_toc_2_l_S006eni	,		//    d_toc_2_l = 0.53999998111757508,
		Model_2_Rate_TOC1active_degradation_in_dark__d_toc_2_d_S006eni	,		//    d_toc_2_d = 0.3587344573844497,
		 
		Model_2_Rate_HillKineticsExponent__TOC1_affects_CCA1_translation__h_CCA1_toc_S006eni	,		  //  h_lhy_toc = 2.4123768479176113,
		Model_2_Rate_HillKineticsBase__TOC1_affects_CCA1_translation_in_light__r_CCA1_toc_2_l_S006eni ,//   r_lhy_toc_2_l = 3.3859126401378155,
		Model_2_Rate_HillKineticsBase__TOC1_affects_CCA1_translation_in_light__r_CCA1_toc_2_d_S006eni	,//    r_lhy_toc_2_d = 1.1074418532202324,
		
		Model_2_Rate_CCA1_mRNA_degradation__d_mrna_CCA1_S006eni  ,				//    d_mrna_lhy = 1.9405472466939;
		Model_2_Rate_CCA1_mRNA_translation__t_CCA1_S006eni		,				//    t_lhy = 6.5204407183218498,
		
		Model_2_Rate_CCA1_transport_into_nucleus__di_CCA1_cn_S006eni	,			//    di_lhy_cn = 7.0630744698933485,
		
		Model_2_Rate_CCA1_degradation_in_dark__d_CCA1_d_S006eni		,			//    d_lhy_d = 0.21098655584281875,
		Model_2_Rate_CCA1_degradation_in_light__d_CCA1_l_S006eni		,			//    d_lhy_l = 0.34866585983482207,
		
		Model_2_DawnStart_HourOfDay__tdawn_S006eni		,					//    tdawn = 6,
		Model_2_DuskStart_HourOfDay__tdusk_S006eni		,					//    tdusk = 18,
//		Model_2_Rate_SizeOfSystemInMolecules__omega_S006eni	,					//    omega = 50;
		
		



		//////////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////////////////////////////////
		////
		//// Above are input parameters, Below are output parameters
		////
		//////////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////////////////////////////////
 


		
	
	// MARK: Potential Fitness Correlates for TOC1sum_
	Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_TOC1sum_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_TOC1sum_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_TOC1sum_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_TOC1sum_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_TOC1sum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_TOC1sum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_TOC1sum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_TOC1sum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_TOC1sum_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_TOC1sum_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_TOC1sum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	

	
	
	// MARK: Potential Fitness Correlates for LHYsum_
	Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_LHYsum_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_LHYsum_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_LHYsum_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_LHYsum_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_LHYsum_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_LHYsum_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_LHYsum_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_LHYsum_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_LHYsum_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_LHYsum_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_LHYsum_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_LHYsum_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	
	
	// MARK: Potential Fitness Correlates for TOC1act_
	Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_TOC1act_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_TOC1act_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_TOC1act_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_TOC1act_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_TOC1act_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_TOC1act_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_TOC1act_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_TOC1act_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_TOC1act_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_TOC1act_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_TOC1act_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_TOC1act_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	
	
	// MARK: Potential Fitness Correlates for LHYnuc_
	Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_LHYnuc_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_LHYnuc_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_LHYnuc_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_LHYnuc_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_LHYnuc_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_LHYnuc_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_LHYnuc_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_LHYnuc_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_LHYnuc_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_LHYnuc_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_LHYnuc_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	
	
	// MARK: Potential Fitness Correlates for TOC1rna_
	Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_TOC1rna_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_TOC1rna_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_TOC1rna_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_TOC1rna_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_TOC1rna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_TOC1rna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_TOC1rna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_TOC1rna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_TOC1rna_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_TOC1rna_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_TOC1rna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	
	
	// MARK: Potential Fitness Correlates for LHYrna_
	Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternLow_Output_S006eni ,    	// _SumTIntLoExtLo
	Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternMid_Output_S006eni ,   	// _SumTIntLoExtMi
	Model_2_PotFitCorr_LHYrna_SumTime_InternLow_ExternHigh_Output_S006eni ,    	// _SumTIntLoExtHi
	
	Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternLow_Output_S006eni ,    	// _SumTIntMiExtLo
	Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternMid_Output_S006eni ,    	// _SumTIntMiExtMi
	Model_2_PotFitCorr_LHYrna_SumTime_InternMid_ExternHigh_Output_S006eni ,    	// _SumTIntMiExtHi
	
	Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternLow_Output_S006eni ,    	// _SumTIntHiExtLo
	Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternMid_Output_S006eni ,    	// _SumTIntHiExtMi
	Model_2_PotFitCorr_LHYrna_SumTime_InternHigh_ExternHigh_Output_S006eni ,    // _SumTIntHiExtHi
	
	Model_2_PotFitCorr_LHYrna_SumTime_TimeSpentInAll9States_Output_S006eni ,    // _SumTTotal  // needed in case simulations are stopped early etc.
	
	Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InSync_Output_S006eni , 	// _FracTSync  // = (_SumTIntLoExtLo + _SumTIntHiExtHi) / _SumTTotal
	Model_2_PotFitCorr_LHYrna_SumTime_FractionOfTime_InAntiSync_Output_S006eni ,// _FracTAnti  // = (_SumTIntLoExtHi + _SumTIntHiExtLo) / _SumTTotal
	Model_2_PotFitCorr_LHYrna_RoundingErrorMax_FromThresholdCrossingWhileStartStop_of_Duration_3t_MeasureFractionOfTimeCyclesAreInSync_TimeUnits_Output_S006eni, // _SumTerrStartStopThres
	
	// measures of oscillation 
	Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 	// _IntCycLenMin
	Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 	// _IntCycLenMax
	Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , // _IntCycLenMid2Hi
	Model_2_ObserveCycles_LHYrna_Internal_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _IntCycLenMid2Lo
	
	Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni , // _IntTimeMin
	Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni , // _IntTimeMax
	Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni,// _IntTimeMid2Hi // Hot output parameter
	Model_2_ObserveCycles_LHYrna_Internal_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni, // _IntTimeMid2Lo
	
	Model_2_ObserveCycles_LHYrna_Internal_EventValue_Minimum_Output_S006eni , 	// _IntValMin
	Model_2_ObserveCycles_LHYrna_Internal_EventValue_Maximum_Output_S006eni , 	// _IntValMax
	Model_2_ObserveCycles_LHYrna_Internal_Cycle_Amplitude_Output_S006eni ,    	// _IntCycAmpl
	
	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2High_TimeUnits_Output_S006eni,// _TDiffIntHiExtMid2Hi
	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2High_LastExternMid2Low_TimeUnits_Output_S006eni, //  _TDiffIntHiExtMid2Lo
	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2High_TimeUnits_Output_S006eni, //  _TDiffIntLoExtMid2Hi
	Model_2_ObserveCycles_LHYrna_TimeDiff_CurrInternMid2Low_LastExternMid2Low_TimeUnits_Output_S006eni, // _TDiffIntLoExtMid2Lo
	
	
	
		
		
		
		
		//////////////////////////////////////////////////////////////////////////////////////////////////////
		///////   Extern clock observations as sanity check //////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////////////////////////////////
		
		
		
		// Observe the external clock just once as a way of checking clock observation code
		// No need to observe it more often, since it is the same for all internal/external clock combinations.
		// This is boring if the external cycles are as reliable as day and night.
		
			// FirstMinimum = First time in cycle when the new minimum is reached
			// FirstMaximum = First time in cycle when the new maximum is reached
			// FirstMidToHigh = First time in cycle when the mid-to-high-threshold is transitioned
			// FirstMidToLow = First time in cycle when the mid-to-low-threshold is transitioned
				// Do not observe the following transitions, as they cannot be reliably identified with reasonable effort
				//  - crossing threshold Low->Mid  (cannot be distinguished from random noise around the Mid->Low  transition)
				//  - crossing threshold High->Low (cannot be distinguished from random noise around the Mid->High transition)

		Model_2_ObserveCycles_External_CycleLength_FirstMinimum_TimeUnits_Output_S006eni , 		// _ExtCycLenMin
		Model_2_ObserveCycles_External_CycleLength_FirstMaximum_TimeUnits_Output_S006eni , 		// _ExtCycLenMax
		Model_2_ObserveCycles_External_CycleLength_FirstMidToHigh_TimeUnits_Output_S006eni , 	// _ExtCycLenMid2Hi
		Model_2_ObserveCycles_External_CycleLength_FirstMidToLow_TimeUnits_Output_S006eni , 	// _ExtCycLenMid2Lo
		
		Model_2_ObserveCycles_External_EventTimeInCycle_FirstMinimum_TimeUnits_Output_S006eni ,  // _ExtTimeMin
		Model_2_ObserveCycles_External_EventTimeInCycle_FirstMaximum_TimeUnits_Output_S006eni ,  // _ExtTimeMax
		Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToHigh_TimeUnits_Output_S006eni ,// _ExtTimeMid2Hi
		Model_2_ObserveCycles_External_EventTimeInCycle_FirstMidToLow_TimeUnits_Output_S006eni , // _ExtTimeMid2Lo
		
		Model_2_ObserveCycles_External_EventValue_Minimum_Output_S006eni , 	// _ExtValMin
		Model_2_ObserveCycles_External_EventValue_Maximum_Output_S006eni , 	// _ExtValMax
		Model_2_ObserveCycles_External_Cycle_Amplitude_Output_S006eni , 	// _ExtCycAmpl
		
		
		
		


		
		
		
		
		
		
		
		

	// Leave the dummy parameters in place! They are needed to
	// make simple iterators over (sub) parameter space(s). 
	LastSimulatorParameterPlusOne_S006eni,
			
	 		
		
}  ParameterSpaceIDCode_enu;








#endif // AFX_S006PARAMETERENUMS_H__H__93AB5A84_1B5F_11D3_A665_78C800C10000__INCLUDED_



