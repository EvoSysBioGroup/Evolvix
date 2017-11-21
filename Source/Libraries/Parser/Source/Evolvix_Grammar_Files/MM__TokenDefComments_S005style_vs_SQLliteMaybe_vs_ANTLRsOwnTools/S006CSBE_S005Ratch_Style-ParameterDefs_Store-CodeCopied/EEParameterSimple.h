/////////////////////////////////////////////////////////////////
// file     EEParameterSimple.h
// purpose  Define a simple parameter structure that can be accessed automatically
//          and holds single value types and a simple descriptive distribution.
//          This design below was reviewed in April 2008 and 
//          includes the ideas from S005 and the 2000 + 2001 design sessions as well.
//          
//          
//          
// Simulator006 evolution@home 2008
// Copyright 2000,2001,2008 Laurence Loewe
// You are not allowed to share this code. If you received it from 
// someone other than Laurence Loewe, Copyright has been breached.
// For licence details email Laurence.Loewe@evolutionary-research.net
//
// created  lloewe May 1, 2008 10:25:50 AM 
// modified lloewe May 1, 2008 10:25:50 AM 
// 
/////////////////////////////////////////////////////////////////




#if !defined(AFX_EEParameterSimple_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_)
#define AFX_EEParameterSimple_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_


#include "EEDefineFoundations.h"
#include "EEParameterEnums.h"

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

#include <math.h>

using namespace std;

// Error handlin //////////////////////////////////////
// replaced by throw "Message";
// extern void Warning (const string& crostrMessage);
// extern void Error (const string& crostrMessage);




// TODO make special structures for
// - TimeSeriesParameter[]={ ; } ;
// - SnapShotParameter[]={ ; } ;
// - HistogramParameter[]={ ; } ;
// - MatrixParameter[]={ ; } ;




















///////////////////////////////////////////////////////////////////////////////////////////
//////////////Definition of EEParameterSimple//////////////////////////////////////////////
// This is a simple struct to facilitate fast and easy access in the global arrays
// describing ParametersList. Dont ever change the sequence below, as it would
// make tedious changes of ALL ParametersList array definitions necessary!


class EEParameterSimple  {
///////////////////////////////////////////////////////////////////////////////////////////
// Here the more complex inlines are defined:
// Observing Data for a EEDistributionNormalObserve_eni and calculating StdDeviation
//

public:

// add data to the current distribution...
inline void AddObservation_voi(EEfloat64 ObservedValue_vof64) {
    //cout <<EEDistributionNormalObserve_eni<<"= EEDistributionNormalObserve_eni; datatype="<<DataTypeID_uoenu<< 
	//" in "<< NameLongID_uacha <<endl;
 	//if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {
 	    // such security would be nice but it costs performance here.
	
			//DEBUG: print strange values
			//if (ObservedValue_vof64 == 0 ) { cout << " ObservedValue == 0 " << this-> PrintShort_str() << endl; }
			//if ( (ObservedValue_vof64 > 1e100 ) || (ObservedValue_vof64 < - 1e100) ){ cout << " ObservedValue ==  " << ObservedValue_vof64 << this-> PrintShort_str() << endl; }
 			
			
			
	CurrentNumberOfObservations_uof64++;
	CurrentSumOfObservations_uof64 +=ObservedValue_vof64;
	CurrentSumOfInvertedObservations_uof64 +=(1/ObservedValue_vof64);
	CurrentSumOfSquaredObservations_uof64 += (ObservedValue_vof64 * ObservedValue_vof64);
		
	Value = ObservedValue_vof64;
 	
	// The following code is unnecessary if the default values of min / max are extremely large / small.
	// 	// check whether min+max values have to be initialized
	//	if (uof64ParameterValuesCurrentNumberOfObservations == 1) {
	//		CurrentMinimum_uof64 = ObservedValue_vof64;
	//		CurrentMaximum_uof64 = ObservedValue_vof64;
	//	}

	// remember extremes
	if (CurrentMinimum_uof64 > ObservedValue_vof64)
		CurrentMinimum_uof64 = ObservedValue_vof64;
	if (CurrentMaximum_uof64 < ObservedValue_vof64)
		CurrentMaximum_uof64 = ObservedValue_vof64;
				
//    // remember extremes
//    pof64MinimumObserved = fmin(pof64MinimumObserved,vof64ObservedValue);
//    pof64MaximumObserved = fmax(pof64MaximumObserved,vof64ObservedValue);

	//}
 	//else Error("EEParameterSimple.AddObservation_voi() was called for a "
 	//	"parametertype that is not EEDistributionNormalObserve_eni"); 
}


/*
 * TODO add this in the future to allow merging distributions

void voiAddGaussSimpleDistribution ( \
   const EEParameterGaussShort& crogauAdditionalData, \
   bool vobooThrowErrorIfParameterNamesAreUnequal = true) {
   
        if (vobooThrowErrorIfParameterNamesAreUnequal == true) {
            if (crogauAdditionalData.postrParameterName != postrParameterName) { 
              throw EEErrorFramework("Distributions are different! Can not add "
              +postrParameterName+ " to "+crogauAdditionalData.postrParameterName \
              +"!",0, "EEParameterGaussShort::voiAnalyzeAssumingGaussSimpleDistribution",0);	
            }
        }
            if (crogauAdditionalData.pobooAnalysisIsCorrect == false) { 
        	    	throw EEErrorFramework("Add only distributions that "
        	    	  "have been analyzed already!" ,pof64DistributionsCombined,\
     	    				"EEParameterGaussShort::voiAnalyzeAssumingGaussSimpleDistribution",0);	
            }
            if (pobooAnalysisIsCorrect == false) { 
        	    	throw EEErrorFramework("Combine only distributions that "
        	    	  "have been analyzed already!" ,pof64DistributionsCombined,\
     	    				"EEParameterGaussShort::voiAnalyzeAssumingGaussSimpleDistribution",0);	
            }

            // combine the elementary observations
            pof64NumberOfObservations += \
                crogauAdditionalData.pof64NumberOfObservations;
            pof64SumOfObservations +=  \
                crogauAdditionalData.pof64SumOfObservations;
            pof64SumOfSquaredObservations +=  \
                crogauAdditionalData.pof64SumOfSquaredObservations;
            pof64MinimumObserved = fmin(pof64MinimumObserved, \
                            crogauAdditionalData.pof64MinimumObserved );
            pof64MaximumObserved = fmax(pof64MaximumObserved, \
                            crogauAdditionalData.pof64MaximumObserved );
                    
            // combine rounding error indicators manually to the worst observed in the
            // actually observed distributions. (Automated analysis would overestimate them)
            poenuRoundingErrorIndicator = \
                            static_cast<EEenuGaussSimpleRoundingErrorNumericalQualityID>(\
                            fmax(poenuRoundingErrorIndicator, \
                            crogauAdditionalData.poenuRoundingErrorIndicator ));
            pof64RoundingErrorEstimatorWorst = fmax(pof64RoundingErrorEstimatorWorst, \
                            crogauAdditionalData.pof64RoundingErrorEstimatorWorst );
                            
            // check whether combining the distributions would lead to rounding errors:
            // ToDo !!!!! check: 
            //        - pof64NumberOfObservations 
            //        - pof64SumOfObservations 
            //        - pof64SumOfSquaredObservations
    
            // Compute combined standard parameters
                         voiComputeMean();
                         voiComputeStandardDeviation();
                         voiComputeCoefficientOfVariation();
                         voiComputeStandardError();
                         
            pof64NumberOfObservations += \
                crogauAdditionalData.pof64NumberOfObservations;
            pof64DistributionsCombined++ ; 
            
            pobooAnalysisIsCorrect = true;
}*/












// calculate and return observed standard deviation, 
// if parameter is a normal distribution observed
// samplestandard deviation is calculated (i.e. divide by n-1) 
inline EEfloat64 GetDistributionNormalObservedStdDev_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		if (CurrentNumberOfObservations_uof64 > 2) {// else there is no stddev
			return (\
        				sqrt( (CurrentSumOfSquaredObservations_uof64 - \
        				(pow(CurrentSumOfObservations_uof64, 2)\
        				/ CurrentNumberOfObservations_uof64 ))\
        				/ (CurrentNumberOfObservations_uof64-1))\
				    );
			
		} else return 0;
 	else throw "EEParameterSimple.GetDistributionNormalObservedStdDev_f64() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed error of mean, if parameter is a normal distribution observed
inline EEfloat64 GetDistributionNormalObservedStdErr_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
    	if (CurrentNumberOfObservations_uof64 > 2) {// else there is no sd
        	    return  GetDistributionNormalObservedStdDev_f64()  \
        	            / sqrt(CurrentNumberOfObservations_uof64) ;
    	} else return 0;
 	else throw "EEParameterSimple.GetDistributionNormalObservedStdErr_f64() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed harmonic mean, if parameter is a normal distribution observed
inline EEfloat64 GetDistributionNormalObservedMeanHarmonic_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
    	if (CurrentNumberOfObservations_uof64 > 0) {// else there is no mean
    	    return  CurrentNumberOfObservations_uof64 / CurrentSumOfInvertedObservations_uof64 ;
    	} else return 0;
 	else throw "EEParameterSimple.GetDistributionNormalObservedMeanHarmonic_f64() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed mean, if parameter is a normal distribution observed
inline EEfloat64 GetDistributionNormalObservedMean_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
    	if (CurrentNumberOfObservations_uof64 > 0) {// else there is no mean
    	    return  CurrentSumOfObservations_uof64 / CurrentNumberOfObservations_uof64 ;
    	} else return 0;
 	else throw "EEParameterSimple.GetDistributionNormalObservedMean() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed coefficient of variation, if it is defined
inline EEfloat64 GetCoefficientOfVariation_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
    	if (CurrentNumberOfObservations_uof64 > 2) {// else there is no sd
        	if (GetDistributionNormalObservedMean_f64() != 0) {// else there is no cv
        	    return  GetDistributionNormalObservedStdDev_f64()  \
        	            / GetDistributionNormalObservedMean_f64() ;
        	} else return 0;
    	} else return 0;
 	else throw "EEParameterSimple.GetCoefficientOfVariation_f64() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// Implemented by Laurence Loewe at 2003-Apr-07
// Estimate rounding error for Gauss-obervations:
// Computation of RoundingErrors
// Currently RoundingErrors are computed AFTER all observations have been done. 
// They can be detected by comparing the mean or the minimum with the Sum and the SumOfSquared.
// Increasing Rounding Error IDs stand for worse numerical problems.
// 8 = if mean/Sum  <= 0.1 * epsilon_for_doubles, even worse than 7, only used for statistics. 
// 7 = if mean/Sum  > 0.1 * epsilon_for_doubles, then you cant use anything except 
//                  min, max, the observations counter and the last value.
// 6 = if mean/Sum  > 1 * epsilon_for_doubles, then even the mean is completely bad.
// 5 = if mean/Sum  > 10 * epsilon_for_doubles, then even the mean is bad.
// 4 = if min/Sum > 10 * epsilon, then the mean may be not too bad
// 3 = if Squaredmean/SumOfSquared > 1 epsilon, then the stddeviation is completely bad
// 2 = if Squaredmin/SumOfSquared >1 epsilon, then the stdDev is inaccurate.
// 1 = if Squaredmin/SumOfSquared >10 epsilon, then the whole thing seems quite OK but at the border.
// 0 = if Squaredmin/SumOfSquared >100 epsilon, then the whole thing seems error free.
// -1 = RoundingError cannot be determined.

inline EEfloat64 GetRoundingErrorIndicator_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
    	if ((CurrentNumberOfObservations_uof64 > 1) && \
    	    (CurrentMinimum_uof64 != 0)){
    	    if (CurrentMinimum_uof64*CurrentMinimum_uof64 \
    	         /CurrentSumOfSquaredObservations_uof64 > 100*DBL_EPSILON) return 0;
    	    else if (CurrentMinimum_uof64*CurrentMinimum_uof64 \
    	         /CurrentSumOfSquaredObservations_uof64 > 10*DBL_EPSILON) return 1;
    	    else if (CurrentMinimum_uof64*CurrentMinimum_uof64 \
    	         /CurrentSumOfSquaredObservations_uof64 > 1*DBL_EPSILON) return 2;
    	    else if (GetDistributionNormalObservedMean_f64()*GetDistributionNormalObservedMean_f64() \
    	         /CurrentSumOfSquaredObservations_uof64 > 1*DBL_EPSILON) return 3;
    	    else if (CurrentMinimum_uof64  \
    	         /CurrentSumOfObservations_uof64 > 10*DBL_EPSILON) return 4;
    	    else if (GetDistributionNormalObservedMean_f64()  \
    	         /CurrentSumOfObservations_uof64 > 10*DBL_EPSILON) return 5;
    	    else if (GetDistributionNormalObservedMean_f64()  \
    	         /CurrentSumOfObservations_uof64 > 1*DBL_EPSILON) return 6;
    	    else if (GetDistributionNormalObservedMean_f64()  \
    	         /CurrentSumOfObservations_uof64 > 0.1*DBL_EPSILON) return 7;
    	    else  return 8;

    	    
    	    // TODO
    	    // - add error indicators for harmonic mean computation as well...
    	    // - make a system that makes it easier to see, what type of error happened
    	    //   and if there were combinations of errors
    	    
    	    
    	    
    	    
    	    
    	    /*   	    
 TODO consider ideas from this piece of old code    	(11 Aug 2001)    
    		void voiRoundingErrorEstimatorWorst() {
    		  if (pof64SumOfSquaredObservations != 0) {
    		      pof64RoundingErrorEstimatorWorst = \
    		        DBL_EPSILON / ( pow(pof64MinimumObserved,2) / pof64SumOfSquaredObservations);
    		  }
    		}

    		void voiRoundingErrorIndicator() {
    		  if (pof64RoundingErrorEstimatorWorst >= 0.1) { // something is going on
    		  
    		      if (  ( pow(pof64MinimumObserved,2) / pof64SumOfSquaredObservations)  \
    		            < 10 * DBL_EPSILON  \
    		         )  poenuRoundingErrorIndicator = EEeniGaussSimpleStdDevHasSmallError; // 1
    		  
    		      if (  ( pow(pof64Mean,2) / pof64SumOfSquaredObservations)  \
    		            < 10 * DBL_EPSILON  \
    		         )  poenuRoundingErrorIndicator = EEeniGaussSimpleStdDevHasLargeError; // 2
    		  
    		      if (  ( pof64MinimumObserved / pof64SumOfObservations)  \
    		            < 10 * DBL_EPSILON  \
    		         )  poenuRoundingErrorIndicator = EEeniGaussSimpleMeanHasSmallError; // 3
    		  
    		      if (  ( pof64Mean / pof64SumOfObservations)  \
    		            < 10 * DBL_EPSILON  \
    		         )  poenuRoundingErrorIndicator = EEeniGaussSimpleMeanHasLargeError; // 4
    		  
    		      if (  ( pof64Mean / pof64SumOfObservations)  \
    		            < 1 * DBL_EPSILON  \
    		         )  poenuRoundingErrorIndicator = EEeniGaussSimpleMeanIsCompletelyBad; // 5

    		  } else { // everything secure
    		      poenuRoundingErrorIndicator = EEeniGaussSimpleOK;
    		  }
    		}

*/
 
    	    
    	} else return -1;
 	else throw "EEParameterSimple.GetRoundingErrorIndicator_f64() was called for a "
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return -1;
}


		

// reset the current distribution...
inline void voiReset() {
 		CurrentNumberOfObservations_uof64 = 0;
		CurrentSumOfObservations_uof64 = 0;
		CurrentSumOfInvertedObservations_uof64 = 0;
		CurrentSumOfSquaredObservations_uof64 = 0;
		Value = 0;
		CurrentMinimum_uof64  = 1e300 ;
		CurrentMaximum_uof64  = -1e300 ;
 	return;
}





///////////////////////////// INPUT ////////////////////////////////
// read the information of the current parameter from a formatted string:
// The first position expected will be a ":" (everything before that will be thrown away)
// After : a stream is expected that is equal to the one written: 
// If input fails, then " failed!" is returned instead of EECOMMAND_TERMINATOR
// Can read output from strPrint()
// TODO this function needs cleaning up in design and implementation
inline string ReadInput_str(const string& Command_crostr) {
	
try {
	
	// Read is only for Input parameters
	if (AccessSecurityLevel_uoenu == Hot_InputCanChangeEvolution_eni) {
	
	    EEfloat64 OldValue_lof64 = Value; // Remember in case something went wrong
		
		// the relevant part is everything behind ':'
		string NewValues_lostr = Command_crostr.substr(Command_crostr.find(":")); 
		
		istringstream Input_lostm(NewValues_lostr);	// initialize output stringstream

		Input_lostm >> scientific;

        	/*	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {	
        				lostmInput.ignore(3);  // ignore output of <<  "\tm\t"
        				lostmInput >>  uof64ParameterValuesSumOfAllObservations;
        				lostmInput.ignore(4);  // ignore output of  "\tsd\t"<< 
        				lostmInput >> uof64ParameterValuesCurrentSdtDev;
        				lostmInput.ignore(3);  // ignore output of   "\tn\t"<<
        				lostmInput >>  uof64ParameterValuesCurrentNumberOfObservations;
        				lostmInput.ignore(5);  // ignore output of  "\tssq\t"<< 
        				lostmInput >> uof64ParameterValuesCurrentSumOfSquared;
        				lostmInput.ignore(5);  // ignore output of    "\tmin\t"
        				lostmInput >>  CurrentMinimum_uof64;
        				lostmInput.ignore(5);  // ignore output of  "\tmax\t"<< 
        				lostmInput >>  CurrentMaximum_uof64;
        		}  else if (DataTypeID_uoenu == enuString) {
        				lostmInput.ignore(1);  // ignore output of  "\t"<<
        				lostmInput >>  uostrParameterStringCurrent;
        		} else {// Later other parameters may be distinguished (if DataTypeID_uoenu == x...)
        				// all other values are ordinary numerical values that
        				// are all correctly represented in a float (usually)
			*/	
				
		Input_lostm.ignore(1);  // ignore output of    ":"<<
		Input_lostm >> Value;
		
		if (Value < ValueValidMinimum_uof64) {
		    Value = OldValue_lof64;
			throw "EEParameterSimple::ReadInput_str() recieved "
				"a parametervalue that is too small.";
		}
		if (Value > ValueValidMaximum_uof64) {
		    Value = OldValue_lof64;
			throw "EEParameterSimple::ReadInput_str() recieved "
				"a parametervalue that is too large.";
		}
		        //}

		// Problems with the stream?
		if (!Input_lostm) {
		    Value = OldValue_lof64;
			throw "EEParameterSimple::ReadInput_str() recieved a "
				"parametervalue with the wrong format.";
			return " failed!";
		}
		
		// if there is still something to read then error since something went wrong
		string Rest_lostr;
		Input_lostm >> Rest_lostr;
		if (Rest_lostr !="") {
		    Value = OldValue_lof64;
			throw "EEParameterSimple::ReadInput_str() recieved a "
				"parametervalue with the wrong format.";
			return " failed!";
		}
		
		return EECOMMAND_TERMINATOR;				
		
    } else { // ReadInput_str was called for non input parameter
			throw "EEParameterSimple::ReadInput_str() was called for a "
				"parameter that is not an input parameter and can thus not be changed by user.";
			return " failed!";
    
    }
		

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.ReadInput_str()!"; 
		 return " failed!";
	}
	
}


inline bool Identify_boo(const string& Command_crostr) {

//		// ideally these would check identity, but that doesnt work like that 
//		// these identify parID as part of Command
//		if (Command_crostr == NameShortID_uacha ) {
//			return true;
//		};
//		if (Command_crostr == NameLongID_uacha ) {
//			return true;
//		};
//		if (Command_crostr == LabelNiceList_uacha ) {
//			return true;
//		};
//		if (Command_crostr == LabelAxisGUI_uacha ) {
//			return true;
//		};
//		return false;
		
	
	// TODO Make this uniqe and such that ANY errors will be detected and clearly thrown to make debugging WorkUnits easier...
	
	// make parameters unique
		// the old way led to identification of parts of names in other names
		// these identify parID as part of Command
		if (Command_crostr.find(NameShortID_uacha) != string::npos) {
			return true;
		};
		if (Command_crostr.find(NameLongID_uacha) != string::npos) {
			return true;
		};
		if (Command_crostr.find(LabelNiceList_uacha) != string::npos) {
			return true;
		};
		if (Command_crostr.find(LabelAxisGUI_uacha) != string::npos) {
			return true;
		};
		return false;
}	
	

/*
 // TODO Clean this up
// copy method
 EEParameterSimple& operator= (const EEParameterSimple& roparData) {
	
	try {
	
		if (this == &roparData) return *this;
		
		if (DataTypeID_uoenu == roparData.DataTypeID_uoenu) {
			
			//if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {
				uof64ParameterValuesCurrentMean = \
				  	roparData.uof64ParameterValuesCurrentMean;
				uof64ParameterValuesCurrentSdtDev = \
				  	roparData.uof64ParameterValuesCurrentSdtDev;
				uof64ParameterValuesCurrentNumberOfObservations = \
				  	roparData.uof64ParameterValuesCurrentNumberOfObservations;
				uof64ParameterValuesCurrentSumOfSquared = \
				  	roparData.uof64ParameterValuesCurrentSumOfSquared;
				CurrentMinimum_uof64 = \
				  	roparData.CurrentMinimum_uof64;
				CurrentMaximum_uof64 = \
				  	roparData.CurrentMaximum_uof64;
				Value = roparData.Value;
			//}
			
			return *this;	
			
		} else {
		
			Error("Attempt to mingle incompatible parametertypes");
			Error(strPrint());
			Error(roparData.strPrint());
			return *this;
		}			

	} catch (...) {
		 Error("Unspecified Error occurred in EEParameterSimple.operator=!"); 
		 return " failed!";
	}
	
}

*/

///////////////////////////// OUTPUT ////////////////////////////////
// return nice string with the information of the current parameter 
inline string Print_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm.width(5);				 		// set field width
		Text_lostm << left<< NameShortID_uacha;Text_lostm.width(2);
		Text_lostm  << " "<< ParameterIDCode_uoi32<< "\t" <<setprecision(5) <<LabelNiceList_uacha;

		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {			
			Text_lostm << " meana ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedMean_f64();
			Text_lostm << " meanh ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedMeanHarmonic_f64();
			Text_lostm << " se ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedStdErr_f64();
			Text_lostm << " sd ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedStdDev_f64();
			Text_lostm << " cv ";Text_lostm.width(2);Text_lostm<< GetCoefficientOfVariation_f64();
			Text_lostm << " min ";Text_lostm.width(2);Text_lostm<< CurrentMinimum_uof64;
			Text_lostm << " max ";Text_lostm.width(2);Text_lostm<< CurrentMaximum_uof64;
			Text_lostm << " curr ";Text_lostm.width(2);Text_lostm<< Value;
			Text_lostm << " n ";Text_lostm.width(2);Text_lostm<< CurrentNumberOfObservations_uof64;
	  		Text_lostm << " sum ";Text_lostm.width(2);Text_lostm<< CurrentSumOfObservations_uof64;
	  		Text_lostm << " sumi ";Text_lostm.width(2);Text_lostm<< CurrentSumOfInvertedObservations_uof64;
	  		Text_lostm << " ssq ";Text_lostm.width(2);Text_lostm<< CurrentSumOfSquaredObservations_uof64;
	  		Text_lostm << " numerr ";Text_lostm.width(2);Text_lostm<< GetRoundingErrorIndicator_f64();
		} else {	
			// currently all other values are ordinary numerical values that
			// are all correctly represented by a double
			// Later other parameters may be distinguished (if DataTypeID_uoenu == x...)
			Text_lostm << "\t";Text_lostm.width(7);Text_lostm<<setprecision(15)<<Value ;
		}
		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.Print_str()!"; 
		 return " failed!";
	}
	
}
inline string PrintShort_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm.width(5);				 		// set field width
		Text_lostm << left<< NameShortID_uacha;Text_lostm.width(2);
		Text_lostm  << " "<< ParameterIDCode_uoi32<< "\t" <<setprecision(5) <<LabelNiceList_uacha;

		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {			
			Text_lostm << " meana ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedMean_f64();
			Text_lostm << " meanh ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedMeanHarmonic_f64();
//			Text_lostm << " se ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedStdErr_f64();
			Text_lostm << " sd ";Text_lostm.width(2);Text_lostm<< GetDistributionNormalObservedStdDev_f64();
			Text_lostm << " cv ";Text_lostm.width(2);Text_lostm<< GetCoefficientOfVariation_f64();
			Text_lostm << " min ";Text_lostm.width(2);Text_lostm<< CurrentMinimum_uof64;
			Text_lostm << " max ";Text_lostm.width(2);Text_lostm<< CurrentMaximum_uof64;
			Text_lostm << " curr ";Text_lostm.width(2);Text_lostm<< Value;
			Text_lostm << " n ";Text_lostm.width(2);Text_lostm<< CurrentNumberOfObservations_uof64;
//	  		Text_lostm << " sum ";Text_lostm.width(2);Text_lostm<< CurrentSumOfObservations_uof64;
//	  		Text_lostm << " sumi ";Text_lostm.width(2);Text_lostm<< CurrentSumOfInvertedObservations_uof64;
//	  		Text_lostm << " ssq ";Text_lostm.width(2);Text_lostm<< CurrentSumOfSquaredObservations_uof64;
	  		Text_lostm << " numerr ";Text_lostm.width(2);Text_lostm<< GetRoundingErrorIndicator_f64();

		} else {	
			// currently all other values are ordinary numerical values that
			// are all correctly represented by a double
			// Later other parameters may be distinguished (if DataTypeID_uoenu == x...)
			Text_lostm << "\t";Text_lostm.width(7);Text_lostm<<setprecision(15)<<Value ;
		}
		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.PrintShort_str()!"; 
		 return " failed!";
	}
	
}

inline string PrintTableversionCombo_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm <<  setprecision(15) << NameShortID_uacha;

		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {			
			Text_lostm << "\tmeana\t"  << GetDistributionNormalObservedMean_f64();
			Text_lostm << "\tmeanh\t"  << GetDistributionNormalObservedMeanHarmonic_f64();
			Text_lostm << "\tse\t"  << GetDistributionNormalObservedStdErr_f64();
			Text_lostm << "\tsd\t"  << GetDistributionNormalObservedStdDev_f64();
			Text_lostm << "\tcv\t"  << GetCoefficientOfVariation_f64();
			Text_lostm << "\tmin\t"  << CurrentMinimum_uof64;
			Text_lostm << "\tmax\t"  << CurrentMaximum_uof64;
			Text_lostm << "\tcurr\t"  << Value;
			Text_lostm << "\tn\t"  << CurrentNumberOfObservations_uof64;
	  		Text_lostm << "\tsum\t"  << CurrentSumOfObservations_uof64;
	  		Text_lostm << "\tsumi\t"  << CurrentSumOfInvertedObservations_uof64;
	  		Text_lostm << "\tssq\t"  << CurrentSumOfSquaredObservations_uof64;
	  		Text_lostm << "\tnumerr\t"  << GetRoundingErrorIndicator_f64() << "\t";
		} else {	
			// currently all other values are ordinary numerical values that
			// are all correctly represented by a double
			// Later other parameters may be distinguished (if DataTypeID_uoenu == x...)
				Text_lostm << "\t"<< Value<< "\t";
		}

		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.PrintTableversion_str()!"; 
		 return " failed!";
	}
	
}

inline string PrintTableversionHeadings_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm <<  setprecision(15);

		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {			
			Text_lostm << NameShortID_uacha << "_meana"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_meanh"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_se"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_sd"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_cv"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_min"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_max"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_curr"  ;
			Text_lostm << "\t" << NameShortID_uacha << "_n"  ;
	  		Text_lostm << "\t" << NameShortID_uacha << "_sum"  ;
	  		Text_lostm << "\t" << NameShortID_uacha << "_sumi"  ;
	  		Text_lostm << "\t" << NameShortID_uacha << "_ssq"  ;
	  		Text_lostm << "\t" << NameShortID_uacha << "_numerr" << "\t" ;
		} else {
				Text_lostm << NameShortID_uacha << "\t";
		}

		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.PrintTableversionHeadings_str()!"; 
		 return " failed!";
	}
	
}

inline string PrintTableversionValues_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm <<  setprecision(15);

		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni) {			
			Text_lostm  << GetDistributionNormalObservedMean_f64();
			Text_lostm << "\t"  << GetDistributionNormalObservedMeanHarmonic_f64();
			Text_lostm << "\t"  << GetDistributionNormalObservedStdErr_f64();
			Text_lostm << "\t"  << GetDistributionNormalObservedStdDev_f64();
			Text_lostm << "\t"  << GetCoefficientOfVariation_f64();
			Text_lostm << "\t"  << CurrentMinimum_uof64;
			Text_lostm << "\t"  << CurrentMaximum_uof64;
			Text_lostm << "\t"  << Value;
			Text_lostm << "\t"  << CurrentNumberOfObservations_uof64;
	  		Text_lostm << "\t"  << CurrentSumOfObservations_uof64;
	  		Text_lostm << "\t"  << CurrentSumOfInvertedObservations_uof64;
	  		Text_lostm << "\t"  << CurrentSumOfSquaredObservations_uof64;
	  		Text_lostm << "\t"  << GetRoundingErrorIndicator_f64() << "\t";
		} else {	
			// currently all other values are ordinary numerical values that
			// are all correctly represented by a double
			// Later other parameters may be distinguished (if DataTypeID_uoenu == x...)
			Text_lostm << Value << "\t" ;
		}

		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.PrintTableversionValues_str()!"; 
		 return " failed!";
	}
	
}



inline bool ContentIsInteresting_boo() {
		if (DataTypeID_uoenu <= EEfloat64_eni)  { // all other simple parameter have smaller eni values
			
			if ( (Value == 0) && (ValueDefault_uof64 == 0) )   {
		        return false; 
			}   else    return true; 
		} // this is for simple parameters
		
		if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)  { 
			
			if ( (CurrentNumberOfObservations_uof64 == 0)   )   {
		        return false; 
			}   else    return true; 
		} // EEDistributionNormalObserve_eni: If there are no observations, it is boring
		
		
		
		// if any of the following are still true, then there was a programming error
		if (Value != 0) {throw "Found unexpected access to EEDistributionNormalObserve"; }
		else { if (ValueDefault_uof64 != 0) {return true;}
		else { if (CurrentNumberOfObservations_uof64 != 0){ throw "Found unexpected access to EEDistributionNormalObserve"; }
		else { if (CurrentSumOfObservations_uof64 != 0){ throw "Found unexpected access to EEDistributionNormalObserve"; }
		else { if (CurrentSumOfInvertedObservations_uof64 != 0){ throw "Found unexpected access to EEDistributionNormalObserve"; }
		else { if (CurrentSumOfSquaredObservations_uof64 != 0){ throw "Found unexpected access to EEDistributionNormalObserve"; }
		// else { if (CurrentMinimum_uof64 != 0){ return true;}
		// else { if (CurrentMaximum_uof64 != 0){ return true;}} }
		}}}}}
		return false;
}



// return string with the complete formatted description of the current parameter:
inline string PrintDescription_str() {
	try {
		ostringstream Text_lostm;					// initialize output stringstream
		Text_lostm <<  "\n"<< NameLongID_uacha << \
			"\t Abbreviation: \t" <<NameShortID_uacha <<\
			"\t Index: \t" <<ParameterIDCode_uoi32 <<\
			"\n\tDataType:     \t" <<DataTypeID_uoenu <<\
			"\tAccessability:\t" <<AccessSecurityLevel_uoenu <<\
			"\n\tValueMinimum: \t" <<ValueValidMinimum_uof64 <<\
			"\tValueDefault: \t" <<ValueDefault_uof64 << "\n"<<\
			"\tValueMaximum: \t" <<ValueValidMaximum_uof64 <<\
			"\n\t**** Normal ouput ****: ";

		Text_lostm << Print_str();
		Text_lostm << "\n\t**** Help texts ****: "  
			<< "\n ** LabelAxisGUI = " << LabelAxisGUI_uacha
			<< "\t Units = " << Units_uacha
			<< "\n ** Meaning = " << Meaning_uacha
			<< "\n ** HelpShort = " << HelpShort_uacha
			<< "\n ** HelpLongWithFAQ = " << HelpLongWithFAQ_uacha
			<< "\n ** HelpPotentialUserErrors = " << HelpPotentialUserErrors_uacha
			<< "\n ** HelpAdvancedProgrammer = " << HelpAdvancedProgrammer_uacha
			<< "\n ** HelpBugsKnown = " << HelpBugsKnown_uacha
			<< "\n ** AccuracyDependencies = " << AccuracyDependencies_uacha
		;

		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.PrintDescription_str()!"; 
		 return " failed!";
	}
	
}


// return string with the complete formatted description of the current parameter:
inline string CheckIntegrity_str() {
	
	try {

		ostringstream Text_lostm;					// initialize output stringstream
		
		if (DataTypeID_uoenu != EEDistributionNormalObserve_eni) {
		
	 	// all other datatypes have "real" max & min values

		
			if (ValueValidMinimum_uof64 > ValueValidMaximum_uof64) {
				Text_lostm << "\nMinimum larger than maximum in " << NameLongID_uacha << \
					"\n ValueMinimum: \t" <<ValueValidMinimum_uof64 <<\
					"\n ValueMaximum: \t" <<ValueValidMaximum_uof64 ;
				//Error("Inconsistent ParametersList: Min>Max");
			}
			
			// Min= Max is not necessarily an error. Output parameters do have that to 
			// indicate that these values are no observations
			//
			//if (ValueValidMinimum_uof64 == ValueValidMaximum_uof64) {
			//	Text_lostm << "\nMinimum equals maximum in " << NameLongID_uacha <<  
			//		"\n ValueMinimum: \t" <<ValueValidMinimum_uof64 << 
			//		"\n ValueMaximum: \t" <<ValueValidMaximum_uof64 ;
			//	//Warning("ParametersList may be corrupt: Min=Max");
			//}
			
			if (ValueDefault_uof64 < ValueValidMinimum_uof64) {
				Text_lostm << "\nDefault smaller than minimum " << NameLongID_uacha << \
					"\n DefaultValue: \t" <<ValueDefault_uof64 <<\
					"\n ValueMinimum: \t" <<ValueValidMinimum_uof64 ;
				//Error("Inconsistent ParametersList: Default<Min");
			}
			
			if (ValueDefault_uof64 > ValueValidMaximum_uof64) {
				Text_lostm << "\nDefault larger than maximum " << NameLongID_uacha << \
					"\n DefaultValue: \t" <<ValueDefault_uof64 <<\
					"\n ValueMaximum: \t" <<ValueValidMaximum_uof64 ;
				//Error("Inconsistent ParametersList: Default>Max");
			}
		
			if (Value < ValueValidMinimum_uof64) {
				Text_lostm << "\nValue smaller than minimum " << NameLongID_uacha << \
					"\n Value       : \t" <<Value <<\
					"\n ValueMinimum: \t" <<ValueValidMinimum_uof64;
				//Error("Inconsistent ParametersList: Value<Min");
			}
			
			if (Value > ValueValidMaximum_uof64) {
				Text_lostm << "\nValue larger than maximum " << NameLongID_uacha << \
					"\n Value       : \t" <<Value <<\
					"\n ValueMaximum: \t" <<ValueValidMaximum_uof64;
				//Error("Inconsistent ParametersList: Value>Max");
			}
			
			
		}
		
		// TODO extend the tests
		//		if (GetLabelNiceList_str.find(":") == string::npos) {
		//			Text_lostm << "\LabelNiceList comment lacks ':' for making it readable in "  << LabelNiceList_uacha ;
		//		}

		// test for consistent lenght of output message
		if (GetLabelNiceList_str().size() != 55) {
			Text_lostm << "\nOutput comment is not 55 characters. "\
				 << NameLongID_uacha ;
		}
	

		string Message_lostr = Text_lostm.str();		// converting the stream to a string
		
		if (Message_lostr =="") Message_lostr = EECOMMAND_TERMINATOR; 
		
		
		return Message_lostr;				

	} catch (...) {
		 throw "Unspecified Error occurred in EEParameterSimple.CheckIntegrity_str()!"; 
		 return " failed!";
	}
	
}


inline bool DoesThisParameterBelongToTheGivenModelID_boo(const string& TestModelID_crostr) {

	string ValidModelIDs_lostr = ModelIDsThatThisParameterBelongsTo_uacha;
	
	if (ValidModelIDs_lostr.find("all") != string::npos) {
		return true;
	} else {
		if (ValidModelIDs_lostr.find(TestModelID_crostr) != string::npos) {
			return true;
		} else {
			return false;
		}
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
// Here some simple inline getter & setter methods are be defined.

// check, whether this is a normal distribution observed. The user has to do that.
inline bool IsGaussObservation_boo() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		return true;
 	else 	return false;
}



// return number of observations, if parameter is a normal distribution observed
inline EEfloat64 GetDistributionNormalObservationsCount_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		return CurrentNumberOfObservations_uof64;
 	else throw "EEParameterSimple.GetDistributionNormalObservations() was called for a "\
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return sum of squared observations, if parameter is a normal distribution observed
inline EEfloat64 GetDistributionNormalObservedSumOfSquared_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		return CurrentSumOfSquaredObservations_uof64;
 	else throw "EEParameterSimple.GetDistributionNormalObservedSumOfSquared() was called for a "\
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed maximum, if parameter is a normal distribution observed
inline EEfloat64 GetObservedMaximum_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		return CurrentMaximum_uof64;
 	else throw "EEParameterSimple.GetObservedMaximum() was called for a "\
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}

// return observed minimum, if parameter is a normal distribution observed
inline EEfloat64 GetObservedMinimum_f64() {
 	if (DataTypeID_uoenu == EEDistributionNormalObserve_eni)
 		return CurrentMinimum_uof64;
 	else throw "EEParameterSimple.GetObservedMinimum() was called for a "\
 		"parametertype that is not EEDistributionNormalObserve_eni"; 
 	return 0;
}



///////// Get Strings ///////

// return ID for console + tab results tables
inline string GetNameShortID_str() {
 	string Answer_lostr = NameShortID_uacha;
 	return Answer_lostr;
}


// readable identifier (same name as in code, only as string, => readable lable)	
inline string GetNameLongID_str() {
 	string Answer_lostr = NameLongID_uacha;
 	return Answer_lostr;
}

// "Description of parameter (exactl. 55 letters).........:"	
 string GetLabelNiceList_str() {
	string Answer_lostr = LabelNiceList_uacha;
 	return Answer_lostr;
}

// for nice buttons and graphics (1 line, < 55 letters)	
inline string GetLabelAxisGUI_str() {
 	string Answer_lostr = LabelAxisGUI_uacha;
 	return Answer_lostr;
}

// for HDF5 and graphics (1 line, < 55 letters)	
inline string GetUnits_str() {
 	string Answer_lostr = Units_uacha;
 	return Answer_lostr;
}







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
	const EEchar*     Units_uacha;             			// for HDF5 and graphics (1 line, < 55 letters)
	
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

	// accuracy dependencies
	// list of consoleIDs of other parameters, whose accuracy influence this parameter
	const EEchar*     AccuracyDependencies_uacha;			// describe special influences on the accuracy of this parameter


	// ID code of the sub-parameter space that this parameter belongs to
	// "all"	= this parameter belongs to all models => always read and written
	// "1 4 3 sle bo" this parameter belongs to the models 1,4,3, sel and bo, but not to other models
	// The model identifiers are treated as text and are expected to be unique (chek that in a potential EEModelSpaceOverview array)
	// It does not matter, if model names repeat each other here and one can always enter "all" in addition to make something global
	// This code merely determines which parameters are shown, when condensed output is produced.
	// ALL parameters are visible to the code ALL the time and ALL can be read in from file, even if not needed.
	// ==> All parameter names and IDs MUST be simulator-unique ! ***********************
	// ==> No 2 models can have parameters with different meaning, but same IDs ! *******
	// ==> "" = empty string means this parameter is neither input nor result and so uninteresting for long-term storage.
	const EEchar*     ModelIDsThatThisParameterBelongsTo_uacha;           // lists all models that this parameter belongs to
	
	

	// DEFAULT AND OTHER SPECIAL VALUES  ///////////////////////////////////////


	// access level for interactive users (top secret, hot, changable...)
	// in this case this is not determined by private, public, protected.
	// EVERYTHING is accessible to the programmer, however, this is the 
	// place where it is stored, what accessability should be granted to a user
	// during evolution etc...
	EEAccessLevelID_enu     AccessSecurityLevel_uoenu;

	// enum on how to interprete the data in the doubles stored below or the complex data pointed to
	EEDataTypeID_enu    	DataTypeID_uoenu;
	
	// Complex data structures:
		// Do not include a pointer to a complex data structure that has to be treated according to its DataTypeID rules.
		//		NOT HERE:  void*				ComplexDataStructure_upvoi;		
		// The way to include more complex observations is to give them their own EEParameter classes and 
		// their separate, dedicated parameter spaces that are then included 
		// in the modelspecific SingleRun parameterspace output methods.

	// EEParameterSimple - double values
	// The following floats encapsulate a simple parameter with an associated distribution
	
	// Value boundaries and input control information ////////////////////
	EEfloat64   ValueValidMinimum_uof64;  // smallest value that still makes sense as input or output parameter 
	EEfloat64   ValueValidMaximum_uof64;  // largest value that still makes sense as input or output parameter
	EEfloat64   ValueDefault_uof64;       // meaningful start value for a typical simulation, contains meaningful start for output parameters
	EEfloat64   ValueInvalid_uof64;       // this value outside of min-max deliberately indicates an invalid value
	EEfloat64   ValueMissing_uof64;       // this value outside of min-max deliberately indicates a missing value


	////////////////////////////////////////////////////////////////////////////////////
	// Actual current values (and normal distribution parameters of all observations) //


	// Here the actual current value of the parameter is stored
	// if this parameter is a Single data parameter.
	// If this parameter is a Normal distribution, then
	// it should contain the last value observed.
	// No suffix is appended to make code more concise as this value is very frequently accessed.
	EEfloat64	Value;

	// Extra values needed to manage the EEDataTypeID_enu EEDistributionNormalObserve_eni
	// Do not store all computable output, just store the core numbers and
	// compute derived values like mean + stdev on demand.
	// If the DataType is simple, the following numbers have no meaning.
	
	// Current count of observations made so far (i.e. calls to AddObservation_voi())
	EEfloat64	CurrentNumberOfObservations_uof64;
	
	// Sum of all observations (needed to compute mean and stdev)
	EEfloat64	CurrentSumOfObservations_uof64;
	
	// Sum of all inverted observations (1/x, needed to compute harmonic mean)
	EEfloat64	CurrentSumOfInvertedObservations_uof64;
	
	// Sum of all squared values (used to calculate standard deviation
	// witch is not calculated immediately, but  on demand)
	EEfloat64	CurrentSumOfSquaredObservations_uof64;

	// Min Max are needed for detecting potential numerical problems and are interesting anyway.
	EEfloat64   CurrentMinimum_uof64;  // smallest value from all observations so far (initialize with +1e300)
	EEfloat64   CurrentMaximum_uof64;  // largest value from all observations so far (initialize with -1e300)

    // Mean, StdDev, CV, StdErr and the presence of rounding errors are calculated from the data above

//////////////DONT EVER CHANGE THE THE SEQUENCE OF DEFINITIONS ABOVE///////////////////////
//////////////THIS WOULD MAKE ALL ParametersList DEFINITIONS INVALID///////////////////////
///////////////////////////////////////////////////////////////////////////////////////////


} ;




#endif // !defined(AFX_EEParameterSimple_H__F2A31AEB_1B9C_11D3_A665_78C800C10000__INCLUDED_)
