//
//  Simulator.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Simulator.h"

Simulator::Simulator() : Uniform_Random_Number_Generator(MersenneGenerator, Uniform_Distribution) {
    Clear();
    
    //if we create two or more Simulator objects with a second of each other, then they might have the same seed.  How we handle seeding needs to take into 
    //account how often we create Simulator objects.
    MersenneGenerator.seed(std::clock());
}

Simulator::~Simulator() {}


//we assume that the PartIDs and ActionIDs are in the correct order (0...n) in their respective multi-index containers
//not only are they in the correct order, starting with 0, the IDs must not skip numbers
void Simulator::Initialize(const Evolvix_Internal_Representation& Evolvix_Internal_Representation_rpar) {
    //for each part in the multi-index container, we create and initialize a corresponding SDM Part object
    
    Add_Parts(Evolvix_Internal_Representation_rpar.Parts);
    
    /*Parts_Container[0]->Set_LazyUpdate_RelativeTolerance(.01);
    Parts_Container[0]->Set_Lazy_Update(true);
    Parts_Container[0]->Add_DependentAction_ActionID(0);
    PropensitiesToUpdate_LazyUpdateFlags_Container.resize(1);
    PropensitiesToUpdate_LazyUpdateFlags_Container.reset();
    */
    
    //for each action in the multi-index container, we create and initialize a corresponding SDM Action object
    Add_Actions(Evolvix_Internal_Representation_rpar.Actions);
    
    
    //initializes Parts_Affected_Container and Stoichiometry_Container within each Action
    Add_Links_Action_To_Part(Evolvix_Internal_Representation_rpar.Links_Action_To_Part);
    
    Determine_Dependencies(Evolvix_Internal_Representation_rpar.Links_Action_To_Part);
    
    Setup_Propensity_Functions(Evolvix_Internal_Representation_rpar.Parts);
    
    //calculate all of the intitial propensities and intialize Sorted_ActionsIDs_Container
    for(size_t i = 0; i < Actions_Container.size(); i++) {
        SortedActionIDs_Container.push_back(i);
        Actions_Container[i]->UpdatePropensity();
    }  
    
    //the last thing done should be to update Total_Propensity
    for(size_t i = 0; i < Actions_Container.size(); i++) {
        Total_Propensity += Actions_Container[i]->Get_Current_Propensity();
    }
    //will need to add more code here once we work in lazy updating
}

void Simulator::Start(TimeSeries_Counts_Manager& TSM_rpar) {
    /*The SDM algorithm decides which action is next by summing propensities and then deciding on the ActionID of the next action.  If there is a substantial 
    error in the floating point math, then the algorithm could produce an action ID of an action that does not actually exist.  This flag is set to false if the 
    ActionID is invalid.  If the flag is set to false, then Anaylyze recalculates all of the actions' propensities and then Total_Propensity.  If the Start() once again provides an invalid ActionID for the next action, then Global_Time_Current stays at its current value the while loop within Start starts over (ie we draw new random numbers for determining the next action and the time of the next action).
     */
    bool ActionID_IsValid_flag;
    
    /**If ActionID_IsValid is set to false, then Start() recalculates every action's propensity and then Total_Propensity.  Just before recalculating all of the propensities, this flag is set to true, and Start() re-determines the ActionID of the next action.  If the chosen ActionID is still invalid after trying again, then the code sees that this flag is set to true and draws a different random number.
    */
    bool Retried_Calculating_Propensities_flag;
    
    size_t SortedActionIDs_IndexOfNextAction;    
    double Propensity_PartialSum;    
    double random_temp;    
    size_t temp_swap;
    
    double Number_Of_Actions = 0;
    clock_t Start_Time = clock();

    while(Time_Current < Time_Stop) {
        TSM_rpar.Report_Requested_Counts(Time_Current);
        
        //checks to make sure that Total_Propensity is not 0.  If it is 0, then the reactions stopped or there were round-off errors when updating Total_Propensity.  It is also possible that TotalPropensity drops below 0 due to round-off errors.
        //Before exiting, the code checks that Total_Propensity is in fact 0 by recalculating it.
        //It is important that it is not 0, because we divide by Total_Propensity within this method.
        //Chose some small number to compare Total_Propensity to just in case round-offs left Total_Propensity near 0 but not at 0.
        if(Total_Propensity <= .001) {
            Total_Propensity = 0;
            for(size_t i = 0; i < Actions_Container.size(); i++) {
                Total_Propensity += Actions_Container[i]->Get_Current_Propensity();
            }
            if(Total_Propensity == 0) {
                Time_Current = Time_Stop;
                TSM_rpar.Report_Requested_Counts(Time_Current);
                break;
            }
        }
        
        //Now the code finds which reaction is next
        //Set SortedActionIDs_IndexOFNextAction to -1 so the while loop will exit with the correct ActionID_OfNextAction
        //It is the index of the ActionID contained within SortedActionIDs_Container that corresponds with the next Action that will occur
        
        ActionID_IsValid_flag = false;
        
        Retried_Calculating_Propensities_flag = false;
        
        random_temp = Uniform_Random_Number_Generator() * Total_Propensity;
        
        while(ActionID_IsValid_flag == false) {
            SortedActionIDs_IndexOfNextAction = -1;
            Propensity_PartialSum = 0;

            while(Propensity_PartialSum < random_temp ) {
                SortedActionIDs_IndexOfNextAction++;
                
                if(SortedActionIDs_IndexOfNextAction < Actions_Container.size()) {
                    Propensity_PartialSum += Actions_Container[SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction]]->Get_Current_Propensity();
                }
            }
            //checks if SortedActionIDs_IndexOfNextAction is valid
            //if it isn't the problem may be that too many math errors accumulated in the total propensity, so that gets recalculated
            if(SortedActionIDs_IndexOfNextAction < Actions_Container.size()) {
                ActionID_IsValid_flag = true;
            } else if(Retried_Calculating_Propensities_flag == false) {
                    Retried_Calculating_Propensities_flag = true;
                
                    Total_Propensity = 0;
                
                    for(size_t i = 0; i < Actions_Container.size(); i++) {
                        Actions_Container[i]->UpdatePropensity();
                        Total_Propensity += Actions_Container[i]->Get_Current_Propensity();
                }
            } else if(Retried_Calculating_Propensities_flag == true) {
                //enter this statement if the action ID is invalud and we already retried recalculating propensities
                //we redraw a new random number for picking which action occurred
                random_temp = Uniform_Random_Number_Generator() * Total_Propensity;
                Retried_Calculating_Propensities_flag = false;
            }
            
            //the action ID may not be valid at this point
            //if it isn't valid, then propensity partial sum is reset back to 0 and we try again
        }
        
        if(ActionID_IsValid_flag) {
            //Calculate the time to the next action and add that time to Time_Current
            //The time to the next reaction ~Exp(Total_Propensity)
            //Time_Current may exceed Time_Stop.  We can restructure the code a bit to avoid this, but it's not really a problem if it goes a bit over.
            
            //need to assign Time_Current to Time_PreviousTimeStep before updating Time_Current
            Time_PreviousTimeStep = Time_Current;
            Time_Current += -log(Uniform_Random_Number_Generator())/Total_Propensity;
            
            Actions_Container [ SortedActionIDs_Container [ SortedActionIDs_IndexOfNextAction ] ]
                        ->Execute ( PropensitiesToUpdate_ActionIDs_Container, 
                                    PropensitiesToUpdate_LazyUpdateFlags_Container, 
                                    LazyUpdateWillOccur_flag)
            ;
            UpdatePropensities(SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction]);
            
            //swap the ActionsIDs in SortedActionIDs_Container
            if(SortedActionIDs_IndexOfNextAction != 0) {
                temp_swap = SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction];
                SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction] = SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction - 1];
                SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction - 1] = temp_swap;
            }
        }
        
        ++Number_Of_Actions;
    }
    
    std::cout << fixed <<  "Actions per second: " << double(Number_Of_Actions * CLOCKS_PER_SEC / (clock() - Start_Time));
}

void Simulator::PrepareForPause() {}

void Simulator::Finalize() {}

double Simulator::Get_Progress() const {
    if(Time_Stop > 0) {
        return Time_Current/Time_Stop;
    } else {
        return 0;
    }
}

double Simulator::Get_Time_Current() const {
    return Time_Current;
}

void Simulator::Set_Time_Current(const double Time_Current_vpar) {
    Time_Current = Time_Current_vpar;
}

void Simulator::Set_Time_Stop(const double Time_Stop_vpar) {
    if(Time_Stop_vpar >= 0) {
        Time_Stop = Time_Stop_vpar;
    }
}

double Simulator::Get_Time_Stop() const {
    return Time_Stop;
}

double Simulator::Get_Part_Count(const size_t PartID_vpar) const {
    return Parts_Container[PartID_vpar]->Get_Count();
}

double Simulator::Get_Part_Count_PreviousTimeStep(const size_t PartID_vpar) const {
    return Parts_Container[PartID_vpar]->Get_Count_PreviousTimeStep();
}

double Simulator::Get_Interpolated_Time(const size_t PartID_vpar, const double Part_Count_vpar) {
    return Time_Current;
}

double Simulator::Get_Interpolated_Count(const size_t Part_ID_vpar, const double Time_vpar) {
    return Parts_Container[Part_ID_vpar]->Get_Count_PreviousTimeStep();
}

const std::vector< boost::shared_ptr<Action> >& Simulator::Get_Actions_Container() const {
    return Actions_Container;
}

const std::vector< boost::shared_ptr<Part> >& Simulator::Get_Parts_Container() const {
    return Parts_Container;
}

const PropensitiesToUpdate_stack_type& Simulator::Get_PropensitiesToUpdate_ActionIDs() const {
    return PropensitiesToUpdate_ActionIDs_Container;
}

const LazyUpdateFlags_type& Simulator::Get_PropensitiesToUpdate_LazyUpdateFlags() const {
    return PropensitiesToUpdate_LazyUpdateFlags_Container;
}

double Simulator::Get_Total_Propensity() const {
    return Total_Propensity;
}

const std::vector<size_t>& Simulator::Get_SortedActionIDs() const {
    return SortedActionIDs_Container;
}

bool Simulator::Get_LazyUpdateWillOccur_flag() const {
    return LazyUpdateWillOccur_flag;
}

void Simulator::Clear() {
    Set_Time_Current(0);
    Simulator::Set_Time_Stop(0);
    Actions_Container.clear();
    Parts_Container.clear();
    
    for(size_t i = 0; i < PropensitiesToUpdate_ActionIDs_Container.size(); i++) {
        PropensitiesToUpdate_ActionIDs_Container.pop();
    }
    
    PropensitiesToUpdate_LazyUpdateFlags_Container.clear();
    Total_Propensity = 0;
    SortedActionIDs_Container.clear();
    LazyUpdateWillOccur_flag = false;
}

void Simulator::UpdatePropensities(size_t ActionThatOccurred_ActionID) {
    //the action that occurred is contained within its own dependent actions
    std::vector<size_t> PropensitiesToUpdate_ActionIDs_ImmediateUpdate = Actions_Container[ActionThatOccurred_ActionID]->Get_DependentActions_ImmediateUpdate_ActionIDs();
    //check the LazyUpdateWillOccur_flag so we can avoid checking LazyUpdate flags when updating the immediate update propensities
    size_t ActionID_ToUpdate;
    
    if(LazyUpdateWillOccur_flag) {
        LazyUpdateWillOccur_flag = false;
        //check each immediate update dependent action to see if it's already in the PropensitiesToUpdate_ActionsIDs_container stack
        //if it is in the stack, we don't update it yet
        //if it is not in the stack, then we update its propensity
        for(size_t i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate.size(); i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_ImmediateUpdate[i];
            if(PropensitiesToUpdate_LazyUpdateFlags_Container[ActionID_ToUpdate] == 0) {
                Total_Propensity += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
            }
        }
        //finished updating all the propensities of immediate update actions that are not in the PropensitiesToUpdate_ActionIDs_Container stack
        //now we need to update all the propensities of actions that are in the stack
        size_t InitialSizeOfStack = PropensitiesToUpdate_ActionIDs_Container.size();
        for(size_t i = 0; i < InitialSizeOfStack; i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_Container.top();
            PropensitiesToUpdate_ActionIDs_Container.pop();
            PropensitiesToUpdate_LazyUpdateFlags_Container[ActionID_ToUpdate] = 0;
            Total_Propensity += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
        }
        //the stack should now be empty and all of the actions have their propensities updated
        
    } else {
        //If there is no lazy update, then we just need to update the propensities of the immediate update actions.  The stack should be empty because there was no lazy update.
        for(size_t i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate.size(); i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_ImmediateUpdate[i];
            Total_Propensity += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
        }
    }
}

void Simulator::Add_Parts(const EvolvixModel__Parts_Container_type& EvolvixModel__Parts_Container_rpar) {
    
    //gets window into the multindex container of parts by ID
    const Parts_ByPartID_type& Parts_ByPartID_ref = EvolvixModel__Parts_Container_rpar.get<0>();
    
    for(EvolvixModel__Parts_Container_type::iterator CurrentPart_Iterator = Parts_ByPartID_ref.begin(); 
        CurrentPart_Iterator != Parts_ByPartID_ref.end(); 
        CurrentPart_Iterator++) {
        
        Parts_Container.push_back(boost::shared_ptr<Part>(new Part));
        
        Parts_Container.back()->Set_PartID(CurrentPart_Iterator->PartID);
        
        Parts_Container.back()->Set_Count(CurrentPart_Iterator->Count_Global_Current);
    }
}

//first we create all of the Actions and then add their pointers to Actions_Container
//then we initialize their ActionIDs and PropensityFunctions
void Simulator::Add_Actions(const EvolvixModel__Actions_Container_type&
                            EvolvixModel__Actions_Container_rpar) {
    
    const Actions_ByActionID_type& Actions_ByActionID_ref = EvolvixModel__Actions_Container_rpar.get<0>();
    
    for(EvolvixModel__Actions_Container_type::iterator CurrentAction_Iterator = Actions_ByActionID_ref.begin();
        CurrentAction_Iterator != Actions_ByActionID_ref.end();
        CurrentAction_Iterator++) {
        
        Actions_Container.push_back(boost::shared_ptr<Action>(new Action(CurrentAction_Iterator->ActionID)));
        
        Actions_Container.back()->Get_PropensityFunction().SetExpr(CurrentAction_Iterator->Law_MathFormula_AdaptedForThisAction);
    }
} 

//first we have to check to make sure there are some actions to process
//then we can initialize Parts_Affected_Container and Stoichiometry container by going
//through every Link_Action_To_Part
void Simulator::Add_Links_Action_To_Part(const EvolvixModel__Links_Action_To_Part_Container_type& EvolvixModel__Links_Action_To_Part_Container_rpar) {

    const Links_Action_To_Part_ByLinkID_type& Links_Action_To_Part_ByLinkID_ref = EvolvixModel__Links_Action_To_Part_Container_rpar.get<0>();

    for(EvolvixModel__Links_Action_To_Part_Container_type::iterator CurrentLink_Iterator = Links_Action_To_Part_ByLinkID_ref.begin();
        CurrentLink_Iterator != Links_Action_To_Part_ByLinkID_ref.end();
        CurrentLink_Iterator++) {
        
        //We don't process the link if the sign is 0, because this means that the Action does not alter the number of the part present in the system
        if(CurrentLink_Iterator->Stoichiometry_Sign != 0) {
            //create a reference to the action that the link refers to so the code is more readable
            Action& Current_SDM_Action = *Actions_Container[CurrentLink_Iterator->ActionID];
            Current_SDM_Action.Add_PartAffected(Parts_Container[CurrentLink_Iterator->PartID]);
            
            if(CurrentLink_Iterator->Stoichiometry_Sign > 0) {
                Current_SDM_Action.Add_Stoichiometry(CurrentLink_Iterator->Stoichiometry_Magnitude);
            } else {
                Current_SDM_Action.Add_Stoichiometry(-(CurrentLink_Iterator->Stoichiometry_Magnitude));
            }
        }
    }
}

/* Construct the list of dependent actions for each action by finding every action that uses a part affected by the action we are constructing the depedency vector for.  In other words, we go through each Part affected by Action "A" and find all the Actions that use one of the parts.  We can keep track of which actions are already added to an Action's dependent action vector by using a bitset as flags.  We flip the bit at the index corresponding to the ActionID of the dependent Action.  If a bit is 1, then it's in the list.  If it's 0, then it's not currently in the list.  After going through every action that may be dependent on the action in question, we reset all the bits back to 0.
*/
void Simulator::Determine_Dependencies(const EvolvixModel__Links_Action_To_Part_Container_type& EvolvixModel__Links_Action_To_Part_Container_rpar) {
    
    boost::dynamic_bitset<> AddedDependentActions_Flags_Container;
    AddedDependentActions_Flags_Container.resize(Actions_Container.size());
    
    size_t Current_PartAffectedID;
    
    //this for loop goes through every Action in Actions_Container
    for(size_t Current_ActionID = 0;
        Current_ActionID < Actions_Container.size();
        Current_ActionID++) {
        
        //need to reset before adding dependent actions to an action's DependentActions_ImmediateUpdate_Container
        AddedDependentActions_Flags_Container.reset();
        
        //this for loop goes through every Part in Parts_Affected within Current_SDM_Action
        for(size_t Current_PartAffected_Index = 0; 
            Current_PartAffected_Index < Actions_Container[Current_ActionID]->Get_PartsAffected().size(); 
            Current_PartAffected_Index++) {
            
            Current_PartAffectedID = Actions_Container[Current_ActionID]->Get_PartsAffected()[Current_PartAffected_Index]->Get_PartID();
            
            if(Parts_Container[Current_PartAffectedID]->IsLazyUpdated()) {
                continue;
            }
            
            //now we find every Action with a link to Current_PartAffectedID
            //we only add the Action to the list of dependent actions if the link's stoichiometry sign is -1 or 0.
            
            /*set up this structure to hold the iterators that point to the first and the last links in EvolvixModel__Links_Action_To_Part_Container_type whose PartID is equal to Current_PartAffectedID
            */
            std::pair<EvolvixModel__Links_Action_To_Part_Container_type::nth_index<2>::type::iterator, 
            EvolvixModel__Links_Action_To_Part_Container_type::nth_index<2>::type::iterator>
            First_And_Last_Links_Iterators = 
            EvolvixModel__Links_Action_To_Part_Container_rpar.get<2>().equal_range(Current_PartAffectedID);
            
            //go through each of the links that whose Part ID equals Current_PartAffectedID
            for(;
                First_And_Last_Links_Iterators.first != First_And_Last_Links_Iterators.second; 
                First_And_Last_Links_Iterators.first++) {
                
                /*check that the possibly dependent action either uses or is modified by the part
                 If the part is produced, then the action is not dependent (hence we don't add the action if Stoichiometry_Sign == 0
                 It's ok if the possibly dependent action is the same action we are currently build DependentActions_Immediate_Container for
                 an action is dependent on itself, so it makes sense.  We also check to make sure that the action was not already added to the 
                 vector of dependent actions.
                */
                if(First_And_Last_Links_Iterators.first->Stoichiometry_Sign != 0 && AddedDependentActions_Flags_Container[First_And_Last_Links_Iterators.first->ActionID] == 0) {
                    size_t DependentAction_ActionID = First_And_Last_Links_Iterators.first->ActionID;
                    Actions_Container[Current_ActionID]->Add_DependentAction_ActionID_ImmediateUpdate(DependentAction_ActionID);
                    AddedDependentActions_Flags_Container[DependentAction_ActionID] = 1;
                }
            }
        }
    }
}

void Simulator::Setup_Propensity_Functions(const EvolvixModel__Parts_Container_type& EvolvixModel__Parts_Container_rpar) {
    //get a reference to an iterator that goes through all of the parts in the model by ID
    const Parts_ByPartID_type& Parts_ByPartID_ref = EvolvixModel__Parts_Container_rpar.get<0>();
    
    //go through each action in the system
    for(size_t i = 0; i < Actions_Container.size(); i++) {
        Action& the_action = *Actions_Container[i];

        mu::varmap_type variables;
        
        //this is the first time we try to parse the function with muParser so we may get errors here
        try {
            variables = the_action.Get_PropensityFunction().GetUsedVar();
        } catch(mu::Parser::exception_type& e) {
            std::cout << "Message: " << e.GetMsg() << std::endl;
            std::cout << "Formula: " << e.GetExpr() << std::endl;
            std::cout << "Token: " << e.GetToken() << std::endl;
            std::cout << "Position: " << e.GetPos() << std::endl;
            std::cout << "Error Code: " << e.GetCode() << std::endl;
        }
        
        if(!variables.empty()) {
            mu::varmap_type::const_iterator Current_Variable_iterator = variables.begin();
            //go through each variable in the expression
            for(; Current_Variable_iterator != variables.end(); Current_Variable_iterator++) {
                
                //go through each part till we find a match
                for(EvolvixModel__Parts_Container_type::iterator CurrentPart_Iterator = Parts_ByPartID_ref.begin(); 
                    CurrentPart_Iterator != Parts_ByPartID_ref.end();
                    CurrentPart_Iterator++) {
                    
                    //search through the part multindex container by name, then query and use the part ID
                    if(Current_Variable_iterator->first == CurrentPart_Iterator->Part_UserName) {
                        Actions_Container[i]->Get_PropensityFunction().DefineVar(Current_Variable_iterator->first, Parts_Container[CurrentPart_Iterator->PartID]->Get_Count_ptr());  
                        //skip to the next variable in the expression
                        break;
                    }
                }
            }
        }
    }
}







