//
//  ModelAnalyzer.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/**
 ModelAnalyzer is the base class of all the results generators.  It establishes the basic functionallity expected and required of specific results generators (e.g. the sorting direct method and IDAS).  The specific results generators must override every method of this class.
*/

<<<<<<< HEAD:Source/Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp
#ifndef ModelAnalyzer_h
#define ModelAnalyzer_h

#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"

class Interface;
class TimeSeries_Counts_Manager;

<<<<<<< HEAD:Source/Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp
class Model_Analyzer {
    public:    
        /** The constructors of specific results generators should only do minimal work.  In other words, the constructors of specific results generators should set all of the data members to their default 
            values but not actually set up any of model.  Intialize() is meant to do the actual work of setting up the model.  Letting Initialize() handle the major work of setting up the 
            model allows for smooth handling of any errors.
        @sa ModelAnalyzer::Initialize()
        */
        Model_Analyzer() {};
    
        /** The destructors of the specific results generators are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the 
            clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize() 
            may not necessarily be called if any errors arise.
        @sa ModelAnalyzer::Finalize()
        */
        virtual ~Model_Analyzer() {};
 
        /** The purpose of Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), the 
            specific results generators are ready to start generating results.  Any errors enCounted during 
            setup must be written to a log and the user should be told where to find information about the errors.
         @param Evolvix_Internal_Representation_rpar An Evolvix_Internal_Representation object that was constructed by the parser.
         @sa Evolvix_Internal_Representation
         */
        virtual void Initialize(const Interface&) = 0;
 
        /** Start() is the major method of a results generator.  Besides doing the main work of a results generator, it should also support some other functionalities.  The caller should be able to 
            pause the method by setting PauseFlag, which Start() routinely checks.  If Start() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After 
            PrepareForPause() completes, Start() returns and hands control back to the method that called it.  After pausing Start(), the caller should be able to resume analysis from 
            where it left off.  Start() is not expected to "clean up" after it finishes, because that is the job of Finalize().
        @param TSM_rpar of type TimeSeries_Counts_Manager&
        @sa ModelAnalyzer::PauseFlag
        @sa ModelAnalyzer::PrepareForPause()
        @sa ModelAnalyzer::Finalize()
        */
        virtual void Start(TimeSeries_Counts_Manager&) = 0;

        /** Returns the part count of the Part that is given as an input as Part_ID
         @param PartID_vpar of type size_t
         @return Part_Count_Current of type double         
         */ 
        virtual double Get_Part_Count(const size_t) const = 0;
           
        /** The parameter tells the function which part we would like the previous count of.
         @param PartID_vpar of type size_t
         @return Part_Count_PreviousTimeStep of type double         
        */  
        virtual double Get_Part_Count_PreviousTimeStep(const size_t) const = 0;
        
            /** The destructors of the specific results generators are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the 
                clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize() 
                may not necessarily be called if any errors arise.
            @sa ModelAnalyzer_abstract::Finalize()
            */
            virtual ~Model_Analyzer_Abstract() {};
     
            /** The purpose of Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), the 
                specific results generators are ready to start generating results.  Any errors enCounted during 
                setup must be written to a log and the user should be told where to find information about the errors.
             @param Evolvix_Internal_Representation_rpar An Evolvix_Internal_Representation object that was constructed by the parser.
             @sa Evolvix_Internal_Representation
             */
        virtual void Initialize(Interface*) = 0;
     
            /** Start() is the major method of a results generator.  Besides doing the main work of a results generator, it should also support some other functionalities.  The caller should be able to 
                pause the method by setting PauseFlag, which Start() routinely checks.  If Start() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After 
                PrepareForPause() completes, Start() returns and hands control back to the method that called it.  After pausing Start(), the caller should be able to resume analysis from 
                where it left off.  Start() is not expected to "clean up" after it finishes, because that is the job of Finalize().
            @param TSM_rpar of type TimeSeries_Counts_Manager&
            @sa ModelAnalyzer_abstract::PauseFlag
            @sa ModelAnalyzer_abstract::PrepareForPause()
            @sa ModelAnalyzer_abstract::Finalize()
            */
        virtual void Start(TimeSeries_Counts_Manager&) = 0;
        
        /**
         * The Analyzer computes the Count for a respective Time
         * @param PartID_vpar of type size_t 
         * @param Time_Input_vpar of type double
         * @return Interpolated Count of type double
         */
        virtual double Get_Interpolated_Count(const size_t, const double) = 0;
};

#endif
