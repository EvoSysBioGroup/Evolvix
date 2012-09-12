//
//  Part.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** A part must contain a couple of things:
 1) Counter, to keep track of the number of this type of part
 2) LazyUpdate, which is set to true if it is a lazy update part.
 3) LazyUpdate_RelativeTolerance, which determines the accuracy of the lazy update
 
 Actions specify how the parts interact.
 @sa Part::Counter
 @sa Part::LazyUpdate
 @sa Part::LazyUpdate_RelativeTolerance
 @sa Action
*/

#ifndef SDM_Part_h
#define SDM_Part_h

#include <stack>
#include <vector>
//contains some typedefs used by Action and Part
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/CommonTypes.h"

class Part {
    public:
        /** Sets all of the Part's data members to default values.
        */
        Part();
    
        /** The destructor does not have to do anything, because a Part does not contain any data members that use dynamically allocated memory.
        */
        ~Part();
    
        /** NumberToAdd (can be positive or negative) is added to the Counter.  If the part is a lazy update part and it is time for a lazy update, then some ActionIDs may be added to PropensitiesToUpdate_ActionIDs_Container.  When it is time for a lazy update, the part looks at DependentActions_ActionIDs_Container and adds all of the 
            ActionIDs to the stack, except for the ActionIDs that are already on the stack.  The part knows which ActionIDs are on the stack by querying the PropensitiesToUpdate_LazyUpdateFlags_Container.
        @param NumberToAdd_vpar of type const double
        @param PropensitiesToUpdate_stack_rpar of type PropensitiesToUpdate_stack_type&
        @param LazyUpdateFlags_Container of type LazyUpdateFlags_type&
        @param LazyUpdateWillOccur_flagof type bool&
        @sa Part::Counter
        @sa Part::LazyUpdate
        @sa Part::DependentAction_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        */
        void AddToCounter(const double, PropensitiesToUpdate_stack_type&, LazyUpdateFlags_type&, bool&);
    
        /**Sets the PartID.
        @param PartID_vpar of type const uint64_t       
        @sa Part::PartID
        */
        void Set_PartID(const uint64_t);
    
        /**Returns the PartID.
        @return PartID of type uint64_t.
        @sa Part::PartID
        */
        uint64_t Get_PartID() const;
    
        /** Sets the Counter
        @param Counter_vpar of type const double, however it is typically a non-negative integer.
        @sa Part::Counter
        */
        void Set_Counter(const double);
    
        /** Returns the Counter.
        @return Counter of type double, however it is typically a non-negative integer.
        @sa Part::Counter
        */
        double Get_Counter() const;
    
        /** Returns a pointer to the counter data member.  This is used to link PropensityFunctions to the counters of parts.
        @return Pointer to the Part's Counter of type double*
        @sa Part::Counter
        @sa Action::PropensityFunction
        */
        double* Get_Counter_ptr();
    
        /** Returns the LazyUpdate_RelativeTolerance
         @return LazyUpdate_RelativeTolerance of type double
         @sa Part::LazyUpdate_RelativeTolerance
         */
        double Get_LazyUpdate_RelativeTolerance() const;
    
        /** Sets the LazyUpdate_RelativeTolerance.  It only accepts non-negative values.
        @param LazyUpdate_RelativeTolerance_vpar of type const double
        @sa Part::LazyUpdate_RelativeTolerance
        */
        void Set_LazyUpdate_RelativeTolerance(const double);
    
        /** Adds an ActionID to the DependentActions_ActionIDs_Container.
        @param ActionIDToAdd_vpar of type const uint64_t
        @sa Part::DependentActions_ActionIDs_Container
        */
        void Add_DependentAction_ActionID(const uint64_t);
    
        /** Returns the vector of Actions that are dependent on the Part.  It only contains ActionIDs when a Part uses lazy updating.
        @return DependentActions_ActionIDs_Container of type std::vector<uint64_t>&
        @sa Part::DependentActions_ActionIDs_Container
        */
        const std::vector<uint64_t>& Get_DependentActions_ActionIDs() const;

        /** Returns LazyUpdate.
        @return LazyUpdate of type bool
        @sa Part::LazyUpdate
        */
        bool IsLazyUpdated() const;
    
    private:
        /**A unique ID for the part.
        */
        uint64_t PartID;
        
        /** Counter stores the current count of the Part.  For example, if the part is water, it would store the number of water molecules.  Counter is a double for optimization purposes, but it should generally be a non-negative integer.
        */
        double Counter;
    
        /** LazyUpdate indicates whether or not the Part uses lazy updating.  If a Part uses lazy updating, then it does not force an update of its dependent actions' propensities until LazyUpdate_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold.  The purpose is to avoid updating many propensities when updating would have a negligible effect on the model's dynamics.
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        bool LazyUpdate;
    
    /** Stores the net change of the counter since the last time a lazy update occurred.  For example, if the counter increased by 3 and decreased by 5 since the last lazy update, then the values of Counter_AccumulatedChange would be -2.  It is a double for optimization purposes, but it should only have positive or negative integer values.  When LazyUpdate_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold, a lazy update occurs.
        @sa Part::LazyUpdate
        @sa Part::Counter
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        double LazyUpdate_AccumulatedChange;
    
        /** Contains the ActionIDs of all the actions whose propensities depend on the Part's Counter.*/
        std::vector<uint64_t> DependentActions_ActionIDs_Container;
    
        /** LazyUpdate_RelativeTolerance should only have non-negative values.  It basically tells the program when to trigger a lazy update.  If, for example, LazyUpdate_RelativeTolerance is 
            set to 0.05 and the counter is currently 100, then LazyUpdate_AccumulatedChangeThreshold would be set to 5.
        @sa Part::LazyUpdate
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        double LazyUpdate_RelativeTolerance;
    
        /** LazyUpdate_AccumulatedChangeThreshold is equal to Counter * LazyUpdate_RelativeTolerance, where Counter is the value of Counter at the beginning of the simulation or at the time of a lazy update.
        @sa Part::LazyUpdate
        @sa Part::Counter
        @sa Part::LazyUpdate_RelativeTolerance
        */
        double LazyUpdate_AccumulatedChangeThreshold;
};

#endif
