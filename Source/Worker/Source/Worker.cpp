///
///  @file  Worker.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 06/15/2013  Authors and contributors as listed in the corresponding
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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////


#include "Evolvix_Headers/Worker/Worker.hpp"

namespace E = Evolvix;

E::Worker::Worker(){
}

E::Worker::~Worker(){
}

void E::Worker::Initialize(Internal_Rep::Interface &InterData_rpar) {
    Interface_Worker = &InterData_rpar;
    Task_ID External_Index_Task_ID = 0;
    Interface_Worker->Set_EIR__Task__Task_ID(External_Index_Task_ID);
    while(External_Index_Task_ID != Interface_Worker->Get_EIR__Task__ID_Maximal()){
        if ( !Interface_Worker->Get_EIR__Task__Exists( External_Index_Task_ID )){ /*throw exception*/}
        switch(Interface_Worker->Get_EIR__Task__Model_Analyzer_ID()){
            case 0:
                if(!Interface_Worker->Get_EIR__SSA_SDM_Task__Exists(External_Index_Task_ID)){/*throw exception*/}
                Analyzer.push_back(new Model_Analyzer::SSA_SDM);
                break;
            case 1:
                if(!Interface_Worker->Get_EIR__DAE_IDAS_Dense_Task__Exists()){/*throw exception*/}
                Analyzer.push_back(new Model_Analyzer::DAE_IDAS_Dense);
                break;
            default:
                std::cout << "invalid model analyzer id";
                exit(EXIT_FAILURE);
            
        }
        TSM.push_back(Query::TimeSeries_Amounts_Manager());

        TSM.back().Initialize(InterData_rpar);
        TSM.back().Model_ref = Analyzer.back();
        Analyzer.back()->Initialize(InterData_rpar);

        External_Index_Task_ID++;
        Interface_Worker->Set_EIR__Task__Task_ID(External_Index_Task_ID);
    }
}

void E::Worker::Start() {
    Task_ID External_Index_Task_ID = 0;
    while(External_Index_Task_ID != Interface_Worker->Get_EIR__Task__ID_Maximal()){
        if ( !Interface_Worker->Get_EIR__Task__Exists( External_Index_Task_ID )){ /*throw exception*/}
        switch(Interface_Worker->Get_EIR__Task__Model_Analyzer_ID()){
            case 0:
                if(!Interface_Worker->Get_EIR__SSA_SDM_Task__Exists(External_Index_Task_ID)){/*throw exception*/}
                ;
            case 1:
                if(!Interface_Worker->Get_EIR__DAE_IDAS_Dense_Task__Exists()){/*throw exception*/}
        }
        Analyzer[External_Index_Task_ID]->Start(TSM[External_Index_Task_ID]);
        External_Index_Task_ID++;
        Interface_Worker->Set_EIR__Task__Task_ID(External_Index_Task_ID);
    }
}
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
