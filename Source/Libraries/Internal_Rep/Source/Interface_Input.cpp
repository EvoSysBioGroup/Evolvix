/// 
///  @file  Interface_Input.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Internal_Rep.hpp"

//      Logger is enabled. Use as: 
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE


#ifdef _WIN32
#include <Windows.h>
#endif

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

EIR::Interface_Input::Interface_Input() : Internal_Rep_ptr(NULL) {
        Next_Action_ID = 0;
}

EIR::Interface_Input::Interface_Input(EPB::Quest* const Internal_Rep_ptr_vpar) :
    Internal_Rep_ptr(Internal_Rep_ptr_vpar) {
        Next_Action_ID = 0;
    }

void EIR::Interface_Input::Set_Internal_Rep(EPB::Quest*  const Internal_Rep_ptr_vpar  ) {
    Internal_Rep_ptr = Internal_Rep_ptr_vpar;
} 


Evolvix::Part_ID EIR::Interface_Input::Get_Part_ID(const Evolvix::Item_ID Namespace_ID_vpar,
                                                   const std::string& Part_Name_rpar,
                                                   const std::string& Part_UserIndex_vpar,
                                                   const std::string& SubCat_Name_rpar,
                                                   Evolvix::Item_ID SubCat_ID_vpar)
{
    
    if(Part_Name_To_ID_Map.find(Part_Name_rpar) == Part_Name_To_ID_Map.end()) {
        Internal_Rep_ptr->add_part();
        Evolvix::Part_ID PT_ID = Internal_Rep_ptr->part_size()-1;
        Part_Name_To_ID_Map[Part_Name_rpar] = PT_ID;
        
        EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
        std::string MemoID = "Part_" + int_to_string(PT_ID);
        
        Item_ProtoBuf->set_current_id(PT_ID);
        Item_ProtoBuf->set_memo_id(MemoID);
        
        Internal_Rep_ptr->
        mutable_part((int)PT_ID)->
        mutable_general()->
        mutable_is()->
        mutable_identity()->
        set_allocated_item_id(Item_ProtoBuf);
        
        Internal_Rep_ptr->mutable_part((int)PT_ID)->
        mutable_general()->mutable_is()->mutable_identity()->
        mutable_username()->set_value_current(Part_Name_rpar);
        
        Internal_Rep_ptr->mutable_part((int)PT_ID)->
        mutable_general()->mutable_is()->mutable_identity()->
        mutable_userindex()->set_value_current(Part_UserIndex_vpar);
        
        return PT_ID;
    }
    return Part_Name_To_ID_Map[Part_Name_rpar];
}



// TOOD: Redesign to make sure Namespaces are properly handled.
//       const Evolvix::Item_ID Namespace_ID_vpar,
// TODO:  BUG: The following function does not necessarily give a valid Part_ID back
//        BUG: PROBLEM: In Parser tests after parsing is complete, the following code doesn't work any more...

Evolvix::Part_ID EIR::Interface_Input::Get_Part_ID_From_String_in_Current_Namespace(                                                   const std::string& Part_Name_rpar )
{
    
    return Part_Name_To_ID_Map[Part_Name_rpar];
    
}



Evolvix::TimeSeries_ID EIR::Interface_Input::Add_TimeSeries(){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_timeseries();
    
    TimeSeries_ID TS_ID = Internal_Rep_ptr->timeseries_size()-1;
    std::string MemoID = "TimeSeries_" + int_to_string(TS_ID);
    
    Item_ProtoBuf->set_current_id(TS_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_timeseries((int)TS_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return TS_ID;
}

Evolvix::TimeSeries_ID EIR::Interface_Input::Add_TimeSeries(const std::string& TS_Name_rpar){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_timeseries();
    
    TimeSeries_ID TS_ID = Internal_Rep_ptr->timeseries_size()-1;
    std::string MemoID = "TimeSeries_" + int_to_string(TS_ID);
    
    Internal_Rep_ptr->mutable_timeseries((int)TS_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    mutable_username()->set_value_current(TS_Name_rpar);
    
    Item_ProtoBuf->set_current_id(TS_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_timeseries((int)TS_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return TS_ID;
}

Evolvix::Simulation_ID EIR::Interface_Input::Add_Simulation(){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_simulation();
    
    Simulation_ID Sim_ID = Internal_Rep_ptr->simulation_size()-1;
    std::string MemoID = "Simulation_" + int_to_string(Sim_ID);
    
    Item_ProtoBuf->set_current_id(Sim_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_simulation((int)Sim_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return Sim_ID;
}



Evolvix::Action_ID EIR::Interface_Input::Get_Action_ID(Evolvix::Item_ID Namespace_ID_vpar,
                                                       const std::string& Action_Name_rpar,
                                                       const std::string&User_Index_vpar,
                                                       const std::string& SubCat_Name_rpar,
                                                       Evolvix::Item_ID SubCat_ID_vpar)
{
    Evolvix::Action_ID ID = Next_Action_ID++;
    
    Internal_Rep_ptr->add_action();
    
    Internal_Rep_ptr->
        mutable_action((int)ID)->
        mutable_general()->
        mutable_is()->
        mutable_identity()->
        mutable_item_id()->
    set_current_id(ID);
    
    return ID;
}

void EIR::Interface_Input::Add_Part_Transformation(const Evolvix::Item_ID Namespace_ID_vpar,
                                                   const Evolvix::Action_ID Action_ID_vpar,
                                                   const std::string& Part_Name_rpar,
                                                   const std::string& Sign_vpar,
                                                   const std::string& Amount_vpar,
                                                   const std::string& Amount_For_Propensity_vpar,
                                                   const std::string& Interaction_rpar)
{
    if(Part_Name_To_ID_Map.find(Part_Name_rpar) == Part_Name_To_ID_Map.end()) {
        
            ELOG(ERROR_JAMMEDJOB) << "Log EIR::Interface_Input::Add_Part_Transformation: Attempted to add to the events of an Action the invalid Part:  >>> " << Part_Name_rpar; 
             //   Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
        throw "Attemped to add invalid part to an action's events.";
    
    }
            ELOG(DEBUG_ALL) << "Log EIR::Interface_Input::Add_Part_Transformation: Recognizing Interaction Type " << Interaction_rpar << " for Part " << Part_Name_rpar << " ... "; //    
             //   Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
             
           std::cout << "Log EIR::Interface_Input::Add_Part_Transformation: Recognizing Interaction Type " << Interaction_rpar << " for Part " << Part_Name_rpar << " ... "; 
           //   Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE     
    
    EPB::Field_Action_PartTransformation_ExponentialWaitingTime* Transformation_ptr
        =  
        Internal_Rep_ptr->
        mutable_action((int)Action_ID_vpar)->
        mutable_specific()->
        mutable_does()->
        mutable_parttransformation_exponentialwaitingtime_forward();
    
    if(Interaction_rpar == "Consumed") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
        Part_Affected_ptr = Transformation_ptr->add_part_consumed();
        Part_Affected_ptr->mutable_part_id()->set_current_id(Part_Name_To_ID_Map[Part_Name_rpar]);
        Part_Affected_ptr->set_part_amount_change_size_static(to_double(Amount_vpar));
        Part_Affected_ptr->set_change_sign(to_double(Sign_vpar));
    }
    else if(Interaction_rpar == "Produced") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
        Part_Affected_ptr = Transformation_ptr->add_part_produced();
        Part_Affected_ptr->mutable_part_id()->set_current_id(Part_Name_To_ID_Map[Part_Name_rpar]);
        Part_Affected_ptr->set_part_amount_change_size_static(to_double(Amount_vpar));
        Part_Affected_ptr->set_change_sign(to_double(Sign_vpar));
    }
    else if(Interaction_rpar == "Modifying") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Part_Modifying* Part_Modifying_ptr;
        Part_Modifying_ptr = Transformation_ptr->add_part_ratemodifying();
        Part_Modifying_ptr->mutable_part_id()->set_current_id(Part_Name_To_ID_Map[Part_Name_rpar]);
    }
            else if(Interaction_rpar == "ProducedNegative") {
                EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
                Part_Affected_ptr = Transformation_ptr->add_part_produced();
                Part_Affected_ptr->mutable_part_id()->set_current_id(Part_Name_To_ID_Map[Part_Name_rpar]);
                Part_Affected_ptr->set_part_amount_change_size_static(to_double(Amount_vpar));
                Part_Affected_ptr->set_change_sign(to_double(Sign_vpar));
            }
            else if(Interaction_rpar == "CalculatedNotConsumedFactor") {
                EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
                Part_Affected_ptr = Transformation_ptr->add_part_produced();
                Part_Affected_ptr->mutable_part_id()->set_current_id(Part_Name_To_ID_Map[Part_Name_rpar]);
                Part_Affected_ptr->set_part_amount_change_size_static(to_double(Amount_vpar));
                Part_Affected_ptr->set_change_sign(to_double(Sign_vpar));
            }    
    else {
    
        ELOG(ERROR_BY_CODER) << "Log EIR::Interface_Input::Add_Part_Transformation: Attempted to add to the events of an Action the invalid type of Part transformation:   " << Interaction_rpar; 
        // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
        throw "Attempted to add to the events of an Action the invalid type of Part transformation"; 
    }
    
    ELOG(DEBUG_ALL)  << " ... done! " ; //   Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
    std::cout  << " ... done! " ;  
    
    
    
    
    EPB::Field_Part_Population* Part_Action_ptr
    =
    Internal_Rep_ptr->
    mutable_part((int)Part_Name_To_ID_Map[Part_Name_rpar])->
    mutable_specific()->
    mutable_does()->
    mutable_population();
    
    bool repeated = false;
    for (int i = 0; i < Part_Action_ptr->amount_change_rate_causedby_action_compiled_size(); i++){
        if (Part_Action_ptr->amount_change_rate_causedby_action_compiled(i).action_causing_change().current_id() == Action_ID_vpar) {
            repeated = true;
        }
    }
    if(!repeated){
        EPB::Field_Part_Population::Part_Amount_Change_Rate_CausedBy_Action*    Change_Action_ptr;
        
        Change_Action_ptr   =   Part_Action_ptr->add_amount_change_rate_causedby_action_compiled();
        
        Change_Action_ptr->mutable_action_causing_change()->set_current_id(Action_ID_vpar);
    }
    
}

void EIR::Interface_Input::Set_EIR__TimeSeries_Details(
                const Evolvix::TimeSeries_ID& TS_ID,        // TimeSeries_ID
                const std::string& Observed_Part_Identifier,// Part_Indentifier (Part_ID, Memo_ID, Part_Name)
                const std::string& RecordFlux,              // RecordFlux   [ DEFAULT = Amount ]
                const std::string& PhaseDiagram,            // PhaseDiagram [ DEFAULT = Separately ]
                const std::string& StartTime,               // StartTime [ DEFAULT Simulation Start Time ]
                const std::string& StopTime,                // StopTime [ DEFAULT Simulation Stop Time ]
                const std::string& LowerLimit,              // LowerLimit_Value [ DEFAULT = -1.0e100 ]
                const std::string& UpperLimit,              // UpperLimit_Value [ DEFAULT = 1.0e100 ]
                const std::string& AccuracyMethod_ID,       // Accuracy [DEFAULT = 0] Relative, Absolute, ErrorOfMagnitude
                const std::string& AcurracyTolerance,       // AcurracyTolerance [ DEFAULT = 0 ]
                const std::string& AcurracyTolerance_2,     // AcurracyTolerance_2 [ DEFAULT = 0 ]
                const std::string& ReportingTime_Interval,  // ReportingTime_Interval [ DEFAULT = 0 ]
                const std::string& Crossing_Times,          // Crossing_Times [ DEFAULT empty ]
                const std::string& Crossing_Amounts,        // Crossing_Amounts [ DEFAULT empty ]
                const std::string& Filename )               // File_Name  [ DEFAULT empty ]
{
    EPB::Field_TimeSeries_Amount_Details *TS_ProtoBuf = new EPB::Field_TimeSeries_Amount_Details;
    tokenize_string(Observed_Part_Identifier, TS_ProtoBuf, 0); // Tokenize Parts
    
    TS_ProtoBuf->set_timeseries_is_flux_through_actions(false);
    TS_ProtoBuf->set_timeseries_is_phasediagram_not_sum(false);
    TS_ProtoBuf->set_starttime(-1);
    TS_ProtoBuf->set_stoptime(-1);
    TS_ProtoBuf->set_lowerlimit(-1.0e100);
    TS_ProtoBuf->set_upperlimit(1.0e100);
    TS_ProtoBuf->set_accuracymethod(2);
    TS_ProtoBuf->set_accuracy(0.05);
    
    if(RecordFlux == "Flux"){
        TS_ProtoBuf->set_timeseries_is_flux_through_actions(true);
        TS_ProtoBuf->set_accuracy(-1);
    }
    if(PhaseDiagram == "Simultaneously"){
        TS_ProtoBuf->set_timeseries_is_phasediagram_not_sum(true);
        TS_ProtoBuf->set_accuracy(-1);
    }
    if(!StartTime.empty()){TS_ProtoBuf->set_starttime(to_double(StartTime));}
    if(!StopTime.empty()){TS_ProtoBuf->set_stoptime(to_double(StopTime));}
    if(!LowerLimit.empty()){TS_ProtoBuf->set_lowerlimit(to_double(LowerLimit));}
    if(!UpperLimit.empty()){TS_ProtoBuf->set_upperlimit(to_double(UpperLimit));}
    
    if(!AccuracyMethod_ID.empty()){
        if(AccuracyMethod_ID == "Relative"){
            TS_ProtoBuf->set_accuracymethod(0);
        } else if(AccuracyMethod_ID == "Absolute"){
            TS_ProtoBuf->set_accuracymethod(1);
        } else if(AccuracyMethod_ID == "Magnitudinal"){
            TS_ProtoBuf->set_accuracymethod(2);
        } else if(AccuracyMethod_ID == "RelAbsMix"){
            TS_ProtoBuf->set_accuracymethod(3);
        } else if(AccuracyMethod_ID == "Time"){
            TS_ProtoBuf->set_accuracymethod(4);
        };
    }
    
    if(!AcurracyTolerance.empty()){TS_ProtoBuf->set_accuracy(to_double(AcurracyTolerance));}
    if(!AcurracyTolerance_2.empty()){TS_ProtoBuf->set_accuracy_2(to_double(AcurracyTolerance_2));}
    if(!Crossing_Times.empty()){tokenize_string(Crossing_Times, TS_ProtoBuf, 1);}
    if(!Crossing_Amounts.empty()){tokenize_string(Crossing_Amounts, TS_ProtoBuf, 2);}
    if(!Filename.empty()){TS_ProtoBuf->set_file_name(Filename);}
    
    Internal_Rep_ptr->mutable_timeseries((int)TS_ID)
    ->mutable_specific()->mutable_does()
    ->set_allocated_amount_details(TS_ProtoBuf);

}

void EIR::Interface_Input::Set_EIR__Simulation__Time(
                         const Evolvix::Simulation_ID& Sim_ID,
                         const std::string& Time_Start,
                         const std::string& Time_Stop){
    EPB::Simulation_Does_Section_Fields *SimDoes_ProtoBuf = new  EPB::Simulation_Does_Section_Fields;
    
    SimDoes_ProtoBuf->set_time_start(to_double(Time_Start));
    SimDoes_ProtoBuf->set_time_stop(to_double(Time_Stop));
    
    Internal_Rep_ptr->mutable_simulation((int)Sim_ID)->mutable_specific()
    ->set_allocated_does(SimDoes_ProtoBuf);
    
}

void EIR::Interface_Input::Set_EIR__Simulation__DAE_IDAS_Details(
                        const Evolvix::Simulation_ID& Sim_ID,
                        const std::string& Relative_Tolerance,
                        const std::string& InitialStepsize)
{
    
    EPB::Field_Simulation_Details_DAE_IDAS_dense *DAE_IDAS_ProtoBuf = new  EPB::Field_Simulation_Details_DAE_IDAS_dense;
    
    Internal_Rep_ptr->mutable_simulation((int)Sim_ID)->mutable_specific()->mutable_is()->set_simulation_type("DAE_IDAS_Dense");
    
    DAE_IDAS_ProtoBuf->set_initialstepsize(to_double(InitialStepsize));
    DAE_IDAS_ProtoBuf->set_relativetolerance(to_double(Relative_Tolerance));
    Internal_Rep_ptr->mutable_simulation((int)Sim_ID)
    ->mutable_specific()->mutable_is()
    ->set_allocated_details_dae_idas_dense(DAE_IDAS_ProtoBuf);
    
}

void EIR::Interface_Input::Set_EIR__Simulation__SSA_SDM_Details(const Evolvix::Simulation_ID Sim_ID_vpar, const Evolvix::int64 Number_Of_Runs_vpar) {
    
    EPB::Field_Simulation_Details_SSA_SDM *SSA_SDM_Protobuf = new  EPB::Field_Simulation_Details_SSA_SDM;
    Internal_Rep_ptr->mutable_simulation((int)Sim_ID_vpar)->mutable_specific()->mutable_is()->set_simulation_type("SSA_SDM");
    
    Internal_Rep_ptr->
    mutable_simulation((int)Sim_ID_vpar)->
    mutable_specific()->
    mutable_is()->
    set_allocated_details_ssa_sdm(SSA_SDM_Protobuf);
    
    Internal_Rep_ptr->
    mutable_simulation((int)Sim_ID_vpar)->
    mutable_specific()->
    mutable_does()->
    set_number_of_runs(Number_Of_Runs_vpar);
}

void EIR::Interface_Input::Set_EIR__Part__Amount_Initial(
                                                         const Evolvix::Part_ID PT_ID,
                                                         const std::string& Init_Value ,
                                                         const std::string& EvolvixCalc_InitialAmount
)
{
    
    Internal_Rep_ptr->mutable_part((int)PT_ID)->
    mutable_specific()->mutable_does()->mutable_population()
    ->set_amount_initial_population(to_double(Init_Value));
    
    ELOG( ERROR_BY_CODER ) << "Log EIR::Interface_Input::Set_EIR__Part__Amount_Initial: EvolvixCalc_InitialAmount needs to be set!";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
    
}

void EIR::Interface_Input::Add_Rate(const std::string& Rate_vpar,
                                    const Evolvix::Action_ID Action_ID_vpar,
                                    const Evolvix::Item_ID NamespaceID_vpar,
                                    const std::string& UserName_rpar,
                                    const std::string& UserIndex_rpar,
                                    const std::string& SubCatName_rpar,
                                    const Evolvix::Item_ID SubCatID_vpar) {
    Protobuf::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Rate_Equation_Input* Protobuf_Rate_ptr
    =
    Internal_Rep_ptr->
    mutable_action((int)Action_ID_vpar)->
    mutable_specific()->
    mutable_does()->
    mutable_parttransformation_exponentialwaitingtime_forward()->
    add_rate_equation_input();
    
    Protobuf_Rate_ptr->
    mutable_content_source()->
    set_value_current(Rate_vpar);
}

bool EIR::Interface_Input::is_ID(const std::string& Potential_ID)
{
    return( strspn( Potential_ID.c_str(), "0123456789" ) == Potential_ID.size() );
}


void EIR::Interface_Input::tokenize_string(const std::string& str, EPB::Field_TimeSeries_Amount_Details* TS_ProtoBuf, int input)
{
    size_t val_num = 0;
    size_t current;
    size_t next = -1;
    std::string Observed_value;
    

    do {
        current = next + 1;
        next = str.find_first_of(",", current);
        Observed_value = str.substr(current, next - current);
        Observed_value.erase(remove_if(Observed_value.begin(), Observed_value.end(), isspace), Observed_value.end());
        
        switch (input) {
            case 0:
                TS_ProtoBuf->add_observed_part();
                if(is_ID(Observed_value)) {
                    TS_ProtoBuf->mutable_observed_part(val_num)->mutable_item_id()->set_current_id(to_Part_ID(Observed_value));
                } else {
                    if(Part_Name_To_ID_Map.find(Observed_value) == Part_Name_To_ID_Map.end()){
                        Get_Part_ID(0,Observed_value, "","",0);
                    }
                    TS_ProtoBuf->mutable_observed_part(val_num)->mutable_item_id()->set_current_id(Part_Name_To_ID_Map[Observed_value]);
                }
                break;

            case 1:
                TS_ProtoBuf->add_record_value_when_crossing_times(to_double(Observed_value));
                break;
                
            case 2:
                TS_ProtoBuf->add_record_time_when_crossing_amounts(to_double(Observed_value));
                break;
                
            default:
                break;
        }

        val_num++;
    }
    while (next != std::string::npos);

}
