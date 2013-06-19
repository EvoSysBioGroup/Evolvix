//
//  ModelAnalyzer_abstract.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/**
 ModelAnalyzer_abstract is the base class of all the results generators.  It establishes the basic functionallity expected and required of specific results generators (e.g. the sorting direct method and IDAS).  The specific results generators must override every method of this class.
*/

#ifndef Model_Analyzer_Abstract_h
#define Model_Analyzer_Abstract_h

#include "Evolvix_Headers/Query/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"

class Interface;
class TimeSeries_Counts_Manager;

class Model_Analyzer_Abstract {
        public:    
            /** The constructors of specific results generators should only do minimal work.  In other words, the constructors of specific results generators should set all of the data members to their default 
                values but not actually set up any of model.  Intialize() is meant to do the actual work of setting up the model.  Letting Initialize() handle the major work of setting up the 
                model allows for smooth handling of any errors.
            @sa ModelAnalyzer_abstract::Initialize()
            */
            Model_Analyzer_Abstract() {};
        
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
        virtual void Initialize(const Interface&) = 0;
     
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
        
            /** PrepareForPause() is called when Start() sees that PauseFlag has been set.  The job of PrepareForPause() is to clean up and save and necessary states in order to allow a 
                smooth transfer of control back to the method that called Start().  PrepareForPause() must make sure that calling Start() again results in resuming from where Start() 
                last left off.
            @sa ModelAnalyzer_abstract::Start()
            @sa ModelAnalyzer_abstract::PauseFlag
            */
            virtual void PrepareForPause() = 0;
        
            /** Finalize() cleans up and takes care of any loose ends after Start() completes or is interrupted.  If Analysis() completes normally, the caller of Analysis() should then call 
                Finalize().  If the caller of Start() wishes to interrupt and stop analysis, it should set PauseFlag and then call Finalize().
            @sa ModelAnalyzer_abstract::Start()
            */
            virtual void Finalize() = 0;
        
            /** Get_Progress() can be called by outside threads during analysis.  In other words, while one thread is in the Start() method, a different thread can call Get_Progress().  
                Get_Progress() should report a percent progress in the form of ##.##.  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  
                The specific results generators may report progress using any reasonable metric, and the metric used should be made clear in the documentation and in the output seen by the user.
            @return A double representing an estimate of percent progress.
            */
            virtual double Get_Progress() const = 0;
        
            /** Sets the current time in the simulation.
            @param Current_Time_vpar of type double
            */
            virtual void Set_Time_Current(const double) = 0;
        
            /** Returns the current time in the simulation.
             @return Current_Time of type double
             */
            virtual double Get_Time_Current() const = 0;
            
            /** Sets the time to stop the simulation.
             @param Time_Stop_vpar Time_Stop will be set to this number.  It is a double and passed by value.
             */
            virtual void Set_Time_Stop(const double) = 0;
            
            /** Returns the maximum time at which the simulation will stop.  It could terminate sooner.
             @return Time_Stop  It is a double.
             */
            virtual double Get_Time_Stop() const = 0;
            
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
            
             /**
             * The Analyzer computes the Time for a respective Count
             * @param PartID_vpar of type size_t
             * @param Count_Input_vpar of type double 
             * @return Interpolated Time of type double
             */
            virtual double Get_Interpolated_Time(const size_t, const double) = 0;
            
            /**
             * The Analyzer computes the Count for a respective Time
             * @param PartID_vpar of type size_t 
             * @param Time_Input_vpar of type double
             * @return Interpolated Count of type double
             */
            virtual double Get_Interpolated_Count(const size_t, const double) = 0;
      
            /** The PauseFlag is set if the caller of Start() wishes to pause analysis and possibly resume analysis later on.  After pausing Start(), the caller can resume analysis from 
             where Start() left off.  When Start() sees that PauseFlag has been set, it immediately calls PrepareForPause() and then returns control back to the method that called 
             Start().  The PauseFlag is considered set if it equals true.
             @sa ModelAnalyzer_abstract::PrepareForPause()
             @sa ModelAnalyzer_abstract::Start()
             */
            bool PauseFlag;
            

            
        private:
    };
#endif
