//
//  Action.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/** Actions are specified by the user and translated into this class.  An action must contain a couple of things:
 
 1) PartsAffected, which tells the code which parts this action involves
 2) Stoichiometry, which tells the code how many of each part to consume/produce
 3) Propensity function, which helps the code determine when and how often this action occurs
 
    Actions tell the code how the parts interact.  Note that there is a static data member not contained within the header file.  Due to compiler restrictions, it must be in the .cpp file
    , however, it is located in the documentation just like the rest of the methods and data members.  The static data member is NextID_static.
@sa Part
@sa Action::NextID_static
*/

#ifndef SDM_Action_h
#define SDM_Action_h
#include <stack>
#include <vector>
#include <boost/dynamic_bitset.hpp>
#include <boost/shared_ptr.hpp>
#include <muParserDLL.h>
#include <muParser.h>
#include "Part.h"
#include "Defined_Propensity_Functions.h"
//contains some typedefs used by Action and Part
#include "CommonTypes.h"

class Action {
    public:
        /** The default constructor for the class Action.  The ActionID should be immediately set to the correct value.  The default value of ActionID is 0.
        @sa Action::ActionID
        */
        Action();
    
        /** The destructor does not have to do anything, because all of the dynamically allocated memory within this class is handled by Boost shared_ptrs.
        */
        ~Action();
        
        /** The purpose of Execute is to update the system if an action fires.  The Analyze() method in Simulator calls SomeAction.Execute(PropensitiesToUpdate_ActionIDs_Container_rpar,
            PropensitiesToUpdate_LazyUpdateFlags_Container_rpar) if Analyze() determined 
            that SomeAction occurred.  "Update the system" means updating the part counters 
            and adding all of 
            the ActionIDs of actions whose propensities need to be updated to 
            PropensitiesToUpdate_ActionIDs_Container. 
            PropensitiesToUpdate_LazyUpdateFlags_Container helps this method 
            add propensities so that any propensity is not updated more than once.  See the 
            documentation of PropensitiesToUpdate_LazyUpdateFlags_Container for more 
            information on how 
            that works.
        @sa Simulator::Analyze()
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa Simulator::PropensitiesToUpdate_LazyUpdateFlags_Container
        @sa Simulator::LazyUpdateWillOccur_flag
        @sa Part::PartCounter
       
        @param PropensitiesToUpdate_ActionIDs_Container_rpar An STL stack used to keep track of which actions need their propensities updated.  This parameter is passed by reference.
        @param PropensitiesToUpdate_LazyUpdateFlags_Container_rpar A Boost dynamic bitset 
            that helps Execute() add the correct ActionIDs to 
            PropensitiesToUpdate_ActionIDs_Container.  See the documentation of 
            PropensitiesToUpdate_LazyUpdateFlags_Container for more information on how that 
            works.  This parameter is passed by reference.
        @param LazyUpdateWillOccur_flag Indicates whether or not a lazy update occurred.
        */
        void Execute(PropensitiesToUpdate_stack_type&, LazyUpdateFlags_type&, bool&);
        
        /** Updates Current_Propensity and returns the net change in propensity.  In other words, it returns NewPropensity - OldPropensity.  See UpdatePropensities() in Simulator for an explanation of why it returns the net change.
        @return A double that represents the net change in propensity (NewPropensity - OldPropensity).
         
        @sa Action::Current_Propensity
        @sa Simulator::UpdatePropensities
        */
        double UpdatePropensity();
    
        /** Returns the unique ActionID used to identify each action.  The ActionID corresponds to the index of where it is stored in Actions_Container within Simulator.
        @return The action's ActionID.
         
        @sa Action::ActionID 
        @sa Simulator::Actions_Container
        */
        uint64_t Get_ActionID() const;
    
        /**Sets the ActionID of an Action.  The ActionID should not be altered except when first initializing an Action.
         @param ActionID_vpar The value that ActionID will be set to.
         @sa Action::ActionID
         */
        void Set_ActionID(const uint64_t);
    
        /**Returns Current_Propensity.
        @return Current_Propensity  It is a double.
        
        @sa Action::Current_Propensity
        */
        double Get_Current_Propensity() const;
    
        /**Returns the vector of shared pointers to all of the Parts affected by this Action.
        @return Parts_Affected_Container It is of type std::vector<boost::shared_ptr<Part> >
        @sa Action::Parts_Affected_Container
        */
        const std::vector<boost::shared_ptr<Part> >& Get_PartsAffected() const;
    
        /**Returns a vector of doubles that represents the Action's stoichiometry.
        @return Stoichiometry_Container
        @sa Action::Stoichiometry_Container
        */
        const std::vector<double>& Get_Stoichiometry() const;
    
        /** This method adds an ActionID of a dependent action to DependentActions_ActionIDs_ImmediateUpdate_Container.  It is used by Initialize() in Simulator to setup an action.  An 
            action should be added to its own set of dependent actions.
        @param ActionIDToAdd_vpar The ActionID of the dependent action.
         
        @sa Action::ActionID 
        @sa Action::DependentActions_ActionIDs_ImmediateUpdate_Container
        @sa Simulator::Initialize
        */
        void Add_DependentAction_ActionID_ImmediateUpdate(const uint64_t);
    
        /** Adds a value to the Stoichiometry vector.  Stoichiometry values must be added in the same order as the parts they correspond to, located in PartsAffected.
        @param StoichiometryToAdd_vpar A positive or negative 64 bit integer that represents how many of a part is consumed or produced.
        @sa Action::PartsAffected
        */
        void Add_Stoichiometry(const double);
    
        /** Adds a Boost shared_ptr<Part> to PartsAffected.  Any parts involved in the action must be added to PartsAffected, and their corresponding stoichiometry values must be added to Stoichiometry in the same order.  For example, the stoichiometry value of the 2nd part added to PartsAffected must be in the second position of Stoichiometry.  The parts themselves can be in any order so long as their stoichiometry coefficients are present in the same order in Stoichiometry.
        @param PartPtrToAdd_vpar The Boost shared_ptr to be added to PartsAffected.  It is 
            passed by value.
        @sa Part
        @sa Action::Stoichiometry_Container
        */
        void Add_PartAffected(const boost::shared_ptr<Part>&);
    
        /** Returns the muParser object used to caculate propensity.
        @sa Action::PropensityFunction
        */
        mu::Parser& Get_PropensityFunction();
    
        /** Sets the muParser object used to calculate propensity.
        @param MuParser_vpar The muParser object that stores the part expression used to calculate the propensity.
        @sa Action::UpdatePropensity()
        */
        void Set_PropensityFunction(const mu::Parser&);

        /** Returns the vector of dependent actions so the Simulator can update propensities.  This method is used by UpdatePropensities() in the Simulator class.
        @sa Simulator
        @sa Simulator::UpdatePropensities
        */
        const std::vector<uint64_t>& Get_DependentActions_ActionIDs() const;
    
    private:
        /** The unique ID used to identify each action.  The ActionID corresponds to the index of where it is stored in Actions_Container within Simulator.
         
        @sa Simulator::Actions_Container
        @sa Action::AssignActionID()
        */
        uint64_t ActionID;
    
        /** Contains the action IDs of all the actions whose propensities depend on parts either consumed or produced by this action.  If an action depends on a lazy-update part consumed orproduced by this action and it does not depend on any immediate update parts consumed or produced by this action, then the lazy-update-dependent action's ID is not contained in this vector.  In other words, this vector only contains the action ID's whose propensities need to be updated immediately.  An action should be added to its own set of dependent 
        actions.
        
        @sa Action::ActionID 
        @sa Part
        */
        std::vector<uint64_t> DependentActions_ImmediateUpdate_ActionIDs_Container;
    
        /** The current propensity of the action.  It is more or less used to determine when this action occurs.  The larger the propensity, the sooner an action occurs.  See the 
            Analyze() documentation in Simulator for references on how exactly propensities are used to determined when an action occurs.
        */
        double Current_Propensity;
    
        /** The muParser Parser object that stores the parsed expression used to calculate the propensity. */
        mu::Parser PropensityFunction;
    
        /** This vector contains Boost shared_ptrs to the Part_SDM objects either consumed or produced by this action.  The order of pointers corresponds to the order of stoichiometry 
            coefficients in the stoichiometry vector (listed below).
        @sa Action::Stoichiometry
        */
        std::vector<boost::shared_ptr<Part> > PartsAffected_Container;
        
        /** This vector contains the stoichometry of the action.  The order of these stoichiometry coefficients corresponds to the order of the pointers in the PartsAffect data member (listed above).  The entries within stoichiometry are doubles for two reasons.  First and foremost to avoid excessive casting when calculating an action's propensity.  Second, there is not reason why stoichiometry can't be a decimal values, so long as any propensities that are affected by a decimal stoichiometry value can be calculated.  The value is typically a positive or negative 64 bit integer, because parts usually exist as discrete units and therefore their stoichiometry should only increase or decrease how many of a part there is by integer values. 
        */
        std::vector<double> Stoichiometry_Container;
    
        /** This function is for muParser use only.  It calculates how many combinations consisting of r things can be chosen from n things.
        @param n_vpar of type double.  The total number of objects to choose from.
        @param r_vpar of type double.  The number of objects we choose at one time.
        @sa Action::PropensityFunction
        */
};


#endif
