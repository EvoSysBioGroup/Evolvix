//
//  Simulator.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Simulator.h"

Simulator::Simulator() : Uniform_Random_Number_Generator(MersenneGenerator, Uniform_Distribution) {
    Time_Current = 0;
    Time_Stop = 0;
    
    //if we create two or more Simulator objects with a second of each other, then they might have the same seed.  How we handle seeding needs to take into 
    //account how often we create Simulator objects.
    MersenneGenerator.seed((int)time(0));
}

Simulator::~Simulator() {}


//we assume that the PartIDs and ActionIDs are in the correct order (0...n) in their respective multi-index containers
//not only are they in the correct order, starting with 0, the IDs must not skip numbers
void Simulator::Initialize(const Evolvix_Parsed_Model& Evolvix_Parsed_Model_rpar) throw(SDM_Exception_Initialize) {
    try {
        //for each part in the multi-index container, we create and initialize a corresponding SDM Part object
        Add_Parts(Evolvix_Parsed_Model_rpar.Parts);
        
        
        //for each action in the multi-index container, we create and initialize a corresponding SDM Action object
        Add_Actions(Evolvix_Parsed_Model_rpar.Actions);
        
        
        //initializes Parts_Affected_Container and Stoichiometry_Container within each Action
        Add_Links_Action_To_Part(Evolvix_Parsed_Model_rpar.Links_Action_To_Part);
    } catch (SDM_Exception_Initialize& Initialize_Exception) {
        //resets the Simulator object to its initial values
        Clear();
        throw Initialize_Exception;
    }
        
    //calculate all of the intitial propensities and intialize Sorted_ActionsIDs_Container
    for(int i = 0; i < Actions_Container.size(); i++) {
        SortedActionIDs_Container.push_back(i);
        Actions_Container[i]->UpdatePropensity();
    }  
    
    //the last thing done should be to update Propensity_Total
    for(int i = 0; i < Actions_Container.size(); i++) {
        Propensity_Total += Actions_Container[i]->Get_Propensity_Current();
    }
 
    
    //will need to add more code here once we work in lazy updating
    
    
    
    
/*
    //TEN ACTIONS
    boost::shared_ptr<Action> action0_ptr(new Action);
    boost::shared_ptr<Action> action1_ptr(new Action);
    boost::shared_ptr<Action> action2_ptr(new Action);
    boost::shared_ptr<Action> action3_ptr(new Action);
    boost::shared_ptr<Action> action4_ptr(new Action);
    boost::shared_ptr<Action> action5_ptr(new Action);
    boost::shared_ptr<Action> action6_ptr(new Action);
    boost::shared_ptr<Action> action7_ptr(new Action);
    boost::shared_ptr<Action> action8_ptr(new Action);
    boost::shared_ptr<Action> action9_ptr(new Action);
    Actions_Container.push_back(action0_ptr);
    Actions_Container.push_back(action1_ptr);
    Actions_Container.push_back(action2_ptr);
    Actions_Container.push_back(action3_ptr);
    Actions_Container.push_back(action4_ptr);
    Actions_Container.push_back(action5_ptr);
    Actions_Container.push_back(action6_ptr);
    Actions_Container.push_back(action7_ptr);
    Actions_Container.push_back(action8_ptr);
    Actions_Container.push_back(action9_ptr);
    
    boost::shared_ptr<Part> part0_ptr(new Part());
    boost::shared_ptr<Part> part1_ptr(new Part());
    boost::shared_ptr<Part> part2_ptr(new Part());
    boost::shared_ptr<Part> part3_ptr(new Part());
    boost::shared_ptr<Part> part4_ptr(new Part());
    boost::shared_ptr<Part> part5_ptr(new Part());
    boost::shared_ptr<Part> part6_ptr(new Part());
    boost::shared_ptr<Part> part7_ptr(new Part());
    boost::shared_ptr<Part> part8_ptr(new Part());
    boost::shared_ptr<Part> part9_ptr(new Part());
    boost::shared_ptr<Part> part10_ptr(new Part());
    part0_ptr->Set_Counter(500);
    part1_ptr->Set_Counter(500);
    part2_ptr->Set_Counter(500);
    part3_ptr->Set_Counter(500);
    part4_ptr->Set_Counter(500);
    part5_ptr->Set_Counter(500);
    part6_ptr->Set_Counter(500);
    part7_ptr->Set_Counter(500);
    part8_ptr->Set_Counter(500);
    part9_ptr->Set_Counter(500);
    part10_ptr->Set_Counter(500);
    Parts_Container.push_back(part0_ptr);
    Parts_Container.push_back(part1_ptr);
    Parts_Container.push_back(part2_ptr);
    Parts_Container.push_back(part3_ptr);
    Parts_Container.push_back(part4_ptr);
    Parts_Container.push_back(part5_ptr);
    Parts_Container.push_back(part6_ptr);
    Parts_Container.push_back(part7_ptr);
    Parts_Container.push_back(part8_ptr);
    Parts_Container.push_back(part9_ptr);
    Parts_Container.push_back(part10_ptr);
    
    double NumberOfH20 = 50000;
    double NumberOfATP = 50000;
    //END OF TEN ACTIONS
    
    //this needs to be applied to every system and must be before we add H20 and ATP to Parts_Container
    for(int i = 0; i < Parts_Container.size() - 1; i++) {
        Parts_Container[i]->Add_DependentAction_ActionID(i);
    }
 */   
 /*   
    //WITH LAZY UPDATE
    boost::shared_ptr<Part> H20_ptr(new Part(NumberOfH20, .001));
    Parts_Container.push_back(H20_ptr);
    
    boost::shared_ptr<Part> ATP_ptr(new Part(NumberOfATP, .001));
    Parts_Container.push_back(ATP_ptr);
    
    for(int i = 0; i < Actions_Container.size() - 1; i++) {
        Actions_Container[i]->Add_DependentAction_ActionID_ImmediateUpdate(i);
        Actions_Container[i]->Add_DependentAction_ActionID_ImmediateUpdate(i+1);
    }
    Actions_Container[Actions_Container.size()-1]->Add_DependentAction_ActionID_ImmediateUpdate(Actions_Container.size()-1);
    
    for(int i = 0; i < Actions_Container.size(); i++) {
        Parts_Container[Parts_Container.size()-2]->Add_DependentAction_ActionID(i);
        Parts_Container[Parts_Container.size()-1]->Add_DependentAction_ActionID(i);
    }
    //END OF LAZY UPDATE
    
*/
    
 /*   
    //IMMEDIATE UPDATE
    boost::shared_ptr<Part> H20_ptr(new Part(NumberOfH20));
    Parts_Container.push_back(H20_ptr);
    
    boost::shared_ptr<Part> ATP_ptr(new Part(NumberOfATP));
    Parts_Container.push_back(ATP_ptr);
    
    for(int i = 0; i < Actions_Container.size(); i++) {
        for(int j = 0; j < Actions_Container.size(); j++) {
            Actions_Container[i]->Add_DependentAction_ActionID_ImmediateUpdate(j);
        }
    }  
    //END OF IMMEDIATE UPDATE
  */
 /*   
    //BEGINNING OF CODE FOR ALL SYSTEMS
    for(int i = 0; i < Actions_Container.size(); i++) {
        Actions_Container[i]->Set_Rate(.0001);
    }
    
    PropensitiesToUpdate_LazyUpdateFlags_Container.resize(Actions_Container.size());  
    
    for(int i = 0; i < Actions_Container.size(); i++) {
        Actions_Container[i]->Add_PartAffected(Parts_Container[i]);
        Actions_Container[i]->Add_Stoichiometry(-1);
        Actions_Container[i]->IncreaseNumberOfPartsConsumed();
    }
    
    for(int i = 0; i < Actions_Container.size(); i++) {
        Actions_Container[i]->Add_PartAffected(H20_ptr);
        Actions_Container[i]->Add_PartAffected(ATP_ptr);
        Actions_Container[i]->Add_Stoichiometry(-1);
        Actions_Container[i]->Add_Stoichiometry(-1);
        Actions_Container[i]->IncreaseNumberOfPartsConsumed();
        Actions_Container[i]->IncreaseNumberOfPartsConsumed();
        
    }
    
    //this needs to come after adding H20 and ATP to PartsAffected
    for(int i = 0; i < Actions_Container.size(); i++) {
        Actions_Container[i]->Add_PartAffected(Parts_Container[i+1]);
        Actions_Container[i]->Add_Stoichiometry(1);
    }
*/
    /*
    //birth death
    boost::shared_ptr<Part> part0_ptr(new Part(20));
    boost::shared_ptr<Action> action0_ptr(new Action);
    boost::shared_ptr<Action> action1_ptr(new Action);
    
    Parts_Container.push_back(part0_ptr);
    Actions_Container.push_back(action0_ptr);
    Actions_Container.push_back(action1_ptr);
    
    Actions_Container[0]->Set_Rate(12);
    Actions_Container[1]->Set_Rate(10);
    
    
    Actions_Container[0]->Add_PartAffected(Parts_Container[0]);   
    Actions_Container[0]->Add_Stoichiometry(-1);
    Actions_Container[0]->IncreaseNumberOfPartsConsumed();
    Actions_Container[0]->Add_PartAffected(Parts_Container[0]);   
    Actions_Container[0]->Add_Stoichiometry(2);
    Actions_Container[0]->Add_DependentAction_ActionID_ImmediateUpdate(0);
    Actions_Container[0]->Add_DependentAction_ActionID_ImmediateUpdate(1);
    
    Actions_Container[1]->Add_PartAffected(Parts_Container[0]);   
    Actions_Container[1]->Add_Stoichiometry(-1);
    Actions_Container[1]->IncreaseNumberOfPartsConsumed();
    Actions_Container[1]->Add_DependentAction_ActionID_ImmediateUpdate(0);
    Actions_Container[1]->Add_DependentAction_ActionID_ImmediateUpdate(1);
*/    
}

void Simulator::Start() {
    std::ofstream DataFile_ofstream;
    DataFile_ofstream.open("./SDM_Output.txt");
    for(int i = 0; i < Parts_Container.size(); i++) {
        DataFile_ofstream << "Part" << i << " ";
    }
    DataFile_ofstream << "Time\n";
    
    /*The SDM algorithm decides which action is next by summing propensities and then deciding on the ActionID of the next action.  If there is a substantial 
    error in the floating point math, then the algorithm could produce an action ID of an action that does not actually exist.  This flag is set to false if the 
    ActionID is invalid.  If the flag is set to false, then Anaylyze recalculates all of the actions' propensities and then Propensity_Total.  If the Start() once again provides an invalid ActionID for the next action, then Global_Time_Current stays at its current value the while loop within Start starts over (ie we draw new random numbers for determining the next action and the time of the next action).
     */
    bool ActionID_IsValid_flag;
    
    /**If ActionID_IsValid is set to false, then Start() recalculates every action's propensity and then Propensity_Total.  Just before recalculating all of the propensities, this flag is set to true, and Start() re-determines the ActionID of the next action.  If the chosen ActionID is still invalid after trying again, then the code sees that this flag is set to true and draws a different random number.
    */
    bool Retried_Calculating_Propensities_flag;
    
    uint64_t SortedActionIDs_IndexOfNextAction;    
    double Propensity_PartialSum;    
    double random_temp;    
    uint64_t temp_swap;
    
    while(Time_Current < Time_Stop) {
        WriteToFile(DataFile_ofstream);
        
        //checks to make sure that Propensity_Total is not 0.  If it is 0, then the reactions stopped or there were round-off errors when updating Propensity_Total.  It is also possible that TotalPropensity drops below 0 due to round-off errors.
        //Before exiting, the code checks that Propensity_Total is in fact 0 by recalculating it.
        //It is important that it is not 0, because we divide by Propensity_Total within this method.
        //Chose some small number to compare Propensity_Total to just in case round-offs left Propensity_Total near 0 but not at 0.
        if(Propensity_Total < 0.01) {
            Propensity_Total = 0;
            for(int i = 0; i < Actions_Container.size(); i++) {
                Propensity_Total += Actions_Container[i]->Get_Propensity_Current();
            }
            if(Propensity_Total == 0) {
                return;
            }
        }
        
        //Now the code finds which reaction is next
        //Set SortedActionIDs_IndexOFNextAction to -1 so the while loop will exit with the correct ActionID_OfNextAction
        //It is the index of the ActionID contained within SortedActionIDs_Container that corresponds with the next Action that will occur
        SortedActionIDs_IndexOfNextAction = -1;
        Propensity_PartialSum = 0;
        random_temp = Uniform_Random_Number_Generator() * Propensity_Total;
        ActionID_IsValid_flag = false;
        Retried_Calculating_Propensities_flag = false;
        while(ActionID_IsValid_flag == false) {
            while(Propensity_PartialSum < random_temp) {
                Propensity_PartialSum += Actions_Container[SortedActionIDs_Container[++SortedActionIDs_IndexOfNextAction]]->Get_Propensity_Current();
            }
            //checks if SortedActionIDs_IndexOfNextAction is valid
            //if it is valid, then the program continues normally
            //if it is NOT valid, then all of the propensities are recalculated and Propensity_Total is also recalcuated. After that, the next action is determined, and if it is still invalid then we go to the top of the while loop
            //An invalid ActionID could result from round-off errors and floating-point arithmetic
            if(SortedActionIDs_IndexOfNextAction < Actions_Container.size()) {
                ActionID_IsValid_flag = true;
            } else if(Retried_Calculating_Propensities_flag == false) {
                    Retried_Calculating_Propensities_flag = true;
                    Propensity_PartialSum = 0;
                    SortedActionIDs_IndexOfNextAction = 0;
                    Propensity_Total = 0;
                    for(int i = 0; i < Actions_Container.size(); i++) {
                        Actions_Container[i]->UpdatePropensity();
                        Propensity_Total += Actions_Container[i]->Get_Propensity_Current();
                    }
            }
        }
        
        if(ActionID_IsValid_flag) {
            //Calculate the time to the next action and add that time to Time_Current
            //The time to the next reaction ~Exp(Total_Propensity)
            //Time_Current may exceed Time_Stop.  We can restructure the code a bit to avoid this, but it's not really a problem if it goes a bit over.
            Time_Current += -log(Uniform_Random_Number_Generator())/Propensity_Total;
            
            Actions_Container[SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction]]->Execute(PropensitiesToUpdate_ActionIDs_Container, PropensitiesToUpdate_LazyUpdateFlags_Container, LazyUpdateOccurred_flag);
            UpdatePropensities(SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction]);
            
            //swap the ActionsIDs in SortedActionIDs_Container
            if(SortedActionIDs_IndexOfNextAction != 0) {
                temp_swap = SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction];
                SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction] = SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction - 1];
                SortedActionIDs_Container[SortedActionIDs_IndexOfNextAction - 1] = temp_swap;
            }
        }
    }
}

void Simulator::PrepareForPause() {}

void Simulator::Finalize() {}

double Simulator::Get_Progress() const {
    return 0;
    //when returning currentTime/time to stop, check to make sure that time to stop is not 0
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

const std::vector< boost::shared_ptr<Action> >& Simulator::Get_Actions_Container() const {
    return Actions_Container;
}

const std::vector< boost::shared_ptr<Part> >& Simulator::Get_Parts_Container() const {
    return Parts_Container;
}

void Simulator::Clear() {
    Set_Time_Current(0);
    Simulator::Set_Time_Stop(0);
    Actions_Container.clear();
    Parts_Container.clear();
    
    for(int i = 0; i < PropensitiesToUpdate_ActionIDs_Container.size(); i++) {
        PropensitiesToUpdate_ActionIDs_Container.pop();
    }
    
    PropensitiesToUpdate_LazyUpdateFlags_Container.clear();
    Propensity_Total = 0;
    SortedActionIDs_Container.clear();
    LazyUpdateOccurred_flag = false;
}

void Simulator::UpdatePropensities(uint64_t ActionThatOccurred_ActionID) {
    //the action that occurred is contained within its own dependent actions
    std::vector<uint64_t> PropensitiesToUpdate_ActionIDs_ImmediateUpdate = Actions_Container[ActionThatOccurred_ActionID]->Get_DependentActions_ActionIDs_Container();
    //check the LazyUpdateOccurred_flag so we can avoid checking LazyUpdate flags when updating the immediate update propensities
    uint64_t ActionID_ToUpdate;
    
    if(LazyUpdateOccurred_flag) {
        LazyUpdateOccurred_flag = false;
        //check each immediate update dependent action to see if it's already in the PropensitiesToUpdate_ActionsIDs_container stack
        //if it is in the stack, we don't update it yet
        //if it is not in the stack, then we update its propensity
        for(int i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate.size(); i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_ImmediateUpdate[i];
            if(PropensitiesToUpdate_LazyUpdateFlags_Container[ActionID_ToUpdate] == 0) {
                Propensity_Total += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
            }
        }
        //finished updating all the propensities of immediate update actions that are not in the PropensitiesToUpdate_ActionIDs_Container stack
        //now we need to update all the propensities of actions that are in the stack
        uint64_t InitialSizeOfStack = PropensitiesToUpdate_ActionIDs_Container.size();
        for(int i = 0; i < InitialSizeOfStack; i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_Container.top();
            PropensitiesToUpdate_ActionIDs_Container.pop();
            PropensitiesToUpdate_LazyUpdateFlags_Container[ActionID_ToUpdate] = 0;
            Propensity_Total += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
        }
        //the stack should now be empty and all of the actions have their propensities updated
        
    } else {
        //If there is no lazy update, then we just need to update the propensities of the immediate update actions.  The stack should be empty because there was no lazy update.
        for(int i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate.size(); i++) {
            ActionID_ToUpdate = PropensitiesToUpdate_ActionIDs_ImmediateUpdate[i];
            Propensity_Total += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
        }
    }
}


void Simulator::WriteToFile(std::ofstream& DataFile_ostream_rpar) {
    for(int i = 0; i < Parts_Container.size(); i++) {
        DataFile_ostream_rpar << Parts_Container[i]->Get_Counter() << "  ";
    
    }
    DataFile_ostream_rpar << std::setprecision(16) <<Time_Current << "\n";
}

void Simulator::Add_Parts(const EvolvixModel__Parts_Container_type& EvolvixModel__Parts_Container_rpar) throw(SDM_Exception_Initialize) {
    
    //check that there is at least one part within Parts_Container
    if(EvolvixModel__Parts_Container_rpar.size() == 0) {
        std::ostringstream Error_Stream;
        Error_Stream << std::endl << "The parsed model does not contain any parts.";
        throw SDM_Exception_Initialize(Error_Stream.str(), 1);
        return;
    }
    
    const Parts_ByPartID_type& Parts_ByPartID_ref = EvolvixModel__Parts_Container_rpar.get<0>();
    
    //used to make sure the PartIDs start from 0 and do not skip any numbers
    uint64_t ExpectedPartID = 0;
    for(EvolvixModel__Parts_Container_type::iterator CurrentPart_Iterator = Parts_ByPartID_ref.begin(); 
        CurrentPart_Iterator != Parts_ByPartID_ref.end(); 
        CurrentPart_Iterator++, 
        ExpectedPartID++) {
        
        //if the PartID is incorrect, we add an error message to Errors container and stop processing the Parts
        if(CurrentPart_Iterator->PartID == ExpectedPartID) {
            Parts_Container.push_back(boost::shared_ptr<Part>(new Part));
            Parts_Container.back()->Set_PartID(CurrentPart_Iterator->PartID);
            
            //check that the counter is non-negative
            //if it is negiative, we add an error message to Error_Container
            if(CurrentPart_Iterator->Count_Global_Current >= 0) {
                Parts_Container.back()->Set_Counter(CurrentPart_Iterator->Count_Global_Current);
            } else {
                std::ostringstream Error_Stream;
                Error_Stream << std::endl << "The number of a part must be non-negative." << std::endl << "Part ID: " + CurrentPart_Iterator->PartID << "  Number of the part: " << CurrentPart_Iterator->Count_Global_Current;
                throw SDM_Exception_Initialize(Error_Stream.str(), 2);
            }
            
        } else {
            std::ostringstream Error_Stream;
            Error_Stream << std::endl << "Found an unexpected Part ID." << std::endl << "Expected Part ID: " << ExpectedPartID << "  Part ID found: " << CurrentPart_Iterator->PartID;
            throw SDM_Exception_Initialize(Error_Stream.str(), 3);
            return;
        }
    }
}

//first we create all of the Actions and then add their pointers to Actions_Container
//then we initialize their ActionIDs and PropensityFunctions
void Simulator::Add_Actions(const EvolvixModel__Actions_Container_type&
                            EvolvixModel__Actions_Container_rpar) throw(SDM_Exception_Initialize) {
    
    if(EvolvixModel__Actions_Container_rpar.size() == 0) {
        std::ostringstream Error_Stream;
        Error_Stream << std::endl << "The parsed model does not contain any actions.";
        throw SDM_Exception_Initialize(Error_Stream.str(), 4);
    }
    
    const Actions_ByActionID_type& Actions_ByActionID_ref = EvolvixModel__Actions_Container_rpar.get<0>();
    
    uint64_t Expected_ActionID = 0;
    for(EvolvixModel__Actions_Container_type::iterator CurrentAction_Iterator = Actions_ByActionID_ref.begin();
        CurrentAction_Iterator != Actions_ByActionID_ref.end();
        CurrentAction_Iterator++, 
        Expected_ActionID++) {
        
        if(CurrentAction_Iterator->ActionID == Expected_ActionID) {
            Actions_Container.push_back(boost::shared_ptr<Action>(new Action));
            Actions_Container.back()->Set_ActionID(CurrentAction_Iterator->ActionID);
            
            if(!CurrentAction_Iterator->Law_MathFormula_AdaptedForThisAction.empty()) {
                mu::Parser CurrentParser;
                CurrentParser.SetExpr(CurrentAction_Iterator->Law_MathFormula_AdaptedForThisAction);
                Actions_Container.back()->Set_PropensityFunction(CurrentParser);
            } else {
                std::ostringstream Error_Stream;
                Error_Stream << std::endl << "At least one of the parsed actions does not have a propensity function.";
                throw SDM_Exception_Initialize(Error_Stream.str(), 6);
            }

        } else {
            std::ostringstream Error_Stream;
            Error_Stream << std::endl << "Found an unexpected Action ID." << std::endl << "Expected Action ID: " << Expected_ActionID << "  Action ID found: " << CurrentAction_Iterator->ActionID;
            throw SDM_Exception_Initialize(Error_Stream.str(), 5);
        }
    }
} 

//first we have to check to make sure there are some actions to process
//then we can initialize Parts_Affected_Container and Stoichiometry container by going
//through every Link_Action_To_Part
void Simulator::Add_Links_Action_To_Part(const EvolvixModel__Links_Action_To_Part_Container_type& EvolvixModel__Links_Action_To_Part_Container_rpar) 
                                        throw(SDM_Exception_Initialize){
    if(EvolvixModel__Links_Action_To_Part_Container_rpar.size() == 0) {
        std::ostringstream Error_Stream;
        Error_Stream << std::endl << "The parsed model did not contain any links between actions and parts.";
        throw SDM_Exception_Initialize(Error_Stream.str(), 7);
    }
    
    const Links_Action_To_Part_ByLinkID_type& Links_Action_To_Part_ByLinkID_ref = EvolvixModel__Links_Action_To_Part_Container_rpar.get<0>();

    for(EvolvixModel__Links_Action_To_Part_Container_type::iterator CurrentLink_Iterator = Links_Action_To_Part_ByLinkID_ref.begin();
        CurrentLink_Iterator != Links_Action_To_Part_ByLinkID_ref.end();
        CurrentLink_Iterator++) {
        
        //We don't process the link if the sign is 0, because this means that the Action does not alter the number of the part present in the system
        if(CurrentLink_Iterator->Stoichiometry_Sign != 0) {
            //check that the link refers to an existing action
            if(Actions_Container[CurrentLink_Iterator->ActionID] != 0) {
                //check that the link refers to an existing part
                if(Parts_Container[CurrentLink_Iterator->PartID] != 0) {
                    //determined that the link is valid so we process it
                    
                    //create a reference to the action that the link refers to so the code is more readable
                    Action& Current_SDM_Action = *Actions_Container[CurrentLink_Iterator->ActionID];
                    Current_SDM_Action.Add_PartAffected(Parts_Container[CurrentLink_Iterator->PartID]);
                    
                    if(CurrentLink_Iterator->Stoichiometry_Sign > 0) {
                        Current_SDM_Action.Add_Stoichiometry(CurrentLink_Iterator->Stoichiometry_Magnitude);
                    } else {
                        Current_SDM_Action.Add_Stoichiometry(-(CurrentLink_Iterator->Stoichiometry_Magnitude));
                    }
                    
                } else { // the else statement for when a link refers to a non-existent part
                    std::ostringstream Error_Stream;
                    Error_Stream << std::endl << "Found a link that refers to a non-existent part." << std::endl << "Link ID: " << CurrentLink_Iterator->Link_Action_To_PartID << "  Part ID: " << CurrentLink_Iterator->PartID;
                    throw SDM_Exception_Initialize(Error_Stream.str(), 9);
                }
            } else { // the else statement for when a link refers to a non-existent action
                std::ostringstream Error_Stream;
                Error_Stream << std::endl << "Found a link that refers to a non-existent action." << std::endl << "Link ID: " << CurrentLink_Iterator->Link_Action_To_PartID << "  Action ID: " << CurrentLink_Iterator->ActionID;
                throw SDM_Exception_Initialize(Error_Stream.str(), 8);
            }
        }
    }
}

/* Construct the list of dependent actions for each action by finding every action that uses a part affected by the action we are constructing the depedency vector for.  In other words, we go through each Part affected by Action "A" and find all the Actions that use one of the parts.  We can keep track of which actions are already added to an Action's dependent action vector by using a bitset as flags.  We flip the bit at the index corresponding to the ActionID of the dependent Action.  If a bit is 1, then it's in the list.  If it's 0, then it's not currently in the list.  After going through every action that may be dependent on the action in question, we reset all the bits back to 0.
*/
void Simulator::Determine_Dependencies(const EvolvixModel__Links_Action_To_Part_Container_type& EvolvixModel__Links_Action_To_Part_Container_rpar) {
    
    boost::dynamic_bitset<> AddedDependentActions_Flags_Container;
    AddedDependentActions_Flags_Container.resize(Actions_Container.size());
    
    //already verified in Add_Actions that there is at least one action with action ID 0
    //create the reference here outside of the loop to avoid constantly recreating it
    //we do the same for the Current Part AffectedID
    Action& Current_SDM_Action = *Actions_Container[0];
    uint64_t Current_PartAffectedID;
    
    //this for loop goes through every Action in Actions_Container
    for(uint64_t Current_ActionID = 0;
        Current_ActionID < Actions_Container.size();
        Current_ActionID++) {
        
        //need to reset before adding dependent actions to an action's DependentActions_ImmediateUpdate_Container
        AddedDependentActions_Flags_Container.reset();
        
        Current_SDM_Action = *Actions_Container[Current_ActionID];
        
        //this for loop goes through every Part in Parts_Affected within Current_SDM_Action
        for(uint64_t Current_PartAffected_Index = 0; 
            Current_PartAffected_Index < Current_SDM_Action.Get_PartsAffected().size(); 
            Current_PartAffected_Index++) {
            
            Current_PartAffectedID = Current_SDM_Action.Get_PartsAffected()[Current_PartAffected_Index]->Get_PartID();
            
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
                 If the part is produced, then the action is not dependent (hence we don't add the action if Stoichiometry_Sign == 1
                 It's ok if the possibly dependent action is the same action we are currently build DependentActions_Immediate_Container for
                 an action is dependent on itself, so it makes sense
                */
                if(First_And_Last_Links_Iterators.first->Stoichiometry_Sign != 1) {
                    Current_SDM_Action.Add_DependentAction_ActionID_ImmediateUpdate(First_And_Last_Links_Iterators.first->ActionID);
                }
            }
        
        }
    }
}


/*    
    
    
}




    void Simulator::Invalid_PartID_Error(uint64_t ExpectedPartID_vpar, uint64_t         
                                         ActualPartID_vpar) {
        std::ostringstream Error_Stream;
        Error_Stream << "Invalid Model: Unexpected PartID.  Expected: ";
        Error_Stream << ExpectedPartID_vpar;
        Error_Stream << "  Actual: ";
        Error_Stream << ActualPartID_vpar;
        Error_Container.push_back(Error_Stream.str());
    }

    void Simulator::Invalid_PartCounter_Error(uint64_t PartID_vpar, double Counter_vpar) {
        std::ostringstream Error_Stream;
        Error_Stream << "Invalid Model: Unexpected Part Counter.  Expected: non-negative integer.  Actual: ";
        Error_Stream << Counter_vpar;
        Error_Container.push_back(Error_Stream.str());
    }
*/








