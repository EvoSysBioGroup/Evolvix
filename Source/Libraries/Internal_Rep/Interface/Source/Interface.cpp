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


Interface::Interface() {
}

Interface::~Interface(){
}


void Interface::Set_EIR__Task__Task_ID(Task_ID New_Task){
    Current_Task = New_Task;
}

Item_ID Interface::Get_EIR__Task__ID_Maximal (){
    return 0;
}

bool Interface::Get_EIR__Task__Exists ( Task_ID ){
    return 0;
}


Model_Analyzer_ID Interface::Get_EIR__Task__Model_Analyzer_ID (){
    return 0;
}

double Interface::Get_EIR__Time__Simulation_Start (){
    return 0;
}

double Interface::Get_EIR__Time__Simulation_Stop (){
    return 0;
}



bool Interface::Get_EIR__DAE_IDAS_Dense_Task__Exists (){
    return true;
}

double Interface::Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize (){
    return 0;
}




Item_ID Interface::Get_EIR__Part__ID_Maximal ( ){
    return 0;
}

bool Interface::Get_EIR__Part__Exists ( Item_ID ){
    return true;
}

Memo_ID Interface::Get_EIR__Part__Memo_ID ( Item_ID ){
    return 0;
}

double Interface::Get_EIR__Part__Count_Initial ( Item_ID ){
    return 0;
}



Item_ID Interface::Get_EIR__DAE_Equation__ID_Maximal (){
    return 0;
}
bool Interface::Get_EIR__DAE_Equation__Exists (Item_ID){
    return true;
}
std::string Interface::Get_EIR__DAE_Equation__MuParserString( Item_ID){
    return "a";
}








