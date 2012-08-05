//
//  Simulator.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include "Simulator.h"

Simulator::Simulator() : Uniform_Random_Number_Generator(MersenneGenerator, Uniform_Distribution) {
    //if we create two or more Simulator objects with a second of each other, then they might have the same seed.  How we handle seeding needs to take into 
    //account how often we create Simulator objects.
    MersenneGenerator.seed((int)time(0));
    
    for(int i = 0; i < 10; i++) {
        std::cout << Uniform_Random_Number_Generator() << "\n";
    }
}

Simulator::~Simulator() {}

void Simulator::Initialize(Evolvix_Parsed_Model& Evolvix_Parsed_Model_rpar) {
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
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
    for(int i = 0; i < Actions_Container.size(); i++) {
        SortedActionIDs_Container.push_back(i);
        Actions_Container[i]->UpdatePropensity();
    }  
     /*
    //the last thing done should be to update Propensity_Total
    for(int i = 0; i < Actions_Container.size(); i++) {
        Propensity_Total += Actions_Container[i]->Get_Propensity_Current();
    }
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
    
    while(Time_Global_Current < Time_Global_Stop) {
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
            //Calculate the time to the next action and add that time to Time_Global_Current
            //The time to the next reaction ~Exp(Total_Propensity)
            //Time_Global_Current may exceed Time_Global_Stop.  We can restructure the code a bit to avoid this, but it's not really a problem if it goes a bit over.
            Time_Global_Current += -log(Uniform_Random_Number_Generator())/Propensity_Total;
            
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

void Simulator::Set_Time_Global_Stop(double Time_Global_Stop_vpar) {
    Time_Global_Stop = Time_Global_Stop_vpar;
}

void Simulator::UpdatePropensities(uint64_t ActionThatOccurred_ActionID) {
    //the action that occurred is contained within its own dependent actions
    std::vector<uint64_t>* PropensitiesToUpdate_ActionIDs_ImmediateUpdate_ptr = Actions_Container[ActionThatOccurred_ActionID]->Get_DependentActions_ActionIDs_Container_ptr();
    //check the LazyUpdateOccurred_flag so we can avoid checking LazyUpdate flags when updating the immediate update propensities
    uint64_t ActionID_ToUpdate;
    
    if(LazyUpdateOccurred_flag) {
        LazyUpdateOccurred_flag = false;
        //check each immediate update dependent action to see if it's already in the PropensitiesToUpdate_ActionsIDs_container stack
        //if it is in the stack, we don't update it yet
        //if it is not in the stack, then we update its propensity
        for(int i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate_ptr->size(); i++) {
            ActionID_ToUpdate =  (*PropensitiesToUpdate_ActionIDs_ImmediateUpdate_ptr)[i];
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
        for(int i = 0; i < PropensitiesToUpdate_ActionIDs_ImmediateUpdate_ptr->size(); i++) {
            ActionID_ToUpdate = (*PropensitiesToUpdate_ActionIDs_ImmediateUpdate_ptr)[i];
            Propensity_Total += Actions_Container[ActionID_ToUpdate]->UpdatePropensity();
        }
    }
}


void Simulator::WriteToFile(std::ofstream& DataFile_ostream_rpar) {
    for(int i = 0; i < Parts_Container.size(); i++) {
        DataFile_ostream_rpar << Parts_Container[i]->Get_Counter() << "  ";
    
    }
    DataFile_ostream_rpar << std::setprecision(16) <<Time_Global_Current << "\n";
}
