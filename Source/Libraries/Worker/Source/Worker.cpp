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


Worker::Worker() {
}

Worker::~Worker(){
}

void Worker::Initialize() {
    Task_ID Current_Task;
    Current_Task = 0;
    while(Current_Task != Interface_Worker.Get_EIR__Task__ID_Maximal()){
        switch(Interface_Worker.Get_EIR__Task__ModelAnalyzer_ID(Current_Task)){
            case 0:
                Model_Analyzer = SSA_SDM(new SSA_Solver);
                ;
            case 1:
                Model_Analyzer = DAE_IDAS_Dense(new DAE_Solver);
                ;
            
        }
    }
  ///             This code in the Worker will get the first valid task for the current Analyzer:
    ///                >
    ///                >    // preparations
    ///                >    MyCurrent_ModelAnalyzer_ID == Evolvix::InternalRep::
    ///                >            ProtoBuff:: GoTo_Enum_Uniquely_Identifying_Your_ModelAnalyzer ;
    ///                >
    ///                >    // walk over all Tasks stored in the Internal Representation for the given Quest
    ///                >    for (   Item_ID  External_Index_Task_ID = 0;      External_Index_Task_ID++;
    ///                >            External_Index_Task_ID  <  Get_EIR__Task__ID_Maximal ()   )
    ///                >    {
    ///                >        if (  Get_EIR__Task__Exists ( Task_ID ) == true ) { // The item exists.
    ///                >        if (  Get_EIR__Task__ModelAnalyzer_ID ( Task_ID ) == MyCurrent_ModelAnalyzer_ID ) { // Task for this Analyzer.
    ///                >
    ///                >            MyCurrent_ModelAnalyzer.Initialize ( Task_ID ); // Construct everything from the Task_ID
    ///                >            MyCurrent_ModelAnalyzer.Start ( );              // Do what ever needs to be done to run the analysis.
    ///                >
    ///                >        }   // Nothing to do if the task was not for MyCurrent_ModelAnalyzer
    ///                >        }   // Nothing to do if the task did not exist.
    ///                >    }   // look at the next task, as defined by the Internal Representation.
    ///                >    // by now all tasks for MyCurrent_ModelAnalyzer in the quest will have been computed.
    ///                >
    ///                >
}
