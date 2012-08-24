//
//  Simulator.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** Simulator is a derived class of Analyzer abstract.  Its implementation of Analyze() carries out a simulation of an interacting system (e.g. chemical reactions) by applying the math of poisson processes and continuous time Markov chains.  This Simulator class employs the sorting direct method with lazy update.  See the following references for more information about the sorting direct method and lazy update.
    INSERT REFERENCES FOR THE SORTING DIRECT METHOD AND LAZY UPDATE 
 
    Note that it inherits the PauseFlag from Analyzer_abstract.
 @sa Analyzer_abstract
 @sa Analyzer_abstract::PauseFlag
 @sa Simulator::LazyUpdateWillOccur_flag
*/ 

#ifndef SDM_Simulator_h
#define SDM_Simulator_h
#include "ModelAnalyzer_abstract.h"
#include "Action.h"
#include "Part.h"
#include <vector>
#include <stack>
#include <stdint.h>
#include <boost/dynamic_bitset.hpp>
#include <boost/random/variate_generator.hpp>
#include <boost/random/uniform_real.hpp>
#include <boost/random/mersenne_twister.hpp>

//used for writing the data to a file
#include <fstream>
#include <iomanip>

class Simulator : public Tool_abstract {
    public:
        /** The constructor sets all of the data members to their default values.  The actual work of initializing all of the data members to their proper values is done by Initialize().
            This allows for a smooth handling of any errors encountered while setting up the model.
        @sa Simulator::Initialize()
        */
        Simulator();
    
        /** The destructor should only release dynamically allocated memory, however, all of the pointers and containers are boost or STL objects (e.g. shared_ptrs and STL stacks), so the 
            destructor does not have to do any work.  All of the actual clean-up work (e.g. saving the last bit of data) is done by Finalize().
        @sa Simulator::Finalize()
        */
        virtual ~Simulator();
    
        /** The purpose Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), the specific analyzers are ready to start analyzing. It should set up the Actions, Parts, and all parameters.  Any errors encountered during setup must be written to a log and the user should be told where to find info about the error.
        @param Evolvix_Parsed_Model_rpar An Evolvix_Parsed_Model object that was constructed by the parser.
        @throws SDM_Exception_Initialize
        @sa Evolvix_Parsed_Model
        */
        virtual void Initialize(const Evolvix_Parsed_Model&);
    
        /** Analyze() carries out the sorting direct method with lazy update.  The general idea of the algorithm can be summarized in three steps.
            1) Find out which action occurs next
            2) Find out when the action occurs
            3) Update the system (part counters and propensities)
            Information about the math behind the algorithm and lazy update can be found in the following references.  INSERT REFERENCES FOR THE SORTING DIRECT METHOD AND LAZY UPDATE 
            
            Besides doing the main work of an analyzer, it should also support some other functionalities.  The caller should be able to pause the method by setting PauseFlag, which
            Analyze() routinely checks.  If Analyze() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After PrepareForPause() completes, Analyze() returns 
            and hands control back to the method that called it.  After pausing Analyze(), 
            the caller should be able to resume analysis from where it left off.  Analyze() is not expected to "clean up" after it finishes, because that is the job of Finalize().
        @sa Analyzer_abstract::PauseFlag
        @sa Simulator::PrepareForPause()
        @sa Simulator::Finalize() 
        */
        virtual void Start();
    
        /** PrepareForPause() is called when Analyze() sees that PauseFlag has been set.  The job of PrepareForPause() is to clean up and save and necessary states in order to allow a 
            smooth transfer of control back to the method that called Analyze().  PrepareForPause() must make sure that calling Analyze() again results in resuming from where Analyze() 
            last left off.
         @sa Simulator::Analyze()
         @sa Analyzer_abstract::::PauseFlag
         */
        virtual void PrepareForPause();
    
        /** Finalize() cleans up and takes care of any loose ends after Analyze() completes or is interrupted.  If Analysis() completes normally, the caller of Analysis() should then call 
            Finalize().  If the caller of Analyze() wishes to interrupt and stop analysis, it should set PauseFlag and then call Finalize().
        @sa Simulator::Analyze()
        */
        virtual void Finalize();
    
        /** Get_Progress() can be called by outside threads during analysis.  In other words, while one thread is in the Analyze() method, a different thread can call Get_Progress().  Get_Progress() should report a percent progress in the form of ##.##.  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  This specific analyzer returns Time_Current / Time_Stop.  This is only an estimate of the percent progress, because the algorithm does not smoothly progress through simulation time, because it makes jumps through time of various lengths.
         @return A double given by Time_Current / Time_Stop.  It is only an estimate of percent progress.
         @sa Simulator::Time_Current
         @sa Simulator::Time_Stop
        */
        virtual double Get_Progress() const;
    
        /** Returns the current time in the simulation.  This is not related to wall-clock time.
        @return Time_Current of type double
        @sa Simulator::Time_Current
        */
        double Get_Time_Current() const;
    
        /** Sets the current time in the simulation.  This is not related to wall-clock time.
        @sa Simulator::Time_Current
        */
        void Set_Time_Current(const double);
    
        /** Sets the time to stop the simulation.  This is not related to wall-clock time.
         @param Time_Stop_vpar Time_Stop will be set to this number.  It is a double and passed by value.
         @sa Simulator::Time_Stop
        */
        void Set_Time_Stop(const double);
        
        /** Returns the maximum time at which the simulation will stop.  It could terminate sooner.
         @return Time_Stop  It is a double.
         @sa Simulator::Time_Stop
        */
        double Get_Time_Stop() const;
    
        /** Returns a vector that contains all of the actions.
        @return Actions_Container of type std::vector< boost::shared_ptr<Action> >
        @sa Simulator::Actions_Container
        */
        const std::vector< boost::shared_ptr<Action> >& Get_Actions_Container() const;
    
        /** Returns a vector that containers all of the parts.
        @return Parts_Container of type std::vector< boost::shared_ptr<Part> >
        @sa Simulator::Parts_Container
        */
        const std::vector< boost::shared_ptr<Part> >& Get_Parts_Container() const;
    
        /** Returns a stack of ActionIDs that refer to actions whose propensities need to be updated.
        @return PropensitiesToUpdate_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        */
        const PropensitiesToUpdate_stack_type& Get_PropensitiesToUpdate_ActionIDs() const;
    
        /** Returns the container of lazy update flags for updating propensities.
        @return PropensitiesToUpdate_LazyUpdateFlags_Container
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        */
        const LazyUpdateFlags_type& Get_PropensitiesToUpdate_LazyUpdateFlags() const;
    
        /** Returns the total propensity;
        @return Total_Propensity of type double
        @sa Simulator::Total_Propensity;
        */
        double Get_Total_Propensity() const;
    
        /** Returns the vector of sorted ActionIDs.
        @return SortedActionIDs_Container
        @sa Simulator::SortedActionIDs_Container
        */
        const std::vector<uint64_t>& Get_SortedActionIDs() const;
    
        /** Returns that flag that indicates whether or not a lazy update needs to occur.
        @return LazyUpdateWillOccur_flag
        @sa Simulator::LazyUpdateWillOccur_flag
        */
        bool Get_LazyUpdateWillOccur_flag() const;
    
        /** Resets the Simulator object to its initial state.  It should be called whenever Initialize() throws an exception.
        @sa Simulator
        */
        void Clear();
    
    private:
        boost::uniform_real<> Uniform_Distribution;
    
        boost::mt19937 MersenneGenerator;
    
        /*It is very important that the MersenneGenerator is passed in by reference.  The default seed of the generator is 0, and in the constructor the Uniform_Random_Number_Generator is given MersenneGenerator with a default seed of 0.  After that, the seed of the same MersenneGenerator is changed to the current time with second resolution.  In order for the changing of the seed to actuall affect the Uniform_Random_Number_Generator, the MersenneGenerator must be passed in by reference, otherwise when we change the seed we don't actually change the seed of the MersenneGenerator that the Uniform_Random_Number_Generator is using.
        */
        boost::variate_generator<boost::mt19937&, boost::uniform_real<> > Uniform_Random_Number_Generator;
    
        /** Stores the current simulation time.  This does not correspond in basically any way to wall-clock time. Analyze() runs until Time_Current exceeds Time_Stop.
        @sa Simulator::Analyze()
        @sa Simulator::Time_Stop
        */
        double Time_Current;
    
        /** Stores the user-specified time to stop the analysis.  Analyze() runs until Time_Current exceeds Time_Stop.
        @sa Simulator::Analyze()
        @sa Simulator::Time_Current
        */
        double Time_Stop;
    
        /** Contains all of the actions specified by the user.
        @sa Action
        */
        std::vector< boost::shared_ptr<Action> > Actions_Container;
    
        /** Contains all of the parts specified by the user.
        @sa Part
        */
        std::vector< boost::shared_ptr<Part> > Parts_Container;
    
        /** This stack contains all of the ActionIDs of actions whose propensities need to be updated at the end of an iteration of Analyze().  In other words, this stack is emptied and 
            the propensities are updated during step three, which is listed in the documentation of Analyze().
        @sa Action::ActionID
        @sa Action::Current_Propensity
        @sa Simulator::Analyze()
        */
        std::stack<uint64_t, std::vector<uint64_t> > PropensitiesToUpdate_ActionIDs_Container;
    
        /** These indicators are ones and zeros that keep track of which propensities will be updated at the end of an iteration.  This data member contains ones if and only if it is time 
            to update a lazy-update part.  The position of the ones and zeros correspond to the action IDs.  In other words, the indicator for action 23 is in position 23.  If action 23 
            needs to be updated and it is time to update a lazy-update part, then the bit in position 23 in the bitset is equal to one.
         
            These flags allow the code to quickly find out whether or not an ActionID is in the PropensitiesToUpdate_ActionIDs_Container stack.  This lets the code avoid adding an 
            ActionID to the stack more than once.  We only need to worry about adding an ActionID to the PropensitiesToUpdate_ActionIDs_Container stack if it is time to update a lazy 
            update part, therefore these indicators are only used if a lazy update is triggered.
        @sa PropensitiesToUpdate_ActionIDs_Container
        */
        boost::dynamic_bitset<> PropensitiesToUpdate_LazyUpdateFlags_Container;
    
        /** Stores the sum of all the actions' propensities.  When we update an action's propensity by calling SomeAction.UpdatePropensity(), UpdatePropensity() returns the net change of 
            that action's propensity, which we then add to Total_Propensity.  This avoids adding up all the propensities at the end of every iteration within Analyze().
        @sa Action::UpdatePropensity()
        */
        double Total_Propensity;
    
        /** Contains the "sorted" actions.  When an action occurs, it is moved toward the front of the vector (towards index 0) by swapping its ActionID with the ActionID located one spot 
            ahead of it.  Generally, actions that are executed often are near the beginning of the vector, and actions that rarely occur are near the end of the vector.
        @sa Action::ActionID
        */
        std::vector<uint64_t> SortedActionIDs_Container;
    
        /** Is set to true if a lazy update just occurred.  It is used to avoid checking and 
         setting elements of the PropensitiesToUpdate_LazyUpdateFlags_Container when 
         there is no need to. 
         @sa Part::LazyUpdate
         */
        bool LazyUpdateWillOccur_flag;
        
        /** Called by Analyze() at the end of every iteration.  This method updates the propensities of all the actions corresponding to the ActionIDs contained within 
            PropensitiesToUpdate_ActionIDs_Container and, if a lazy update was triggered, resets corresponding flags within PropensitiesToUpdate_LazyUpdateFlags_Container.  As it updates 
            the propensities, it also empties PropensitiesToUpdate_ActionIDs_Contained.
        @param ActionThatOccurred_ActionID Tells UpdatePropensities which action occurred so it knows which propensities to update.  It's type is uint64_t, and it is passed by value. 
         
        @sa Simulation::Analyze()
        @sa Simulation::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulation::PropensitiesToUpdate_LazyUpdateFlags_Container
        @sa Action::ActionID
        @sa Action::UpdatePropensity()
        */
        void UpdatePropensities(const uint64_t);
    
        void WriteToFile(std::ofstream&);
    
        
        /** Called by Initialize().  This method creates and adds all of the necessary Parts and adds their pointers to Parts_Container.  It also initializes all of their PartIDs and initial values of Counter.  It does not yet handle lazy-update parts.
        @param EvolvixModel__Parts_Container_rpar The Boost multi-index container that stores all of the Parts created by the parser.
        @sa Part
        @sa Part::PartID
        @sa Part::Counter
        @sa Part::LazyUpdate
        */
        void Add_Parts(const EvolvixModel__Parts_Container_type&);
    
        /** Called by Initialize.  This method creates and adds all of the necessary Actions and adds their pointers to Actions_Container. It also initializes all of their ActionIDs, PropensityFunctions, PartsAffected_Containers, Stoichiometry_Containers, and DependentActions_ImmediateUpdate_ActionIDs_Containers.  
        @param EvolvixModel__Actions_Container_rpar The Boost multi-index container that stores all of the Actions created by the parser.
        @param EvolvixModel__Links_Actions_To_Parts_Container_rpar.  The Boost multi-index container that stores all of the Link_Action_To_Parts objects created by the parser.
        @throws SDM_Exception_Initialize
        @sa Action
        @sa Action::ActionID
        @sa Action::PropensityFunction
        @sa Action::PartsAffected_Container
        @sa Action::Stoichiometry_Container
        @sa Action::DependentActions_ImmediateUpdate_ActionIDs_Container
        */
        void Add_Actions(const EvolvixModel__Actions_Container_type&);
    
        /** Initializes Parts_Affected_Container and Stoichiometry_Container within the Action objects.
        @param EvolvixModel__Links_Action_To_Part_Container_rpar contains all the info on which parts are affected by which actions and the associated stoichiometry.
        @throws SDM_Exception_Initialize
        @sa Action
        @sa Action::Parts_Affected_Container
        @sa Action::Stoichiometry_Container
        @sa Evolvix_Parsed_Model
        */
        void Add_Links_Action_To_Part(const EvolvixModel__Links_Action_To_Part_Container_type&);
        
        /** Uses Parts_Affected within the SDM Action objects to determine the network of action dependencies.  Action "A" is dependent on Action "B" if when B occurs A's propensity changes.  Currently it is assumed them if B affects a part (uses or produces) and A any of the same parts, then A is dependent on B.
        @param EvolvixModel__Links_Action_To_Part_Container_rpar of type EvolvixModel__Links_Action_To_Part_Container_type
        @sa Action
        @sa Action::Parts_Affected_Container
        @sa Action::DependentActions_ImmediateUpdate_Container
        */
        void Determine_Dependencies(const EvolvixModel__Links_Action_To_Part_Container_type&);
    
        /** For each action's propensity function, it links the variable names in the expression to part counters.  The variable names must correspond to Part_UserName for some part in the system.
        @sa Action::PropensityFunction
        */
        void Setup_Propensity_Functions();
};


#endif
