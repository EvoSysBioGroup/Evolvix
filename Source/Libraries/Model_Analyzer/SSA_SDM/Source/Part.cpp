//
//  Part.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Part.h"
Part::Part() {
    PartID = -1;
    LazyUpdate = false;
    LazyUpdate_RelativeTolerance = 0;
    Count = 0;
    LazyUpdate_AccumulatedChange = 0;
    LazyUpdate_AccumulatedChangeThreshold = 0;
}

Part::~Part() {}

void Part::AddToCount(const double NumberToAdd_vpar, PropensitiesToUpdate_stack_type&
                        PropensitiesToUpdate_stack_rpar,
                        LazyUpdateFlags_type& LazyUpdateFlags_rpar, 
                        bool& LazyUpdateWillOccur_Flag_rpar) {
    //Count_Previous needs to be assigned the value of Count before NumberToAdd_vpar is added to Count.
    Count_PreviousTimeStep = Count;
    Count += NumberToAdd_vpar;
    
    //we enter this statement whether or not it is time for a lazy update
    if(LazyUpdate) {
        LazyUpdate_AccumulatedChange += NumberToAdd_vpar;
        
        //we enter the following statement if it is time for a lazy update
        if(LazyUpdate_AccumulatedChange > LazyUpdate_AccumulatedChangeThreshold || 
            LazyUpdate_AccumulatedChange < -LazyUpdate_AccumulatedChangeThreshold) {
            LazyUpdateWillOccur_Flag_rpar = true;
            LazyUpdate_AccumulatedChange = 0;
            LazyUpdate_AccumulatedChangeThreshold = Count * LazyUpdate_RelativeTolerance;

            //since it is time for a lazy update, we go through all of the part's dependent actions.  If the action's corresponding lazy update flag in LazyUpdateFlags is set to 0, then we know that the action's ActionID is not in PropensitiesToUpdate_stack.  If the flag is set to 1, then we know that the action's ActionID is already in the stack, so we don't need to add it to the stack.
            size_t ActionID_Current;
            for(size_t i = 0; i < DependentActions_ActionIDs_Container.size(); i++) {
                ActionID_Current = DependentActions_ActionIDs_Container[i];
                if(LazyUpdateFlags_rpar[ActionID_Current] == 0) {
                    LazyUpdateFlags_rpar[ActionID_Current] = 1;
                    PropensitiesToUpdate_stack_rpar.push(ActionID_Current);
                }
            }
        }
    }
}

void Part::Set_PartID(const size_t PartID_vpar) {
    PartID = PartID_vpar;
}

size_t Part::Get_PartID() const {
    return PartID;
}

void Part::Set_Count(const double Count_vpar) {
    Count = Count_vpar;
}

double Part::Get_Count() const {
    return Count;
}

void Part::Set_Lazy_Update(const bool Lazy_Update_vpar) {
    LazyUpdate = Lazy_Update_vpar;
}

void Part::Set_Count_PreviousTimeStep(const double Count_PreviousTimeStep_vpar) {
    Count_PreviousTimeStep = Count_PreviousTimeStep_vpar;
}

double Part::Get_Count_PreviousTimeStep() const { 
    return Count_PreviousTimeStep;
}

double* Part::Get_Count_ptr() {
    return &Count;
}

double Part::Get_LazyUpdate_RelativeTolerance() const {
    return LazyUpdate_RelativeTolerance; 
}

void Part::Set_LazyUpdate_RelativeTolerance(const double LazyUpdate_RelativeTolerance_vpar) {
    if(LazyUpdate_RelativeTolerance_vpar >= 0) {
        LazyUpdate_RelativeTolerance = LazyUpdate_RelativeTolerance_vpar;
    }
}

void Part::Add_DependentAction_ActionID(const size_t ActionID_vpar) {
    DependentActions_ActionIDs_Container.push_back(ActionID_vpar);
}

const std::vector<size_t>& Part::Get_DependentActions_ActionIDs() const {
    return DependentActions_ActionIDs_Container;
}

bool Part::IsLazyUpdated() const {
    return LazyUpdate;
}