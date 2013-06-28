/// 
///  @file  Interface.cpp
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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////


#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
namespace EIR = Evolvix::Internal_Rep;


////////////////////////////////////////////////////////////////////////////////
/// Get all WorkUnit_Task that need to be done
EIR::Interface::Interface() {
}

EIR::Interface::~Interface(){
}

void EIR::Interface::Link(Mock_Internal_Rep &Mock_rpar, std::string FileName) {
    
    std::fstream input(FileName.c_str(), std::ios::in | std::ios::binary);
    ProtoQuest.ParseFromIstream(&input);
    MA = &Mock_rpar;
}
void EIR::Interface::Set_EIR__Task__Task_ID(const Task_ID New_Task) {
    Current_Task = New_Task;
}

Evolvix::Item_ID EIR::Interface::Get_EIR__Task__ID_Maximal () const {
    return MA->Task_ID_Maximal;
}

bool EIR::Interface::Get_EIR__Task__Exists ( const Task_ID ) const {
    return MA->Task_bool;
}

int EIR::Interface::Get_EIR__Task__Model_Analyzer_ID () const {
    return MA->Model_Analyzer_ID;
}

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense and SSA_SDM Required Inputs
const double EIR::Interface::Get_EIR__Time__Simulation_Start () const{
    return ProtoQuest.simulation(Current_Task).specific().does().time_start();
}
const double EIR::Interface::Get_EIR__Time__Simulation_Stop () const{
    return ProtoQuest.simulation(Current_Task).specific().does().time_stop();
}
const std::string EIR::Interface::Get_EIR__Part__User_Index(Item_ID ID_vpar) const{
    return ProtoQuest.part(ID_vpar).general().is().identity().userindex().value_current();
}
const Evolvix::Item_ID EIR::Interface::Get_EIR__Part__ID_Maximal ( ) const{
    return ProtoQuest.part_size();
}
const bool EIR::Interface::Get_EIR__Part__Exists (Item_ID ID_vpar ) const{
 //   return ProtoQuest.part(ID_vpar).IsInitialized();
    return true;
}
const std::string EIR::Interface::Get_EIR__Part__Memo_ID ( Part_ID ID_vpar ) const{
    return ProtoQuest.part(ID_vpar).general().is().identity().item_id().memo_id();
}
const double EIR::Interface::Get_EIR__Part__Amount_Initial ( Part_ID ID_vpar ) const{
    return ProtoQuest.part(ID_vpar).specific().does().population().amount_initial_population();
}
const bool EIR::Interface::Get_EIR__Part__Exists(Part_ID ID_vpar ) const{
    return true;
}
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense Required Inputs
const bool EIR::Interface::Get_EIR__DAE_IDAS_Dense_Task__Exists () const{
//    return ProtoQuest.simulation(Current_Task).specific().IsInitialized();
    return true;
}
const double EIR::Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize () const{
    return ProtoQuest.simulation(Current_Task).specific().is().details_dae_idas_dense().initialstepsize();
}
const double EIR::Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__RelativeTolerance () const{
    return ProtoQuest.simulation(Current_Task).specific().is().details_dae_idas_dense().relativetolerance();
}
const double EIR::Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__AbsoluteTolerance (Part_ID ID_vpar) const{
//    return ProtoQuest.simulation(Current_Task).specific().is().details_dae_idas_dense().absolutetolerance(ID_vpar);
}
const Evolvix::Item_ID EIR::Interface::Get_EIR__DAE_Equation__ID_Maximal () const{
    return ProtoQuest.simulation(Current_Task).specific().is().details_dae_idas_dense().dae_equation_muparserstring_size();
}
const bool EIR::Interface::Get_EIR__DAE_Equation__Exists(Item_ID) const{
    return true;
}
const std::string EIR::Interface::Get_EIR__DAE_Equation__MuParserString( Item_ID ID_vpar ) const{
    return ProtoQuest.simulation(Current_Task).specific().is().details_dae_idas_dense().dae_equation_muparserstring(ID_vpar);
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
/// Get a list of all Timeseries for this Task_ID
///
const Evolvix::TimeSeries_ID EIR::Interface::Get_EIR__TimeSeriesAmountsManager__ID_Maximal ( ) const{
//    return ProtoQuest.timeseries_size();
    return MA->TSM_input.size();
}
const Evolvix::Part_ID EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Part_ID( TimeSeries_ID TS_ID_vpar) const{
 //   return ProtoQuest.timeseries(TS_ID_vpar).specific().does().amount_details().part().item_id().current_id();
    return MA->TSM_input[TS_ID_vpar].Part_ID;
}
const std::string EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Part_Memo_ID(TimeSeries_ID ID_vpar) const{
 //   return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().part(ID_vpar).item_id().memo_id();
    return MA->TSM_input[ID_vpar].Part_Memo_ID;
}
const bool EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Exists ( TimeSeries_ID ID_vpar ) const{
    return true;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Time_Start ( TimeSeries_ID ID_vpar ) const{
 //   return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().time_start(ID_vpar);
    return MA->TSM_input[ID_vpar].Time_Start;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Time_Stop ( TimeSeries_ID ID_vpar ) const{
 //   return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().time_stop(ID_vpar);
    return MA->TSM_input[ID_vpar].Time_Stop;
}
const size_t EIR::Interface::Get_EIR__TimeSeriesAmountsManager__TS_type ( TimeSeries_ID ID_vpar) const{
//    return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().timeseries_type(ID_vpar);
    return MA->TSM_input[ID_vpar].TS_type;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__ReportingTime_Interval ( TimeSeries_ID ID_vpar) const{
//    return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().reportingtime_interval(ID_vpar);
    return MA->TSM_input[ID_vpar].ReportingTime_Interval;
}
const std::string EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times ( TimeSeries_ID ID_vpar ) const{
//    return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().record_value_when_crossing_time(ID_vpar);
    return MA->TSM_input[ID_vpar].Record_Amounts_When_Crossing_Times;
}
const std::string EIR::Interface::Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts ( TimeSeries_ID ID_vpar ) const{
//    return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().record_time_when_crossing_amount(ID_vpar);
    return MA->TSM_input[ID_vpar].Record_Times_When_Crossing_Amounts;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value ( TimeSeries_ID ID_vpar ) const{
 //    return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().lowerlimit(ID_vpar);
    return MA->TSM_input[ID_vpar].LowerLimit_Value;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value ( TimeSeries_ID ID_vpar ) const{
 //   return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().upperlimit(ID_vpar);
    return MA->TSM_input[ID_vpar].UpperLimit_Value;
}
const size_t EIR::Interface::Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Measure ( TimeSeries_ID ID_vpar ) const{
 //   return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().accuracy(ID_vpar).changesexceeding_measure();
    return MA->TSM_input[ID_vpar].ChangesExceeding_Measure;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Limit_1 ( TimeSeries_ID ID_vpar ) const{
  //  return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().accuracy(ID_vpar).changesexceeding_limit_1();
    return MA->TSM_input[ID_vpar].ChangesExceeding_Limit_1;
}
const double EIR::Interface::Get_EIR__TimeSeriesAmountsManager__ChangesExceeding_Limit_2 ( TimeSeries_ID ID_vpar ) const{
  //  return ProtoQuest.timeseries(Current_Task).specific().does().amount_details().accuracy(ID_vpar).changesexceeding_limit_2();
    return MA->TSM_input[ID_vpar].ChangesExceeding_Limit_2;
}
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/// SSA_SDM Evolvix inputs
///
const bool EIR::Interface::Get_EIR__SSA_SDM_Task__Exists ( Item_ID ID_vpar ) const{
    return true;
}
const double EIR::Interface::Get_EIR__SSA_SDM_Task__Analyzer_Parameter__LazyUpdateThreshold ( Item_ID ID_vpar ) const{
    return 0;
}
const Evolvix::Action_ID EIR::Interface::Get_EIR__Action__ID_Maximal ( ) const{
    return MA->ActionsPartsTable.size();
}
const bool EIR::Interface::Get_EIR__Action__Exists ( Action_ID Action_ID_vpar ) const{
    return true;
}
const std::string EIR::Interface::Get_EIR__Action__PropensityFunction_MuParserString( Action_ID Action_ID_vpar ) const{
    return MA->PropensityFunctions[Action_ID_vpar];
}
const std::vector<Evolvix::Part_ID> EIR::Interface::Get_EIR__Action__AffectedBy_Part__ID(Action_ID Action_ID_vpar) const{
    return MA->PartsAffected(Action_ID_vpar);
}
const bool EIR::Interface::Get_EIR__Action__AffectedBy_Part__Exists( Action_ID Action_ID_vpar) const{
     return true;
}
const Evolvix::Part_ID EIR::Interface::Get_EIR__Action__Affects_Part__ID_Maximal(Action_ID Action_ID_vpar) const{
    return MA->ActionsPartsTable[Action_ID_vpar].size();
}
const bool EIR::Interface::Get_EIR__Action__Affects_Part__Exists(Action_ID Action_ID_vpar) const{
     return true;
}
const double EIR::Interface::Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction( Action_ID Action_ID_vpar, Part_ID Part_ID_vpar) const{
    return MA->ActionsPartsTable[Action_ID_vpar][Part_ID_vpar];
}
////////////////////////////////////////////////////////////////////////////////





