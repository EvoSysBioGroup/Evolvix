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

////////////////////////////////////////////////////////////////////////////////
/// Get all WorkUnit_Task that need to be done
Interface::Interface() {
}

Interface::~Interface(){
}

void Interface::Link(Mock_up &Mock_rpar) {
    MA = &Mock_rpar;
}
void Interface::Set_EIR__Task__Task_ID(const Task_ID New_Task) {
    Current_Task = New_Task;
}

Item_ID Interface::Get_EIR__Task__ID_Maximal () const {
    return MA->Task_ID_Maximal;
}

bool Interface::Get_EIR__Task__Exists ( const Task_ID ) const {
    return MA->Task_bool;
}

Model_Analyzer_ID Interface::Get_EIR__Task__Model_Analyzer_ID () const {
=======
int Interface::Get_EIR__Task__Model_Analyzer_ID (){
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    return MA->Model_Analyzer_ID;
}

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense and SSA_SDM Required Inputs
double Interface::Get_EIR__Time__Simulation_Start () const {
    return MA->Initial_Time;
}

double Interface::Get_EIR__Time__Simulation_Stop () const {
    return MA->Time_Stop;
}

std::string Interface::Get_EIR__Part__User_Index(const Item_ID ID_vpar) const {
    return MA->TSM_input[ID_vpar].Part_UserIndex;
}

Item_ID Interface::Get_EIR__Part__ID_Maximal ( ) const {
    return MA->NumberOfEquations;
}

bool Interface::Get_EIR__Part__Exists ( const Item_ID ) const {
    return true;
}

Memo_ID Interface::Get_EIR__Part__Memo_ID ( const Item_ID ID_vpar ) const {
    return MA->muVariables[ID_vpar];
}

double Interface::Get_EIR__Part__Count_Initial ( const Item_ID ID_vpar ) const {
=======
const double Interface::Get_EIR__Time__Simulation_Start () const{
    return MA->Initial_Time;
}

const double Interface::Get_EIR__Time__Simulation_Stop () const{
    return MA->Time_Stop;
}

const std::string Interface::Get_EIR__Part__User_Index(Item_ID ID_vpar) const{
    return MA->TSM_input[ID_vpar].Part_UserIndex;
}

const Item_ID Interface::Get_EIR__Part__ID_Maximal ( ) const{
    return MA->NumberOfEquations;
}

const bool Interface::Get_EIR__Part__Exists ( Item_ID ) const{
    return true;
}

const std::string Interface::Get_EIR__Part__Memo_ID ( Item_ID ID_vpar ) const{
    return MA->muVariables[ID_vpar];
}

const double Interface::Get_EIR__Part__Count_Initial ( Item_ID ID_vpar ) const{
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    return MA->Initial_Counts[ID_vpar];
}
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
/// DAE_IDAS_Dense Required Inputs
bool Interface::Get_EIR__DAE_IDAS_Dense_Task__Exists () const {
    return true;
}

double Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize () const {
    return MA->InitialStepsize;
}

double Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__RelativeTolerance () const {
    return MA->Relative_Tolerance;
}

std::vector<double> Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__AbsoluteTolerance () const {
    return MA->Absolute_Tolerance;
}

Item_ID Interface::Get_EIR__DAE_Equation__ID_Maximal () const {
    return MA->muEquations.size();
}
bool Interface::Get_EIR__DAE_Equation__Exists (const Item_ID) const {
    return true;
}
std::string Interface::Get_EIR__DAE_Equation__MuParserString( const Item_ID ID_vpar ) const {
=======
const bool Interface::Get_EIR__DAE_IDAS_Dense_Task__Exists () const{
    return true;
}

const double Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize () const{
    return MA->InitialStepsize;
}

const double Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__RelativeTolerance () const{
    return MA->Relative_Tolerance;
}

const std::vector<double> Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__AbsoluteTolerance () const{
    return MA->Absolute_Tolerance;
}

const Item_ID Interface::Get_EIR__DAE_Equation__ID_Maximal () const{
    return MA->muEquations.size();
}
const bool Interface::Get_EIR__DAE_Equation__Exists (Item_ID) const{
    return true;
}
const std::string Interface::Get_EIR__DAE_Equation__MuParserString( Item_ID ID_vpar ) const{
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    return MA->muEquations[ID_vpar];
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
/// Get a list of all Timeseries for this Task_ID
///
Item_ID Interface::Get_EIR__TimeSeriesCountManager__ID_Maximal ( ) const {
    return MA->TSM_input.size();
}
Part_ID Interface::Get_EIR__TimeSeriesCountManager__Part_ID(const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].Part_ID;
}
std::string Interface::Get_EIR__TimeSeriesCountManager__Part_Memo_ID(const Item_ID ID_vpar) const {
    return MA->TSM_input[ID_vpar].Part_Memo_ID;
}
bool Interface::Get_EIR__TimeSeriesCountManager__Exists ( const Item_ID ID_vpar ) const {
    return true;
}
double Interface::Get_EIR__TimeSeriesCountManager__StartTime ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].StartTime;
}
double Interface::Get_EIR__TimeSeriesCountManager__StopTime ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].EndTime;
}
size_t Interface::Get_EIR__TimeSeriesCountManager__TS_type ( const Item_ID ID_vpar) const {
    return MA->TSM_input[ID_vpar].TS_type;
}
double Interface::Get_EIR__TimeSeriesCountManager__ReportingTime_Interval ( const Item_ID ID_vpar) const {
    return MA->TSM_input[ID_vpar].ReportingTime_Interval;
}
std::string Interface::Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].Record_Counts_When_Crossing_Times;
}

std::string Interface::Get_EIR__TimeSeriesCountManager__Record_Times_When_Crossing_Counts ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].Record_Times_When_Crossing_Counts;
}
double Interface::Get_EIR__TimeSeriesCountManager__LowerLimit_Value ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].LowerLimit_Value;
}
double Interface::Get_EIR__TimeSeriesCountManager__UpperLimit_Value ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].UpperLimit_Value;
}
size_t Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].ChangesExceeding_Measure;
}
double Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1 ( const Item_ID ID_vpar ) const {
    return MA->TSM_input[ID_vpar].ChangesExceeding_Limit_1;
}
double Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2 ( const Item_ID ID_vpar ) const {
=======
const Item_ID Interface::Get_EIR__TimeSeriesCountManager__ID_Maximal ( ) const{
    return MA->TSM_input.size();
}
const Part_ID Interface::Get_EIR__TimeSeriesCountManager__Part_ID(Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].Part_ID;
}
const std::string Interface::Get_EIR__TimeSeriesCountManager__Part_Memo_ID(Item_ID ID_vpar) const{
    return MA->TSM_input[ID_vpar].Part_Memo_ID;
}
const bool Interface::Get_EIR__TimeSeriesCountManager__Exists ( Item_ID ID_vpar ) const{
    return true;
}
const double Interface::Get_EIR__TimeSeriesCountManager__StartTime ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].StartTime;
}
const double Interface::Get_EIR__TimeSeriesCountManager__StopTime ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].EndTime;
}
const size_t Interface::Get_EIR__TimeSeriesCountManager__TS_type ( Item_ID ID_vpar) const{
    return MA->TSM_input[ID_vpar].TS_type;
}
const double Interface::Get_EIR__TimeSeriesCountManager__ReportingTime_Interval ( Item_ID ID_vpar) const{
    return MA->TSM_input[ID_vpar].ReportingTime_Interval;
}
const std::string Interface::Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].Record_Counts_When_Crossing_Times;
}

const std::string Interface::Get_EIR__TimeSeriesCountManager__Record_Times_When_Crossing_Counts ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].Record_Times_When_Crossing_Counts;
}
const double Interface::Get_EIR__TimeSeriesCountManager__LowerLimit_Value ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].LowerLimit_Value;
}
const double Interface::Get_EIR__TimeSeriesCountManager__UpperLimit_Value ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].UpperLimit_Value;
}
const size_t Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].ChangesExceeding_Measure;
}
const double Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1 ( Item_ID ID_vpar ) const{
    return MA->TSM_input[ID_vpar].ChangesExceeding_Limit_1;
}
const double Interface::Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2 ( Item_ID ID_vpar ) const{
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    return MA->TSM_input[ID_vpar].ChangesExceeding_Limit_2;
}
////////////////////////////////////////////////////////////////////////////////








