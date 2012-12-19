//
//  Action.h
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

/*! An action must contain at least 3 things:
 
 1) PartsAffected_Container
 2) Stoichiometry_Container
 3) PropensityFunction, which helps the code determine when and how often this action occurs
 
    Actions tell the simulator what behaviors the parts exhibit, whether that involves interacting with other parts and simply appearing in the system every so often.  
@sa Part
*/

#ifndef SDM_Action_h
#define SDM_Action_h
#include <stack>
#include <vector>
#include <boost/dynamic_bitset.hpp>
#include <boost/shared_ptr.hpp>
#include "Dependencies/Free/muparser/muparser_v2_2_2/include/muParserDLL.h"
#include "Dependencies/Free/muparser/muparser_v2_2_2/include/muParser.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Part.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.h"
//contains some typedefs used by Acti/Users/iratxo/Evolvix-working/Source/Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.hon and Part
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/CommonTypes.h"

class Action {
    public:
        /** The default constructor for the class Action.  This constructor should not be used, because it sets the ActionID to -1.
        */
        Action();
    
        /** Use this constructor for creating Action objects.
        @param ActionID of type const size_t
        @sa Action::ActionID
        */
        Action(const size_t);
    
        /** The destructor does not have to do anything, because all of the dynamically allocated memory within this class is handled by Boost shared_ptrs which release the memory once they go out of scope and the reference count reaches 0.
        */
        ~Action();
        
        /** The purpose of Execute is to update the system after once an action occurs.  "Update the system" means updating the part Counts and all of the propensities of dependent actions.
        @sa Simulator::PropensitiesToUpdate_ActionIDs_Container
        @sa Part::PartCount
        @param PropensitiesToUpdate_ActionIDs_Container_rpar An STL stack used to keep track of which actions need their propensities updated.
        @param PropensitiesToUpdate_LazyUpdateFlags_Container_rpar A Boost dynamic bitset that helps Execute() add the correct ActionIDs to PropensitiesToUpdate_ActionIDs_Container in case a lazy update occurs.
        @param LazyUpdateWillOccur_flag Indicates whether or not a lazy update occurred.
        */
        void Execute(PropensitiesToUpdate_stack_type&, LazyUpdateFlags_type&, bool&);
        
        /** Updates Current_Propensity and returns the net change in propensity.  In other words, it returns NewPropensity - OldPropensity.  It returns the net change so the Total_Propensity in the Simulator can be updated.
        @return A double that represents the net change in propensity (NewPropensity - OldPropensity).
        @sa Action::Current_Propensity
        @sa Simulator::Total_Propensity
        @sa Simulator::UpdatePropensities
        */
        double UpdatePropensity();
    
        /** Returns the ActionID.
        @return ActionID of type size_t.         
        @sa Action::ActionID
        */
        size_t Get_ActionID() const;
    
        /** Sets the ActionID.
        @param ActionID_vpar of type const size_t
        @sa Action::ActionID
        */
        void Set_ActionID(const size_t);
    
        /** Returns the Current_Propensity.
        @return Current_Propensity of type double.
        @sa Action::Current_Propensity
        */
        double Get_Current_Propensity() const;
    
        /** Returns the Parts_Affected_Container.
        @return PartsAffected_Container of type const std::vector< boost::shared_ptr<Part> >&
        @sa Action::PartsAffected_Container
        */
        const std::vector<boost::shared_ptr<Part> >& Get_PartsAffected() const;
    
        /** Returns the Stoichiometry_Container.
        @return Stoichiometry_Container of type const std::vector<double>&
        @sa Action::Stoichiometry_Container
        */
        const std::vector<double>& Get_Stoichiometry() const;
    
        /** This method adds an ActionID of a dependent action to DependentActions_ActionID_ImmediateUpdate_Container.
        @param ActionIDToAdd_vpar of type const unint64_t.
        @sa Action::ActionID 
        @sa Action::DependentActions_ActionIDs_ImmediateUpdate_Container
        */
        void Add_DependentAction_ActionID_ImmediateUpdate(const size_t);
    
        /** Adds a value to the Stoichiometry_Container.  The order of the parts in Parts_Affected must correspond to the order of the stoichiometry values.
        @param StoichiometryToAdd_vpar A positive or negative integer that represents how many of a part is consumed or produced when the action occurs.  It is of type const double.
        @sa Action::Stoichiometry_Container
        @sa Action::PartsAffected_Container
        */
        void Add_Stoichiometry(const double);
    
        /** Adds a Boost shared_ptr<Part> to PartsAffected.  Any parts involved in the action must be added to PartsAffected, and their corresponding stoichiometry values must be added to the Stoichiometry_Container in the same order.  For example, the stoichiometry of the second part added to PartsAffected must be in the second position in the Stoichiometry_Container. 
        @param Part_ptr_rpar The Boost shared_ptr to be added to PartsAffected of type const boost::shared_ptr<Part>&
        @sa Part
        @sa Action::Stoichiometry_Container
        */
        void Add_PartAffected(const boost::shared_ptr<Part>&);
    
        /** Returns the PropensityFunction.
        @return PropensityFunction of type mu::Parser&
        @sa Action::PropensityFunction
        */
        mu::Parser& Get_PropensityFunction();

        /** Returns DependentActions_ImmediateUpdate_ActionIDs.
        @return DependentActions_ImmediateUpdate_ActionIDs of type std::vector<unit64_t>&
        @sa Action::DependentActions_ImmediateUpdate_ActionIDs_Container
        @sa Action::ActionID
        @sa Simulator::UpdatePropensities
        */
        const std::vector<size_t>& Get_DependentActions_ImmediateUpdate_ActionIDs() const;
    
    private:
        /** The unique ID used to identify each action.  The ActionID corresponds to the index of where the action is stored in Actions_Container within the Simulator.
        @sa Simulator::Actions_Container
        */
        size_t ActionID;
    
        /** Contains the ActionIDs of all the actions whose propensities depend on parts affected by the action.  If an action depends on a lazy-update part consumed or produced by this action and it does not depend on any immediate update parts affected by the action, then its ActionID is not contained in this vector.  In other words, this vector only contains the ActionIDs of actions whose propensities need to be updated immediately.
        @sa Action::ActionID
        @sa Part::LazyUpdate
        */
        std::vector<size_t> DependentActions_ImmediateUpdate_ActionIDs_Container;
    
        /** This is the current propensity of the action.  It used to determine when the action occurs.  A large propensity means an action will likely occur soon.        
        */
        double Current_Propensity;
    
        /** The muParser Parser object stores the parsed expression used to calculate the propensity. 
        */
        mu::Parser PropensityFunction;
    
        /** This vector contains Boost shared_ptrs to Parts that are either consumed or produced by the action.  The order of pointers to the Parts corresponds to the order of stoichiometry 
            coefficients in the Stoichiometry_Container.
        @sa Part
        @sa Action::Stoichiometry_Container
        */
        std::vector< boost::shared_ptr<Part> > PartsAffected_Container;
        
        /** This vector contains the stoichometry of the action.  The order of these stoichiometry coefficients corresponds to the order of the pointers in the PartsAffected_Container.  The entries within the Stoichiometry_Container are doubles for two reasons.  First and foremost to avoid excessive casting when calculating an action's propensity.  Second, there is no reason why stoichiometry can't be a decimal values, so long as any propensities that are affected by a decimal stoichiometry value can be calculated.  The value is typically a positive or negative integer, because parts usually exist as discrete units.
        */
        std::vector<double> Stoichiometry_Container;
};


#endif
