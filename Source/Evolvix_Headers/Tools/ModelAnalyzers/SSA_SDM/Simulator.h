//
//  Simulator.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** Simulator is a derived class of ModelAnalyzer_abstract and it implements the "sorting direct method".
 @sa ModelAnalyzer_abstract
*/ 

#ifndef SDM_Simulator_h
#define SDM_Simulator_h
#include "Evolvix_Headers/Tools/ModelAnalyzers/ModelAnalyzer_abstract.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Action.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Part.h"
#include <vector>
#include <stack>
#include <stdint.h>
#include <boost/dynamic_bitset.hpp>
#include <boost/random/variate_generator.hpp>
#include <boost/random/uniform_real.hpp>
#include <boost/random/mersenne_twister.hpp>

class Simulator : public ModelAnalyzer_abstract {
    public:
        /** The constructor sets all of the data members to their default values.  The actual work of initializing all of the data members to their proper values is done by Initialize().
        @sa Simulator::Initialize()
        */
        Simulator();
    
        /** All of the dynamically allocated memory is handled by Boost shared pointers and STL objects such as stacks, so the 
            destructor does not have to do any work.  The other clean-up work (e.g. saving the last bit of data) is done by Finalize().
        @sa Simulator::Finalize()
        */
        virtual ~Simulator();
    
        /** The purpose Initialize() is to set up the entire model and all of the necessary default and non-default parameters.  The expectation is that after calling Initialize(), Start() can be called.  Initialize() assumes that the Evolvix_Internal_Representation is error-free.
        @param Evolvix_Internal_Representation_rpar of type const Evolvix_Internal_Representation&
        @sa Evolvix_Internal_Representation
        */
        virtual void Initialize(const Evolvix_Internal_Representation&);
    
        /** Start() carries out the sorting direct method with optional lazy updating.  The algorithm can be summarized in three steps.
            1) Determine which action occurs next
            2) Find out when the action occurs
            3) Update the system (part Counts and propensities)
        */
        virtual void Start(TimeSeries_Counts_Manager&);
    
        /** PrepareForPause() is called when Start() sees that PauseFlag has been set.  The job of PrepareForPause() is to clean up and save and necessary states in order to allow a 
            smooth transfer of control back to the function that called Start().  PrepareForPause() must make sure that calling Starte() again results in resuming from where Start() 
            last left off.
         @sa Simulator::Analyze()
         @sa Analyzer_abstract::::PauseFlag
         */
        virtual void PrepareForPause();
    
        /** Finalize() cleans up and takes care of any loose ends after Start() completes or is interrupted.  If Start() completes normally, the caller of Start() should then call 
            Finalize().  If the caller of Start() wishes to interrupt and stop the simulation, it should set PauseFlag and then call Finalize().
        @sa Simulator::Start()
        */
        virtual void Finalize();
    
        /** Get_Progress() should report a percent progress in the form of ##.####...  For example, if the progress is estimated to be 90.375...%, it should return 90.3758... and not .90375.  This specific analyzer returns Time_Current / Time_Stop.  This is only an estimate of the percent progress, because the algorithm does not smoothly progress through simulation time, because it makes jumps through simulation time of various lengths depending on the current value of TotalPropensity
         @return A double given by Time_Current / Time_Stop
         @sa Simulator::Time_Current
         @sa Simulator::Time_Stop
        */
        virtual double Get_Progress() const;
    
        /** Returns Time_Current.
        @return Time_Current of type double
        @sa Simulator::Time_Current
        */

        virtual void Set_Time_Current(const double);
    
        /** Sets Time_Stop.
         @param Time_Stop_vpar of type const double
         @sa Simulator::Time_Stop
        */
    
        virtual double Get_Time_Current() const;
        
        /** Sets Time_Current.
         @param Time_Current_vpar of type const double
         @sa Simulator::Time_Current
         */
    
        virtual void Set_Time_Stop(const double);
        
        /** Returns Time_Stop.
         @return Time_Stop of type double
         @sa Simulator::Time_Stop
        */
        virtual double Get_Time_Stop() const;
    
        /** Returns the Count of the Part that cooresponds to the Part_ID parameter.
         @param PartID_vpar of type size_t
         @return Part Count of type double
         @sa Part::PartID
         */
        virtual double Get_Part_Count(const size_t) const;
    
        /** The parameter tells the function which part we would like the prevous count of.
         @param PartID_vpar of type size_t
         @return Part_Count_PreviousTimeStep of type double         
        */  
        virtual double Get_Part_Count_PreviousTimeStep(const size_t) const;
    
        /**
         * The Analyzer computes the Time for a respective Count
         * @param PartID_vpar of type size_t
         * @param Count_Input_vpar of type double 
         * @return Interpolated Time of type double
         */
        virtual double Get_Interpolated_Time(const size_t, const double);
        
        /**
         * The Analyzer computes the Count for a respective Time
         * @param PartID_vpar of type size_t 
         * @param Time_Input_vpar of type double
         * @return Interpolated Count of type double
         */
        virtual double Get_Interpolated_Count(const size_t, const double);

        /** Returns the Actions_Container.
        @return Actions_Container of type const std::vector< boost::shared_ptr<Action> >&
        @sa Simulator::Actions_Container
        */
        const std::vector< boost::shared_ptr<Action> >& Get_Actions_Container() const;
    
        /** Returns the Parts_Container.
        @return Parts_Container of type const std::vector< boost::shared_ptr<Part> >&
        @sa Simulator::Parts_Container
        */
        const std::vector< boost::shared_ptr<Part> >& Get_Parts_Container() const;
    
        /** Returns the PropensitiesToUpdate_ActionIDs_Container.
        @return PropensitiesToUpdate_ActionIDs_Container of type PropensitiesToUpdate_stack_type&
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa CommonTypes
        */
        const PropensitiesToUpdate_stack_type& Get_PropensitiesToUpdate_ActionIDs() const;
    
        /** Returns the PropensitiesToUpdate_LazyUpdateFlags_Container.
        @return PropensitiesToUpdate_LazyUpdateFlags_Container of type const LazyUpdateFlags_type&
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        @sa CommonTypes
        */
        const LazyUpdateFlags_type& Get_PropensitiesToUpdate_LazyUpdateFlags() const;
    
        /** Returns the Total_Propensity;
        @return Total_Propensity of type double
        @sa Simulator::Total_Propensity;
        */
        double Get_Total_Propensity() const;
    
        /** Returns the vector of sorted ActionIDs.
        @return SortedActionIDs_Container of type const std::vector<size_t>&
        @sa Simulator::SortedActionIDs_Container
        */
        const std::vector<size_t>& Get_SortedActionIDs() const;
    
        /** Returns LazyUpdateWillOccur_flag.
        @return LazyUpdateWillOccur_flag of type bool
        @sa Simulator::LazyUpdateWillOccur_flag
        */
        bool Get_LazyUpdateWillOccur_flag() const;
    
        /** Resets the Simulator to its default state.
        @sa Simulator
        */
        void Clear();
    
    private:
        boost::uniform_real<> Uniform_Distribution;
    
        boost::mt19937 MersenneGenerator;
    
        /*It is very important that the MersenneGenerator is passed in by reference.  The default seed of the generator is 0, and in the constructor the Uniform_Random_Number_Generator is given MersenneGenerator with a default seed of 0.  After that, the seed of the same MersenneGenerator is changed to the current time with second resolution.  In order for the changing of the seed to actually affect the Uniform_Random_Number_Generator, the MersenneGenerator must be passed in by reference, otherwise when we change the seed we don't actually change the seed of the MersenneGenerator that the Uniform_Random_Number_Generator is using.
        */
        boost::variate_generator<boost::mt19937&, boost::uniform_real<> > Uniform_Random_Number_Generator;
    
        /** Stores the current simulation time.  It is not related to wall-clock time. Start() runs until Time_Current exceeds Time_Stop.
        @sa Simulator::Start()
        @sa Simulator::Time_Stop
        */
        double Time_Current;
    
        /** Stores the last time step.  Time_Current_PreviousTimeStep is assigned the value of Time_Current just before Time_Current is updated.
        @sa Simulator::Time_Current
        */
        double Time_PreviousTimeStep;
    
        /** Stores the user-specified time to stop the analysis.  It is not related to wall-clock time.  Start() runs until Time_Current exceeds Time_Stop.
        @sa Simulator::Start()
        @sa Simulator::Time_Current
        */
        double Time_Stop;
    
        /** Contains Boost shared_ptrs to all of the Actions.
        @sa Action
        */
        std::vector< boost::shared_ptr<Action> > Actions_Container;
    
        /** Contains Boost shared_ptrs to all of the Parts.
        @sa Part
        */
        std::vector< boost::shared_ptr<Part> > Parts_Container;
    
        /** This stack contains all of the ActionIDs of actions whose propensities need to be updated after an Action is executed.  After the propensities are updated, the stack is cleared.
        @sa Action::ActionID
        */
        std::stack<size_t, std::vector<size_t> > PropensitiesToUpdate_ActionIDs_Container;
    
        /** These indicators are ones and zeros that keep track of which propensities will be updated at the end of an iteration.  This data member contains ones if and only if it is time 
            to update a lazy-update part.  The position of the ones and zeros correspond to the ActionIDs.  In other words, the indicator for action 23 is in position 23.  If action 23 
            needs to be updated and it is time to update a lazy-update part, then the bit in position 23 in the bitset is equal to one.
         
            These flags allow the code to quickly find out whether or not an ActionID is in the PropensitiesToUpdate_ActionIDs_Container stack.  This lets the code avoid adding an 
            ActionID to the stack more than once.  We only need to worry about adding an ActionID to the PropensitiesToUpdate_ActionIDs_Container stack if it is time to update a lazy 
            update part, therefore these indicators are only used if a lazy update is triggered.
        @sa PropensitiesToUpdate_ActionIDs_Container
        */
        boost::dynamic_bitset<> PropensitiesToUpdate_LazyUpdateFlags_Container;
    
        /** Stores the sum of all the Actions' propensities.  When we update an Action's propensity by calling SomeAction.UpdatePropensity(), UpdatePropensity() returns the net change of 
            that action's propensity, which we then add to Total_Propensity.  This avoids adding up all the propensities every time an Action is executed.
        @sa Action::UpdatePropensity()
        */
        double Total_Propensity;
    
        /** Contains the "sorted" actions.  When an action occurs, it is moved toward the front of the vector (towards index 0) by swapping its ActionID with the ActionID located one spot 
            ahead of it.  In general, actions that are executed often are near the beginning of the vector, and actions that rarely occur are near the end of the vector.
        @sa Action::ActionID
        */
        std::vector<size_t> SortedActionIDs_Container;
    
        /** The LazyUpdateWillOccur_flag is set to true if a lazy update will occur.  It is used to avoid checking and 
         setting elements of the PropensitiesToUpdate_LazyUpdateFlags_Container when there is no need to. 
         @sa Part::LazyUpdate
         @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
         */
        bool LazyUpdateWillOccur_flag;
        
        /** Called by Start() after an action is executed.  This method updates the propensities of all the actions corresponding to the ActionIDs contained within 
            PropensitiesToUpdate_ActionIDs_Container and, if a lazy update was triggered, resets corresponding flags within PropensitiesToUpdate_LazyUpdateFlags_Container.  As it updates 
            the propensities, it also empties PropensitiesToUpdate_ActionIDs_Container.
        @param ActionThatOccurred_ActionID tells UpdatePropensities which action occurred so it knows which propensities to update.  Its type is const size_t. 
        @sa Simulation::Start()
        @sa Simulation::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulation::PropensitiesToUpdate_LazyUpdateFlags_Container
        @sa Action::ActionID
        @sa Action::UpdatePropensity()
        */
        void UpdatePropensities(const size_t);
        
        /** Called by Initialize().  This method creates and adds all of the necessary Parts and adds their pointers to Parts_Container.  It also initializes all of their PartIDs and initial values of Count.  It does not yet handle lazy-update parts.
        @param EvolvixModel__Parts_Container_rpar The Boost multi-index container that stores all of the Parts created by the parser.
        @sa Evolvix_Internal_Representation::EvolvixModel__Parts_Container
        @sa Part
        @sa Part::PartID
        @sa Part::Count
        @sa Part::LazyUpdate
        */
        void Add_Parts(const EvolvixModel__Parts_Container_type&);
    
        /** Called by Initialize.  This method creates and adds all of the necessary Actions and adds their pointers to Actions_Container. It also initializes all of their ActionIDs, PropensityFunctions, PartsAffected_Containers, Stoichiometry_Containers, and DependentActions_ImmediateUpdate_ActionIDs_Containers.  
        @param EvolvixModel__Actions_Container_rpar The Boost multi-index container that stores all of the Actions created by the parser.
        @sa Evolvix_Internal_Representation::EvolvixModel__Actions_Container
        @sa Action
        @sa Action::ActionID
        @sa Action::PropensityFunction
        @sa Action::PartsAffected_Container
        @sa Action::Stoichiometry_Container
        @sa Action::DependentActions_ImmediateUpdate_ActionIDs_Container
        */
        void Add_Actions(const EvolvixModel__Actions_Container_type&);
    
        /** Initializes Parts_Affected_Container and Stoichiometry_Container within the Action objects.
        @param EvolvixModel__Links_Action_To_Part_Container_rpar of type const EvolvixModel__Links_Action_To_Part_Container_type&.
        @sa Evolvix_Internal_Representation::EvolvixModel__Links_Action_To_Part_Container
        @sa Action
        @sa Action::Parts_Affected_Container
        @sa Action::Stoichiometry_Container
        @sa Evolvix_Internal_Representation
        */
        void Add_Links_Action_To_Part(const EvolvixModel__Links_Action_To_Part_Container_type&);
        
        /** Uses Parts_Affected within the SDM Action objects to determine the network of action dependencies.  Action "A" is dependent on Action "B" if when B occurs A's propensity changes.  Currently it is assumed them if B affects a part (uses or produces) and A any of the same parts, then A is dependent on B.
        @param EvolvixModel__Links_Action_To_Part_Container_rpar of type const EvolvixModel__Links_Action_To_Part_Container_type
        @sa Evolvix_Internal_Representation::EvolvixModel__Links_Action_To_Part_Container
        @sa Action
        @sa Action::Parts_Affected_Container
        @sa Action::DependentActions_ImmediateUpdate_Container
        */
        void Determine_Dependencies(const EvolvixModel__Links_Action_To_Part_Container_type&);
    
        /** For each action's propensity function, it links the variable names in the expression to part Counts.  The variable names must correspond to Part_UserName for some part in the system.
        @param EvolvixModel__Parts_Container_rpar of type const EvolvixModel__Pars_Container_type&
        @sa Evolvix_Internal_Representation::EvolvixModel__Parts_Container
        @sa Action::PropensityFunction
        */
        void Setup_Propensity_Functions(const EvolvixModel__Parts_Container_type&);
};


#endif
