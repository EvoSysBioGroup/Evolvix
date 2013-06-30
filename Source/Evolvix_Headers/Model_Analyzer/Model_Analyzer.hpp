//
//  Model_Analyzer.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/**
 Model_Analyzer is the base class of all the results generators.  It establishes the basic functionallity expected and required of specific results generators (e.g. the sorting direct method and IDAS).  The specific results generators must override every method of this class.
*/

#ifndef Model_Analyzer_h
#define Model_Analyzer_h

#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"
#include "Evolvix_Headers/Types.hpp"


namespace Evolvix {
    namespace Query {
        class TimeSeries_Amounts_Manager;
    }
    namespace Internal_Rep {
        class Interface_Output;
    }
    
    namespace Model_Analyzer {
        class Model_Analyzer {
        public:
            /** The constructors of specific results generators should only do minimal work.  In other words, the constructors of specific results generators should set all of the data members to their default
             values but not actually set up any of model.  Intialize() is meant to do the actual work of setting up the model.  Letting Initialize() handle the major work of setting up the
             model allows for smooth handling of any errors.
             @sa Model_Analyzer::Initialize()
             */
            Model_Analyzer() {};
            
            /** The destructors of the specific results generators are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the
             clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize()
             may not necessarily be called if any errors arise.
             @sa Model_Analyzer::Finalize()
             */
            virtual ~Model_Analyzer() {};
            
            /** The destructors of the specific results generators are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the
             clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize()
             may not necessarily be called if any errors arise.
             @sa Model_Analyzer::Finalize()
             */
            virtual void Initialize(const Internal_Rep::Interface_Output&) = 0;
            
            /** Start() is the major method of a results generator.  Besides doing the main work of a results generator, it should also support some other functionalities.  The caller should be able to
             pause the method by setting PauseFlag, which Start() routinely checks.  If Start() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After
             PrepareForPause() completes, Start() returns and hands control back to the method that called it.  After pausing Start(), the caller should be able to resume analysis from
             where it left off.  Start() is not expected to "clean up" after it finishes, because that is the job of Finalize().
             @param TSM_rpar of type TimeSeries_Amounts_Manager&
             @sa Model_Analyzer::PauseFlag
             @sa Model_Analyzer::PrepareForPause()
             @sa Model_Analyzer::Finalize()
             */
            virtual void Start(Query::TimeSeries_Amounts_Manager&) = 0;
            
            /** Returns the Part Amount of the Part that is given as an input as Part_ID
             @param PartID_vpar of type size_t
             @return Part_Amount_Current of type double
             */
            virtual double Get_Part_Amount(const Part_ID) const = 0;
            
            /** The parameter tells the function which Part we would like the previous Amount of.
             @param PartID_vpar of type size_t
             @return Part_Amount_PreviousTimeStep of type double
             */
            virtual double Get_Part_Amount_PreviousTimeStep(const Part_ID) const = 0;
            
            /**
             * The Analyzer computes the Amount for a respective Time
             * @param PartID_vpar of type size_t
             * @param Time_Input_vpar of type double
             * @return Interpolated Amount of type double
             */
            virtual double Get_Interpolated_Amount(const Part_ID, const double) const = 0;
            
            virtual double Get_Interpolated_Time(const Part_ID, const double) const = 0;
        };
    }}

    #endif
