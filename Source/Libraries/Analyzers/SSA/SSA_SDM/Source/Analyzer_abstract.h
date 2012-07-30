//
//  Analyzer_abstract.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/**
 Analyzer_abstract is the base class of all the analyzers.  It establishes the basic functionallity expected and required of specific analyzers (e.g. the sorting direct method and CVODES).  The specific analyzers must override every method of this class.
*/

#ifndef SDM_Analyzer_abstract_h
#define SDM_Analyzer_abstract_h
#include <string>
#include <iostream>

class Analyzer_abstract {
    public:
        /** The PauseFlag is set if the caller of Analyze() wishes to pause analysis and possibly resume analysis later on.  After pausing Analyze(), the caller can resume analysis from 
            where Analyze() left off.  When Analyze() sees that PauseFlag has been set, it immediately calls PrepareForPause() and then returns control back to the method that called 
            Analyze().  The PauseFlag is considered set if it equals true.
        @sa Analyzer_abstract::PrepareForPause()
        @sa Analyzer_abstract::Analyze()
        */
        bool PauseFlag;
    
        /** The constructors of specific analyzers should only do minimal work.  In other words, the constructors of specific analyzers should set all of the data members to their default 
            values but not actually set up any of model.  Intialize() is meant to do the actual work of setting up the model.  Letting Initialize() handle the major work of setting up the 
            model allows for smooth handling of any errors.
        @sa Analyzer_abstract::Initialize()
        */
        Analyzer_abstract() {};
    
        /** The destructors of the specific analyzers are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the 
            clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize() 
            may not necessarily be called if any errors arise.
        @sa Analyzer_abstract::Finalize()
        */
        virtual ~Analyzer_abstract() {};
 
        /** The purpose of Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), the 
            specific analyzers are ready to start analyzing.  Any errors encountered during 
            setup must be written to a log and the user should be told where to find information about the errors.        
         */
        virtual void Initialize() = 0;
 
        /** Analyze() is the major method of an analyzer.  Besides doing the main work of an analyzer, it should also support some other functionalities.  The caller should be able to 
            pause the method by setting PauseFlag, which Analyze() routinely checks.  If Analyze() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After 
            PrepareForPause() completes, Analyze() returns and hands control back to the method that called it.  After pausing Analyze(), the caller should be able to resume analysis from 
            where it left off.  Analyze() is not expected to "clean up" after it finishes, because that is the job of Finalize().
        @sa Analyzer_abstract::PauseFlag
        @sa Analyzer_abstract::PrepareForPause()
        @sa Analyzer_abstract::Finalize()
        */
        virtual void Analyze() = 0;
    
        /** PrepareForPause() is called when Analyze() sees that PauseFlag has been set.  The job of PrepareForPause() is to clean up and save and necessary states in order to allow a 
            smooth transfer of control back to the method that called Analyze().  PrepareForPause() must make sure that calling Analyze() again results in resuming from where Analyze() 
            last left off.
        @sa Analyzer_abstract::Analyze()
        @sa Analyzer_abstract::PauseFlag
        */
        virtual void PrepareForPause() = 0;
    
        /** Finalize() cleans up and takes care of any loose ends after Analyze() completes or is interrupted.  If Analysis() completes normally, the caller of Analysis() should then call 
            Finalize().  If the caller of Analyze() wishes to interrupt and stop analysis, it should set PauseFlag and then call Finalize().
        @sa Analyzer_abstract::Analyze()
        */
        virtual void Finalize() = 0;
    
        /** Get_Progress() can be called by outside threads during analysis.  In other words, while one thread is in the Analyze() method, a different thread can call Get_Progress().  
            Get_Progress() should report a percent progress in the form of ##.##.  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  
            The specific analyzers may report progress using any reasonable metric, and the metric used should be made clear in the documentation and in the output seen by the user.
        @return A double representing an estimate of percent progress.
        */
        virtual double Get_Progress() const = 0;
       
        /** Sets the time to stop the simulation.  This is not wall-clock time.
         @param Time_Global_Stop_vpar Time_Global_Stop will be set to this number.  It is a double and passed by value.
         @sa Time_Global_Stop
        */
        virtual void Set_Time_Global_Stop(double) = 0;
    
    private:
};

#endif
