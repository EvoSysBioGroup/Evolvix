//
//  Action.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Action.h"
Action::Action() : ActionID(-1) {
    Current_Propensity = 0;
    //nCr is in Defined_Propensity_Functions.h
    PropensityFunction.DefineFun("nCr", nCr, false);
}

Action::Action(const uint64_t ActionID_vpar) : ActionID(ActionID_vpar) {
    Current_Propensity = 0;
    PropensityFunction.DefineFun("nCr", nCr, false);
}



Action::~Action() {}

void Action::Execute(PropensitiesToUpdate_stack_type& PropensitiesToUpdate_stack_rpar, LazyUpdateFlags_type& LazyUpdateFlags_rpar, bool& LazyUpdateWillOccur_flag_rpar) {
    //applies the stoichiometry to all of the parts involved in the action
    //all of the arguments passed into AddToCounter, besides Stoichiometry[i], are passed to the part just in case it is time for a lazy update
    //the action does know or care which parts are lazy update parts, it just lets the parts handle it
    for(uint64_t i = 0; i < PartsAffected_Container.size(); i++) {
        PartsAffected_Container[i]->AddToCounter(Stoichiometry_Container[i], PropensitiesToUpdate_stack_rpar, LazyUpdateFlags_rpar, LazyUpdateWillOccur_flag_rpar);
    }
}

//MASS ACTION PROPENSITY
/*
double Action::UpdatePropensity() {
    //calculates the mass-action propensity
    //the propensity is the product of nCr(partCounter, stoichiometry) for each part
    double Propensity_temp = 1;
    double Propensity_Old = Current_Propensity;
    double n;
    double r;
    
    for(uint64_t i = 0; i < NumberOfPartsConsumed; i++) {
        n = PartsAffected_Container[i]->Get_Counter();
        
        //checks that there are enough of each part for the action to occur
        if(n < -Stoichiometry_Container[i]) {
            Current_Propensity = 0;
            return -Propensity_Old;
        }
        
        r = 1;
        
        for(int j = 1; j <= -Stoichiometry_Container[i]; j++) {
            Propensity_temp *= n-- / r++;
        }
    }
    Current_Propensity = Rate * Propensity_temp;
    return Current_Propensity - Propensity_Old;
}*/

double Action::UpdatePropensity() {
    double Propensity_Old = Current_Propensity;
    Current_Propensity = PropensityFunction.Eval();
    return Current_Propensity - Propensity_Old;
}

uint64_t Action::Get_ActionID() const {
    return ActionID;
}

void Action::Set_ActionID(const uint64_t ActionID_vpar) {
    ActionID = ActionID_vpar;
}

double Action::Get_Current_Propensity() const {
    return Current_Propensity;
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

void Action::Add_PartAffected(const boost::shared_ptr<Part>& Part_ptr_rpar) {
    PartsAffected_Container.push_back(Part_ptr_rpar);
}

mu::Parser& Action::Get_PropensityFunction() {
    return PropensityFunction;
}

const std::vector<uint64_t>& Action::Get_DependentActions_ImmediateUpdate_ActionIDs() const {
    return DependentActions_ImmediateUpdate_ActionIDs_Container;
}
