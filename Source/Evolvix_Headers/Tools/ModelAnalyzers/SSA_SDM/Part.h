//
//  Part.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** A part must contain a couple of things:
 1) Count, to keep track of the number of this type of part
 2) LazyUpdate, which is set to true if it is a lazy update part.
 3) LazyUpdate_RelativeTolerance, which determines the accuracy of the lazy update
 
 Actions specify how the parts interact.
 @sa Part::Count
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
    
        /** NumberToAdd (can be positive or negative) is added to the Count.  If the part is a lazy update part and it is time for a lazy update, then some ActionIDs may be added to PropensitiesToUpdate_ActionIDs_Container.  When it is time for a lazy update, the part looks at DependentActions_ActionIDs_Container and adds all of the 
            ActionIDs to the stack, except for the ActionIDs that are already on the stack.  The part knows which ActionIDs are on the stack by querying the PropensitiesToUpdate_LazyUpdateFlags_Container.
        @param NumberToAdd_vpar of type const double
        @param PropensitiesToUpdate_stack_rpar of type PropensitiesToUpdate_stack_type&
        @param LazyUpdateFlags_Container of type LazyUpdateFlags_type&
        @param LazyUpdateWillOccur_flagof type bool&
        @sa Part::Count
        @sa Part::LazyUpdate
        @sa Part::DependentAction_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        */
        void AddToCount(const double, PropensitiesToUpdate_stack_type&, LazyUpdateFlags_type&, bool&);
    
        /**Sets the PartID.
        @param PartID_vpar of type const size_t       
        @sa Part::PartID
        */
        void Set_PartID(const size_t);
    
        /**Returns the PartID.
        @return PartID of type size_t.
        @sa Part::PartID
        */
        size_t Get_PartID() const;
    
        /** Sets Count
        @param Count_vpar of type const double, however it is typically a non-negative integer.
        @sa Part::Count
        */
        void Set_Count(const double);
    
        /** Returns Count.
        @return Count of type double, however it is typically a non-negative integer.
        @sa Part::Count
        */
        double Get_Count() const;
    
        /** Sets Count_Previous.
        @param Count_Previous_vpar of type const double, however it is typically a non-negative integer.
        @sa Part::Count_Previous
        */
        void Set_Count_PreviousTimeStep(const double);
    
        /** Returns Count_Previous
        @return Count_Previous of type double
        @sa Part::Count_Previous
        */
        double Get_Count_PreviousTimeStep() const;
    
        /** Returns a pointer to the Count data member.  This is used to link PropensityFunctions to the Counts of parts.
        @return Pointer to the Part's Count of type double*
        @sa Part::Count
        @sa Action::PropensityFunction
        */
        double* Get_Count_ptr();
    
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
        @param ActionIDToAdd_vpar of type const size_t
        @sa Part::DependentActions_ActionIDs_Container
        */
        void Add_DependentAction_ActionID(const size_t);
    
        /** Returns the vector of Actions that are dependent on the Part.  It only contains ActionIDs when a Part uses lazy updating.
        @return DependentActions_ActionIDs_Container of type std::vector<size_t>&
        @sa Part::DependentActions_ActionIDs_Container
        */
        const std::vector<size_t>& Get_DependentActions_ActionIDs() const;

        /** Returns LazyUpdate.
        @return LazyUpdate of type bool
        @sa Part::LazyUpdate
        */
        bool IsLazyUpdated() const;
    
        void Set_Lazy_Update(const bool);
    
    private:
        /**A unique ID for the part.
        */
        size_t PartID;
        
        /** Count stores the current count of the Part.  For example, if the part is water, it would store the number of water molecules.  Count is a double for optimization purposes, but it should generally be a non-negative integer.
        @sa Part::Count_Previous
        */
        double Count;
    
        /** Count_previous stores the count of the Part as of the previous time step.  Just before Count is updated, Count_Previous is assigned the value of Count.  Count_Previous is a double for optimization purposes, but it should generally be a non-negative integer.
        @sa Part::Count
        */
        double Count_PreviousTimeStep;
    
        /** LazyUpdate indicates whether or not the Part uses lazy updating.  If a Part uses lazy updating, then it does not force an update of its dependent actions' propensities until LazyUpdate_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold.  The purpose is to avoid updating many propensities when updating would have a negligible effect on the model's dynamics.
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        bool LazyUpdate;
    
    /** Stores the net change of the Count since the last time a lazy update occurred.  For example, if the Count increased by 3 and decreased by 5 since the last lazy update, then the values of Count_AccumulatedChange would be -2.  It is a double for optimization purposes, but it should only have positive or negative integer values.  When LazyUpdate_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold, a lazy update occurs.
        @sa Part::LazyUpdate
        @sa Part::Count
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        double LazyUpdate_AccumulatedChange;
    
        /** Contains the ActionIDs of all the actions whose propensities depend on the Part's Count.*/
        std::vector<size_t> DependentActions_ActionIDs_Container;
    
        /** LazyUpdate_RelativeTolerance should only have non-negative values.  It basically tells the program when to trigger a lazy update.  If, for example, LazyUpdate_RelativeTolerance is 
            set to 0.05 and the Count is currently 100, then LazyUpdate_AccumulatedChangeThreshold would be set to 5.
        @sa Part::LazyUpdate
        @sa Part::LazyUpdate_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        double LazyUpdate_RelativeTolerance;
    
        /** LazyUpdate_AccumulatedChangeThreshold is equal to Count * LazyUpdate_RelativeTolerance, where Count is the value of Count at the beginning of the simulation or at the time of a lazy update.
        @sa Part::LazyUpdate
        @sa Part::Count
        @sa Part::LazyUpdate_RelativeTolerance
        */
        double LazyUpdate_AccumulatedChangeThreshold;
};

#endif
