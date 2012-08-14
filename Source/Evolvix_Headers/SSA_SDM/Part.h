//
//  Part.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** Parts are specified by user and translated into this class.  A part must contain a couple of important things:
 1) Counter, to keep track of the number of this type of part
 2) LazyUpdate, set to true if it is a lazy update part.  See the LazyUpdate documention for information.
 3) LazyUpdate_RelativeTolerance, which determines the accuracy of the lazy update
 
 Actions specify how the parts interact.
 @sa Part::Counter
 @sa Part::LazyUpdate
 @sa Part::LazyUpdateRelativeTolerance
 @sa Action
*/

#ifndef SDM_Part_h
#define SDM_Part_h

#include <stack>
#include <vector>
//contains some typedefs used by Action and Part
#include "CommonTypes.h"

class Part {
    public:
        /** Most of the actual initialization of the data members to their proper values is 
            done by the Initialize() method in Simulator with the help of the setters within 
            this class.  This constructor should not be explicitly used.
            .
        @sa Part::LazyUpdate
        @sa Part::LazyUpdate_RelativeTolerance
        @sa Simulator::Initialize()
        */
        Part();
    
        /** The destructor does not have to do anything, because all of the dynamically allocated memory within this class is handled by Boost shared_ptrs.
         */
        ~Part();
    
        /** NumberToAdd (can be positive or negative) is added to Counter.  If the part is a lazy update part and it is time for a lazy update, then the part adds the necessary action 
            IDs of actions whose propensities need to be recalculated.  When it is time for a lazy update, the part looks at DependentActions_ActionIDs_Container and adds all of the 
            action IDs to the stack, except for the ActionIDs that are already on the stack.  The part knows which ActionIDs are on the stack by querying the 
            PropensitiesToUpdate_LazyUpdateFlags_Container.
        @param NumberToAdd_vpar The number is added to Counter and is passed by value.  The stack and bitsets, which are located in Simulator, are for managing propensity updates and are 
            passed by reference.
         
        @sa Part::Counter
        @sa Part::LazyUpdate
        @sa Part::DependentAction_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        */
        void AddToCounter(const double, PropensitiesToUpdate_stack_type&, LazyUpdateFlags_type&, bool&);
    
        /**Sets the value of PartID
        @param PartID_vpar The value that PartID will be set to.  It must be a non-negative integer of type uint64_t.
        @sa Part::PartID;
        */
        void Set_PartID(const uint64_t);
    
        /**Returns the value of PartID.
        @return PartID It is of type uint64_t.
        @sa Part::PartID
        */
        uint64_t Get_PartID() const;
    
        /** Returns the user-provided name of the part.
        @return Name of type std::string
        @sa Part::Name
        */
        const std::string& Get_Name() const;
    
        /** Sets the value of the part's name.
        @param Name_rpar The value that that name of the part will be set to.
        @sa Part::Name
        */
        void Set_Name(const std::string&);
    
        /** Sets the value of the counter.
        @param Counter_vpar The value the counter will be set to.  It must be an integer-
            valued double.
        @sa Part::Counter
        */
        void Set_Counter(const double);
    
        /** Returns the Counter.
        @return Returns the Counter, which is a double.
         
        @sa Part::Counter
        */
        double Get_Counter() const;
    
        /** Returns a pointer to the counter data member.  This is used to link propensity functions to the counters of parts.
        @return Pointer to Counter
        @sa Part::Counter
        */
        double* Get_Counter_ptr();
    
        /** Returns the number used to calculate when a lazy update should occur.
         @return LazyUpdate_RelativeTolerance of type double
         @sa Part::LazyUpdate_RelativeTolerance
         */
        double Get_LazyUpdate_RelativeTolerance() const;
    
        /** Sets LazyUpdate_RelativeTolerance.  Only accepts non-negative values.
        @param LazyUpdate_RelativeTolerance_vpar LazyUpdate_RelativeTolerance is set to this value.
        @sa Part::LazyUpdate_RelativeTolerance
        */
        void Set_LazyUpdate_RelativeTolerance(const double);
    
        /** Adds an ActionID to DependentActions_ActionIDs_Container.
        @param ActionIDToAdd_vpar The paramerter is passed by value.
        
        @sa Part::DependentActions_ActionIDs_Container
        */
        void Add_DependentAction_ActionID(const uint64_t);
    
        /** Returns the vector of actions dependent on the part.  It is only set if the part is a lazy update part.
        @return DependentActions_ActionIDs_Container
        @sa Part::DependentActions_ActionIDs_Container
        */
        const std::vector<uint64_t>& Get_DependentActions_ActionIDs() const;

        /** Returns LazyUpdate, which is set to true if the part is a lazy update part.
        @return LazyUpdate of type bool
        @sa Part::LazyUpdate
        */
        bool IsLazyUpdated() const;
    
    private:
        /**Unique ID for the part.  It must be a non-negative integer.
        */
        uint64_t PartID;
    
        /** User-provided name for the part.
        */
        std::string Name;
        
        /** Counter stores the current count of the part.  For example, if the part is water, it would store the number of water molecules.  Counter is a double for optimization purposes, but it should always be an integer.
        */
        double Counter;
    
        /** LazyUpdate indicates whether or not the part is a lazy update part.  If the part is a lazy update part, then it does not force an update of its dependent actions' propensities until Counter_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold.  The purpose is to avoid updating propensities when an update would have a negligible effect on the model's dynamics.
        @sa Part::Counter_AccumulatedChange
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        bool LazyUpdate;
    
        /** Stores the net change of the counter since the last time a lazy update occurred.  It is a double for optimization purposes, but it should only have positive or negative 
            integer values.  For example, if the counter increased by 3 and decreased by 5 since the last lazy update, then the values of Counter_AccumulatedChange would be -2.  When 
            Counter_AccumulatedChange exceeds LazyUpdate_AccumulatedChangeThreshold, a lazy update occurs.
        @sa Part::LazyUpdate
        @sa Part::Counter
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        */
        double LazyUpdate_AccumulatedChange;
    
        /** Contains the ActionIDs of all the actions whose propensities depend on the part.*/
        std::vector<uint64_t> DependentActions_ActionIDs_Container;
    
        /** LazyUpdate_RelativeTolerance should only have positive values.  It basically tells the program when to trigger a lazy update.  If, for example, LazyUpdate_RelativeTolerance is 
            set to 0.05 and the counter is currently 100.  LazyUpdate_AccumulatedChangeThreshold would be set to 5 and a lazy update would occur when Counter_AccumulatedChange exceeds 
            LazyUpdate_AccumulatedChangeThreshold.
        @sa Part::LazyUpdate
        @sa Part::LazyUpdate_AccumulatedChangeThreshold
        @sa Part::Counter_AccumulatedChange
        */
        double LazyUpdate_RelativeTolerance;
    
        /** LazyUpdate_AccumulatedChangeThreshold is set at the beginning of the analysis and when a lazy update occurs.  It's is equal to Counter * LazyUpdate_RelativeTolerance, where Counter is the value of Counter at the beginning of the analysis or at the time of a lazy update.
        @sa Part::LazyUpdate
        @sa Part::Counter
        @sa Part::LazyUpdate_RelativeTolerance
        */
        double LazyUpdate_AccumulatedChangeThreshold;
};

#endif
