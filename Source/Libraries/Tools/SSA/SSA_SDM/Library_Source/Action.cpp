//
//  Action.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Action.h"
/*Action& Action::operator=(Action& Action_rpar) {
    ActionID = Action_rpar.Get_ActionID();
    DependentActions_ActionIDs_ImmediateUpdate_Container = *(Action_rpar.Get_DependentActions_ActionIDs_Container_ptr());
    Propensity_Current = Action_rpar.Get_Propensity_Current();
    PropensityFunction = Action_rpar.Get_PropensityFunction();
    PartsAffected_Container = Action_rpar.Get_PartsAffected_Container();
    Stoichiometry_Container = Action_rpar.Get_Stoichiometry_Container();
    PartsConsumed_Container = Action_rpar.Get_PartsConsumedContainer();
    return *this;
}*/

/** The default constructor sets PropensityCurrent to 0 and sets ActionID to NextID_static.  It also increments NextID_static.
@sa PropensityCurrent
@sa ActionID
@sa NextID_static
*/
Action::Action() : ActionID(-1) {
    Propensity_Current = 0;
}

Action::~Action() {}

void Action::Execute(PropensitiesToUpdate_stack_type& PropensitiesToUpdate_stack_rpar, LazyUpdateFlags_type& LazyUpdateFlags_rpar, bool& LazyUpdateOccurred_flag_rpar) {
    //applies the stoichiometry to all of the parts involved in the action
    //all of the arguments passed into AddToCounter, besides Stoichiometry[i], are passed to the part just in case it is time for a lazy update
    //the action does know or care which parts are lazy update parts, it just lets the parts handle it
    for(int i = 0; i < PartsAffected_Container.size(); i++) {
        PartsAffected_Container[i]->AddToCounter(Stoichiometry_Container[i], PropensitiesToUpdate_stack_rpar, LazyUpdateFlags_rpar, LazyUpdateOccurred_flag_rpar);
    }
}

//MASS ACTION PROPENSITY
/*
double Action::UpdatePropensity() {
    //calculates the mass-action propensity
    //the propensity is the product of nCr(partCounter, stoichiometry) for each part
    double Propensity_temp = 1;
    double Propensity_Old = Propensity_Current;
    double n;
    double r;
    
    for(int i = 0; i < NumberOfPartsConsumed; i++) {
        n = PartsAffected_Container[i]->Get_Counter();
        
        //checks that there are enough of each part for the action to occur
        if(n < -Stoichiometry_Container[i]) {
            Propensity_Current = 0;
            return -Propensity_Old;
        }
        
        r = 1;
        
        for(int j = 1; j <= -Stoichiometry_Container[i]; j++) {
            Propensity_temp *= n-- / r++;
        }
    }
    Propensity_Current = Rate * Propensity_temp;
    return Propensity_Current - Propensity_Old;
}*/

double Action::UpdatePropensity() {
    double Propensity_Old = Propensity_Current;
    Propensity_Current = PropensityFunction.Eval();
    return Propensity_Current - Propensity_Old;
}

void Action::Set_ActionID(uint64_t ActionID_vpar) {
    ActionID = ActionID_vpar;
}

uint64_t Action::Get_ActionID() const {
    return ActionID;
}

double Action::Get_Propensity_Current() const {
    return Propensity_Current;
}

const std::vector< boost::shared_ptr<Part> >& Action::Get_PartsAffected() const {
    return PartsAffected_Container;
}

const std::vector<double>& Action::Get_Stoichiometry() const {
    return Stoichiometry_Container;
}

void Action::Add_DependentAction_ActionID_ImmediateUpdate(uint64_t ActionIDToAdd_vpar) {
    DependentActions_ImmediateUpdate_ActionIDs_Container.push_back(ActionIDToAdd_vpar);
}

void Action::Add_Stoichiometry(double StoichiometryToAdd_vpar) {
    Stoichiometry_Container.push_back(StoichiometryToAdd_vpar);
}

void Action::Add_PartAffected(const boost::shared_ptr<Part>& Part_ptr_vpar) {
    PartsAffected_Container.push_back(Part_ptr_vpar);
}

void Action::Set_PropensityFunction(const mu::Parser& MuParser_vpar) {
    PropensityFunction = MuParser_vpar;
}

const std::vector<uint64_t>& Action::Get_DependentActions_ActionIDs_Container() const {
    return DependentActions_ImmediateUpdate_ActionIDs_Container;
}
