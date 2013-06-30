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

#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

EIR::Interface_Input::Interface_Input() : Internal_Rep_ptr(NULL) {}

EIR::Interface_Input::Interface_Input(EPB::Quest* const Internal_Rep_ptr_vpar) :
    Internal_Rep_ptr(Internal_Rep_ptr_vpar) {}

Evolvix::Part_ID EIR::Interface_Input::Get_Part_ID(const Evolvix::Item_ID Namespace_ID_vpar,
                                                   const std::string& Part_Name_rpar,
                                                   Evolvix::Item_ID User_Part_Index_vpar,
                                                   const std::string& SubCat_Name_rpar,
                                                   Evolvix::Item_ID SubCat_ID_vpar)
{
    if(Part_Name_To_ID_Map.find(Part_Name_rpar) == Part_Name_To_ID_Map.end()) {
        Evolvix::Part_ID ID = Next_Part_ID++;
        Part_Name_To_ID_Map[Part_Name_rpar] = ID;
        
        Internal_Rep_ptr->add_part();
        
        Internal_Rep_ptr->
        mutable_part(ID)->
        mutable_general()->
        mutable_is()->
        mutable_identity()->
        mutable_item_id()->
        set_final_id(ID);
        
        return ID;
    }
    return Part_Name_To_ID_Map[Part_Name_rpar];
}

Evolvix::Part_ID EIR::Interface_Input::Get_Part_ID(){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_part();
    
    Part_ID PT_ID = Internal_Rep_ptr->part_size()-1;
    std::string MemoID = "Part_" + int_to_string(PT_ID);
    
    Item_ProtoBuf->set_current_id(PT_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_part(PT_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return PT_ID;
}

Evolvix::TimeSeries_ID EIR::Interface_Input::Get_TimeSeries_ID(){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_timeseries();
    
    TimeSeries_ID TS_ID = Internal_Rep_ptr->timeseries_size()-1;
    std::string MemoID = "TimeSeries_" + int_to_string(TS_ID);
    
    Item_ProtoBuf->set_current_id(TS_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_timeseries(TS_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return TS_ID;
}

Evolvix::Simulation_ID EIR::Interface_Input::Get_Simulation_ID(){
    
    EPB::Item_ID_Core *Item_ProtoBuf = new EPB::Item_ID_Core;
    Internal_Rep_ptr->add_simulation();
    
    Simulation_ID Sim_ID = Internal_Rep_ptr->simulation_size()-1;
    std::string MemoID = "Simulation_" + int_to_string(Sim_ID);
    
    Item_ProtoBuf->set_current_id(Sim_ID);
    Item_ProtoBuf->set_memo_id(MemoID);
    
    Internal_Rep_ptr->mutable_simulation(Sim_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    set_allocated_item_id(Item_ProtoBuf);
    
    return Sim_ID;
}

void EIR::Interface_Input::Add_Part_Details(
                const Part_ID PT_ID,
                const std::string& Init_Value,
                const std::string& UserName,
                const std::string& UserIndex)
{
    
    Internal_Rep_ptr->mutable_part(PT_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    mutable_userindex()->set_value_current(UserIndex);

    Internal_Rep_ptr->mutable_part(PT_ID)->
    mutable_general()->mutable_is()->mutable_identity()->
    mutable_username()->set_value_current(UserName);
    
    Internal_Rep_ptr->mutable_part(PT_ID)->
    mutable_specific()->mutable_does()->mutable_population()
    ->set_amount_initial_population(to_double(Init_Value));
    
=======

Evolvix::Action_ID EIR::Interface_Input::Get_Action_ID(Evolvix::Item_ID Namespace_ID_vpar,
                                                       const std::string& Action_Name_rpar,
                                                       Evolvix::Item_ID User_Index_vpar,
                                                       const std::string& SubCat_Name_rpar,
                                                       Evolvix::Item_ID SubCat_ID_vpar)
{
    Evolvix::Action_ID ID = Next_Action_ID++;
    
    Internal_Rep_ptr->add_action();
    
    Internal_Rep_ptr->
    mutable_action(ID)->
    mutable_general()->
    mutable_is()->
    mutable_identity()->
    mutable_item_id()->
    set_final_id(ID);
    
    return ID;
}

void EIR::Interface_Input::Add_Part_Transformation(const Evolvix::Item_ID Namespace_ID_vpar,
                                                   const Evolvix::Action_ID Action_ID_vpar,
                                                   const std::string& Part_Name_rpar,
                                                   const double Sign_vpar,
                                                   const double Amount_vpar,
                                                   const double Amount_For_Propensity_vpar,
                                                   const std::string& Interaction_rpar)
{
    if(Part_Name_To_ID_Map.find(Part_Name_rpar) == Part_Name_To_ID_Map.end()) throw "Attemped to add invalid part to an action's events.";
    
    
    EPB::Field_Action_PartTransformation_ExponentialWaitingTime* Transformation_ptr
        =  
        Internal_Rep_ptr->
        mutable_action(Action_ID_vpar)->
        mutable_specific()->
        mutable_does()->
        mutable_parttransformation_exponentialwaitingtime_forward();
    
    if(Interaction_rpar == "Consumed") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
        Part_Affected_ptr = Transformation_ptr->add_part_consumed();
        Part_Affected_ptr->mutable_part_id()->set_final_id(Part_Name_To_ID_Map[Part_Name_rpar]);
        Part_Affected_ptr->set_part_amount_change_size_static(Amount_vpar);
        Part_Affected_ptr->set_change_sign(Sign_vpar);
    }
    else if(Interaction_rpar == "Produced") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Event_Part_Affected* Part_Affected_ptr;
        Part_Affected_ptr = Transformation_ptr->add_part_produced();
        Part_Affected_ptr->mutable_part_id()->set_final_id(Part_Name_To_ID_Map[Part_Name_rpar]);
        Part_Affected_ptr->set_part_amount_change_size_static(Amount_vpar);
        Part_Affected_ptr->set_change_sign(Sign_vpar);
    }
    else if(Interaction_rpar == "Modifying") {
        EPB::Field_Action_PartTransformation_ExponentialWaitingTime_Action_Part_Modifying* Part_Modifying_ptr;
        Part_Modifying_ptr = Transformation_ptr->add_part_ratemodifying();
        Part_Modifying_ptr->mutable_part_id()->set_final_id(Part_Name_To_ID_Map[Part_Name_rpar]);
    }
    else {
       throw "Added an invalid type of part transformation"; 
    }
>>>>>>> 3d7ace423fee330878eb13dfaf203c3e8af6f769
}

void EIR::Interface_Input::Add_TimeSeries_Details(
                 const Simulation_ID& TS_ID,                // TimeSeries_ID
                 const std::string& Observed_Part,          // Part_ID
                 const std::string& StartTime,              // Time_Start
                 const std::string& StopTime,               // EndTime
                 const std::string& LowerLimit,             // LowerLimit_Value [ DEFAULT = 0 ]
                 const std::string& UpperLimit,             // UpperLimit_Value [ DEFAULT = 0 ]
                 const std::string& AccuracyMethod_ID,      // Accuracy [DEFAULT=0] 0 = None, 1 = Relative, 2 = Abs, 3 = Log
                 const std::string& AcurracyTolerance,      // AcurracyTolerance [ DEFAULT = 0 ]
                 const std::string& AcurracyTolerance_2,    // AcurracyTolerance_2 [ DEFAULT = 0 ]
                 const std::string& ReportingTime_Interval, // ReportingTime_Interval [ DEFAULT = 0 ]
                 const std::string& Crossing_Times,         // Crossing_Times [ DEFAULT empty ]
                 const std::string& Crossing_Amounts,       // Crossing_Amounts [ DEFAULT empty ]
                 const std::string& Filename )              // File_Name  [ DEFAULT empty ]
{
    EPB::Field_TimeSeries_Amount_Details *TS_ProtoBuf = new EPB::Field_TimeSeries_Amount_Details;
        
    TS_ProtoBuf->mutable_observed_part()->mutable_item_id()->set_current_id(to_Part_ID(Observed_Part));
    TS_ProtoBuf->set_starttime(to_double(StartTime));
    TS_ProtoBuf->set_stoptime(to_double(StopTime));
    if(!LowerLimit.empty()){TS_ProtoBuf->set_lowerlimit(to_double(LowerLimit));}
    if(!UpperLimit.empty()){TS_ProtoBuf->set_upperlimit(to_double(UpperLimit));}
    if(!AccuracyMethod_ID.empty()){TS_ProtoBuf->set_accuracymethod(to_int32(AccuracyMethod_ID));}
    if(!AcurracyTolerance.empty()){TS_ProtoBuf->set_accuracy(to_int32(AcurracyTolerance));}
    if(!AcurracyTolerance_2.empty()){TS_ProtoBuf->set_accuracy_2(to_int32(AcurracyTolerance_2));}
    if(!ReportingTime_Interval.empty()){TS_ProtoBuf->set_reportingtime_interval(to_double(ReportingTime_Interval));}
    if(!Crossing_Times.empty()){TS_ProtoBuf->set_record_value_when_crossing_times(Crossing_Times);}
    if(!Crossing_Amounts.empty()){TS_ProtoBuf->set_record_time_when_crossing_amounts(Crossing_Amounts);}
    if(!Crossing_Amounts.empty()){TS_ProtoBuf->set_file_name(Filename);}
    
    Internal_Rep_ptr->mutable_timeseries(TS_ID)
    ->mutable_specific()->mutable_does()
    ->set_allocated_amount_details(TS_ProtoBuf);

}

void EIR::Interface_Input::Add_Simulation_Time(
                         const Simulation_ID& Sim_ID,
                         const std::string& Time_Start,
                         const std::string& Time_Stop){
    EPB::Simulation_Does_Section_Fields *SimDoes_ProtoBuf = new  EPB::Simulation_Does_Section_Fields;
    
    SimDoes_ProtoBuf->set_time_start(to_double(Time_Start));
    SimDoes_ProtoBuf->set_time_stop(to_double(Time_Stop));
    
    Internal_Rep_ptr->mutable_simulation(Sim_ID)->mutable_specific()
    ->set_allocated_does(SimDoes_ProtoBuf);
    
}

void EIR::Interface_Input::Add_DAE_IDAS_Details(
                        const Simulation_ID& Sim_ID,
                        const std::string& Relative_Tolerance,
                        const std::string& InitialStepsize,
                        const std::vector<std::string>& muEquations)
{
    
    EPB::Field_Simulation_Details_DAE_IDAS_dense *DAE_IDAS_ProtoBuf = new  EPB::Field_Simulation_Details_DAE_IDAS_dense;
    
    Internal_Rep_ptr->mutable_simulation(Sim_ID)->mutable_specific()->mutable_is()->set_simulation_type(1);
    
    DAE_IDAS_ProtoBuf->set_initialstepsize(to_double(InitialStepsize));
    DAE_IDAS_ProtoBuf->set_relativetolerance(to_double(Relative_Tolerance));
    for (int i = 0; i < muEquations.size(); i++){DAE_IDAS_ProtoBuf->add_dae_equation_muparserstring(muEquations[i].c_str());}
    
    Internal_Rep_ptr->mutable_simulation(Sim_ID)
    ->mutable_specific()->mutable_is()
    ->set_allocated_details_dae_idas_dense(DAE_IDAS_ProtoBuf);
    
}

