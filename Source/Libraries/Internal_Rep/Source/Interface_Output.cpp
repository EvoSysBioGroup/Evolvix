///
///  @file  Interface_Output.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/18/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation#> 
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
namespace EIR = Evolvix::Internal_Rep;

EIR::Interface_Output::Interface_Output() : Internal_Rep_ptr(NULL) {
}

////////////////////////////////////////////////////////////////////////////////
/// Get all WorkUnit_Task that need to be done
EIR::Interface_Output::Interface_Output(Protobuf::Quest* const Internal_Rep_ptr_vpar) :
Internal_Rep_ptr(Internal_Rep_ptr_vpar) {
    Current_Simulation = 0;
    Current_Task = 0;
}

EIR::Interface_Output::~Interface_Output(){
}

void EIR::Interface_Output::Set_Internal_Rep(Protobuf::Quest* const Internal_Rep_ptr_vpar) {
    Internal_Rep_ptr = Internal_Rep_ptr_vpar;
}

double EIR::Interface_Output::Get_EIR__Rate(::Evolvix::Action_ID ID_vpar) const {
    std::string Rate = Internal_Rep_ptr->action(ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().rate_equation_input(0).content_source().value_current();
    return boost::lexical_cast<double>(Rate);
}

void EIR::Interface_Output::Set_EIR__Task__Task_ID(const Evolvix::Task_ID New_Task) {
    Current_Task = New_Task;
}

Evolvix::Item_ID EIR::Interface_Output::Get_EIR__Task__ID_Maximal () const {
    return 1;
}

bool EIR::Interface_Output::Get_EIR__Task__Exists ( const Evolvix::Task_ID ) const {
    return true;
}

int EIR::Interface_Output::Get_EIR__Simulation__Type (const Evolvix::Simulation_ID ID_vpar) const {
    
    if( Internal_Rep_ptr->simulation((int)ID_vpar).specific().is().simulation_type() == "DAE_IDAS_Dense"){
        return 1;
    } else {
        return 0;
    }
}

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense and SSA_SDM Required Inputs

void EIR::Interface_Output::Set_EIR__Simulation__Simulation_ID(const Evolvix::Simulation_ID New_Simulation) {
    Current_Simulation = New_Simulation;
}

Evolvix::Item_ID EIR::Interface_Output::Get_EIR__Simulation__ID_Maximal () const{
    return Internal_Rep_ptr->simulation_size();
}
double EIR::Interface_Output::Get_EIR__Time__Simulation_Start () const{
    return Internal_Rep_ptr->simulation((int)Current_Simulation).specific().does().time_start();
}
double EIR::Interface_Output::Get_EIR__Time__Simulation_Stop () const{
    return Internal_Rep_ptr->simulation((int)Current_Simulation).specific().does().time_stop();
}

std::string EIR::Interface_Output::Get_EIR__Part__User_Index(Evolvix::Item_ID ID_vpar) const{
    return Internal_Rep_ptr->part((int)ID_vpar).general().is().identity().userindex().value_current();
}
std::string EIR::Interface_Output::Get_EIR__Part__User_Name(Evolvix::Item_ID ID_vpar) const{
    return Internal_Rep_ptr->part((int)ID_vpar).general().is().identity().username().value_current();
}
Evolvix::Item_ID EIR::Interface_Output::Get_EIR__Part__ID_Maximal ( ) const{
    return (int)Internal_Rep_ptr->part_size();
}
bool EIR::Interface_Output::Get_EIR__Part__Exists(Evolvix::Part_ID ID_vpar) const{
    return
    Internal_Rep_ptr->part((int)ID_vpar).general().is().identity().item_id().current_id() == ID_vpar;
}
std::string EIR::Interface_Output::Get_EIR__Part__Memo_ID (Evolvix::Part_ID ID_vpar) const{
    return Internal_Rep_ptr->part((int)ID_vpar).general().is().identity().item_id().memo_id();
}

std::vector<std::string> EIR::Interface_Output::Get_EIR__Part_Memo_IDs() const {
    std::vector<std::string> Memo_IDs;
    size_t Max_Index = Internal_Rep_ptr->part_size();
    for(size_t i = 0; i < Max_Index; i++) {
        std::string Memo_ID =Internal_Rep_ptr->part((int)i).general().is().identity().item_id().memo_id();
        
        Memo_IDs.push_back(Memo_ID);
    }
    return Memo_IDs;
}

double EIR::Interface_Output::Get_EIR__Part__Lazy_Update(Evolvix::Part_ID ID_vpar) const {
    return Internal_Rep_ptr->part((int)ID_vpar).specific().does().population().lazyupdate_errortolerance().error_tolerance();
}

bool EIR::Interface_Output::Set_EIR__Part__Amount_Initial(std::string Part_Name_vpar, double Amount_vpar) {
    
    size_t Max_Index = Internal_Rep_ptr->part_size();
    
    //i will hold index of the matching part
    size_t Matching_Part_Index = 0;
    for(; Matching_Part_Index < Max_Index; ++Matching_Part_Index) {
        std::string Part_Name =Internal_Rep_ptr->part(Matching_Part_Index).general().is().identity().username().value_current();
        if(Part_Name_vpar == Part_Name) break;
    }
    
    if(Matching_Part_Index == Max_Index) return false;
    
    Internal_Rep_ptr->mutable_part(Matching_Part_Index)->
                      mutable_specific()->
                      mutable_does()->
                      mutable_population()->
                      set_amount_initial_population(Amount_vpar);
    return true;
}

bool EIR::Interface_Output::Set_EIR__Part__Lazy_Update_Tol(std::string Part_Name_vpar,
                                                           double Tol_vpar) {
    size_t Max_Index = Internal_Rep_ptr->part_size();
    
    //i will hold index of the matching part
    size_t Matching_Part_Index = 0;
    for(; Matching_Part_Index < Max_Index; ++Matching_Part_Index) {
        std::string Part_Name =Internal_Rep_ptr->part(Matching_Part_Index).general().is().identity().username().value_current();
        if(Part_Name_vpar == Part_Name) break;
    }
    
    if(Matching_Part_Index == Max_Index) return false;

    Internal_Rep_ptr->mutable_part(Matching_Part_Index)->
                      mutable_specific()->
                      mutable_does()->
                      mutable_population()->
                      mutable_lazyupdate_errortolerance()->
                      set_error_tolerance(Tol_vpar);
    return true;
}

double EIR::Interface_Output::Get_EIR__Part__Amount_Initial (Evolvix::Part_ID ID_vpar) const{
    return Internal_Rep_ptr->part((int)ID_vpar).specific().does().population().amount_initial_population();
}

std::vector<Evolvix::Action_ID> EIR::Interface_Output::Get_EIR__Part__Actions_Causing_Change(Evolvix::Part_ID ID_vpar) const {
    std::vector<Evolvix::Action_ID> Actions_Causing_Change;
    size_t Max_Index = Internal_Rep_ptr->part((int)ID_vpar).specific().does().population().amount_change_rate_causedby_action_compiled_size();
   
    for (size_t i=0; i < Max_Index; i++){
        Actions_Causing_Change.push_back( Internal_Rep_ptr->part((int)ID_vpar).specific().does().population().amount_change_rate_causedby_action_compiled((int)i).action_causing_change().current_id());
    }
    
    return Actions_Causing_Change;
}
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense Required Inputs
bool EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__Exists () const{
    return true;
}

double EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__InitialStepsize () const{
    return Internal_Rep_ptr->simulation((int)Current_Simulation).specific().is().details_dae_idas_dense().initialstepsize();
}
double EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__RelativeTolerance () const{
    return Internal_Rep_ptr->simulation((int)Current_Simulation).specific().is().details_dae_idas_dense().relativetolerance();
}
double EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__AbsoluteTolerance (Evolvix::Part_ID ID_vpar) const{
//    return Internal_Rep_ptr->simulation(Current_Task).specific().is().details_dae_idas_dense().absolutetolerance(ID_vpar);
    return 0.0;
}
Evolvix::Item_ID EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__ID_Maximal () const{
    return Internal_Rep_ptr->part_size();
}
bool EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__Exists(Evolvix::Item_ID) const{
    return true;
}
std::string EIR::Interface_Output::Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString(Evolvix::Part_ID ID_vpar) const{
    return Internal_Rep_ptr->part((int)ID_vpar).specific().does().population().part_amount_change_rate_total_compiled_muparser_dae();
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
/// Get a list of all Timeseries for this Task_ID
///
std::string EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__User_Name(Evolvix::TimeSeries_ID ID_vpar) const{
    return  Internal_Rep_ptr->timeseries((int)ID_vpar).general().is().identity().username().value_current();
    
}
Evolvix::TimeSeries_ID EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__ID_Maximal( ) const{
    return Internal_Rep_ptr->timeseries_size();
    
}
size_t EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries(ID_vpar).specific().does().amount_details().observed_part_size();
    
}
Evolvix::Part_ID EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Evolvix::TimeSeries_ID ID_vpar, Evolvix::Part_ID Observed_Part_ID_vpar) const{
    return Internal_Rep_ptr->timeseries(ID_vpar).specific().does().amount_details().observed_part(Observed_Part_ID_vpar).item_id().current_id();
    
}
std::string EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Observed_Part_Memo_ID(Evolvix::TimeSeries_ID ID_vpar, Evolvix::Part_ID Observed_Part_ID_vpar) const{
    return Internal_Rep_ptr->timeseries(ID_vpar).specific().does().amount_details().observed_part(Observed_Part_ID_vpar).item_id().memo_id();
    
}
bool EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Exists ( Evolvix::TimeSeries_ID ID_vpar ) const{
    return true;
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Time_Start (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().starttime();
    
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Time_Stop (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().stoptime();
    
}

std::vector<double> EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times(Evolvix::TimeSeries_ID ID_vpar) const{
    std::vector<double> Record_Amounts_When_Crossing_Times;
    for(int i = 0; i < Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().record_value_when_crossing_times_size(); i++) {
        Record_Amounts_When_Crossing_Times.push_back(Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().record_value_when_crossing_times(i));
    }
    return Record_Amounts_When_Crossing_Times;
    
}
std::vector<double> EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts(Evolvix::TimeSeries_ID ID_vpar) const{
    std::vector<double> Record_Times_When_Crossing_Amounts;
    for(int i = 0; i < Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().record_time_when_crossing_amounts_size(); i++) {
        Record_Times_When_Crossing_Amounts.push_back(Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().record_time_when_crossing_amounts(i));
    }
    return Record_Times_When_Crossing_Amounts;
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().lowerlimit();
    
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().upperlimit();
    
}
size_t EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Accuracy (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().accuracymethod();
    
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().accuracy();
    
}
double EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2 (Evolvix::TimeSeries_ID ID_vpar) const{
    return Internal_Rep_ptr->timeseries((int)ID_vpar).specific().does().amount_details().accuracy_2();
    
}

bool EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__Flux( Evolvix::TimeSeries_ID ID_vpar ) const {
    return Internal_Rep_ptr->timeseries(ID_vpar).specific().does().amount_details().timeseries_is_flux_through_actions();
}

bool EIR::Interface_Output::Get_EIR__TimeSeriesAmountsManager__PhaseDiagram( Evolvix::TimeSeries_ID ID_vpar ) const {
    return Internal_Rep_ptr->timeseries(ID_vpar).specific().does().amount_details().timeseries_is_phasediagram_not_sum();
}

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/// SSA_SDM Evolvix inputs
///
bool EIR::Interface_Output::Get_EIR__SSA_SDM_Task__Exists (Evolvix::Item_ID ID_vpar) const{
    return true;
}

Evolvix::int64 EIR::Interface_Output::Get_EIR__SSA_SDM_Number_Of_Runs(Evolvix::Simulation_ID Sim_ID_vpar) const {
    return Internal_Rep_ptr->simulation((int)Sim_ID_vpar).specific().does().number_of_runs();
}

double EIR::Interface_Output::Get_EIR__SSA_SDM_Task__Analyzer_Parameter__LazyUpdateThreshold(Evolvix::Item_ID ID_vpar) const{
    return 0;
}
Evolvix::Action_ID EIR::Interface_Output::Get_EIR__Action__ID_Maximal ( ) const{
    return Internal_Rep_ptr->action_size();
}
bool EIR::Interface_Output::Get_EIR__Action__Exists(Evolvix::Action_ID Action_ID_vpar) const{
    ::Evolvix::Internal_Rep::Protobuf::Action_Category myAction = Internal_Rep_ptr->action((int)Action_ID_vpar);

    return myAction.general().is().identity().item_id().current_id() == Action_ID_vpar;
}
std::string EIR::Interface_Output::Get_EIR__Action__PropensityFunction_MuParserString(Evolvix::Action_ID Action_ID_vpar) const{
    return Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().action_specific_rate_equation_instantiated_muparser();
}
std::vector<Evolvix::Part_ID> EIR::Interface_Output::Get_EIR__Action__AffectedBy_Part__ID(Evolvix::Action_ID Action_ID_vpar) const{
    std::vector<Part_ID> Affected_Parts;

    //add the parts_consumed
    size_t Max_Index = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed_size();
    for(size_t i = 0; i < Max_Index; i++) {
        Part_ID ID = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed((int)i).part_id().current_id();
        Affected_Parts.push_back(ID);
    }
    
    Max_Index = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_produced_size();
    for(size_t i = 0; i < Max_Index; i++) {
        Part_ID ID = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_produced((int)i).part_id().current_id();
        Affected_Parts.push_back(ID);
    }

    return Affected_Parts;
}

std::vector<Evolvix::Part_ID> EIR::Interface_Output::Get_EIR__Action__Parts_Consumed(Evolvix::Action_ID Action_ID_vpar) const{
    std::vector<Part_ID> Consumed_Parts;
    
    //add the parts_consumed
    size_t Max_Index = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed_size();
    for(size_t i = 0; i < Max_Index; i++) {
        Part_ID ID = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed((int)i).part_id().current_id();
        Consumed_Parts.push_back(ID);
    }
        
    return Consumed_Parts;
}

std::vector<Evolvix::Part_ID> EIR::Interface_Output::Get_EIR__Action__Parts_Produced(Evolvix::Action_ID Action_ID_vpar) const{
    std::vector<Part_ID> Produced_Parts;
    
    //add the parts_produced
    size_t Max_Index = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed_size();
    for(size_t i = 0; i < Max_Index; i++) {
        Part_ID ID = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward().part_consumed((int)i).part_id().current_id();
        Produced_Parts.push_back(ID);
    }
    
    return Produced_Parts;
}

std::string EIR::Interface_Output::Get_EIR__Action_Name(Evolvix::Action_ID ID_vpar) const {
    return Internal_Rep_ptr->action((int)ID_vpar).general().is().identity().username().value_parsed();
}

bool EIR::Interface_Output::Get_EIR__Action__AffectedBy_Part__Exists(Evolvix::Action_ID Action_ID_vpar) const{
     return true;
}
Evolvix::Part_ID EIR::Interface_Output::Get_EIR__Action__Affects_Part__ID_Maximal(Evolvix::Action_ID Action_ID_vpar) const{
    return (size_t)0;
}

bool EIR::Interface_Output::Get_EIR__Action__Affects_Part__Exists(Evolvix::Action_ID Action_ID_vpar) const{
     return true;
}

double EIR::Interface_Output::Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(Evolvix::Action_ID Action_ID_vpar, Evolvix::Part_ID Part_ID_vpar) const{
    std::vector<double> All_Amount_Changes;
    
    Protobuf::Field_Action_PartTransformation_ExponentialWaitingTime Transformation_Ref = Internal_Rep_ptr->action((int)Action_ID_vpar).specific().does().parttransformation_exponentialwaitingtime_forward();
    
    //look through the list of parts_consumed for Part_ID_vpar
    size_t Max_Index = Transformation_Ref.part_consumed_size();
    for(size_t i = 0; i < Max_Index; i++) {
        if(Transformation_Ref.part_consumed((int)i).part_id().current_id() == Part_ID_vpar) {
            double Change = Transformation_Ref.part_consumed((int)i).part_amount_change_size_static() *
                            Transformation_Ref.part_consumed((int)i).change_sign();
            All_Amount_Changes.push_back(Change);
        }
    }
    
    //look through the list of parts_produced for Part_ID_vpar
    Max_Index = Transformation_Ref.part_produced_size();
    for(size_t i = 0; i < Max_Index; i++) {
        if(Transformation_Ref.part_produced(i).part_id().current_id() == Part_ID_vpar) {
            double Change = Transformation_Ref.part_produced((int)i).part_amount_change_size_static() *
                            Transformation_Ref.part_produced((int)i).change_sign();
            All_Amount_Changes.push_back(Change);
        }
    }
    
    double NetChange = 0;
    std::vector<double>::iterator Amount_it = All_Amount_Changes.begin();
    for(; Amount_it != All_Amount_Changes.end(); ++Amount_it) {
        NetChange += *Amount_it;
    }
    return NetChange;
}
////////////////////////////////////////////////////////////////////////////////





