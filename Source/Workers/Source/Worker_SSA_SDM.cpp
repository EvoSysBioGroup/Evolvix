///
///  @file  Worker_SSA_SDM.cpp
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

#include "Evolvix_Headers/Workers/Worker_SSA_SDM.hpp"

namespace E = ::Evolvix;
namespace EIR = ::Evolvix::Internal_Rep;
namespace EMA = ::Evolvix::Model_Analyzer;

int main(int argc, char* argv[]) {
    E::Worker_SSA_SDM myWorker;
    return myWorker.Initialize_And_Run(argc, argv);
}

E::Worker_SSA_SDM::Worker_SSA_SDM() {}

E::Worker_SSA_SDM::~Worker_SSA_SDM() {}

void E::Worker_SSA_SDM::Run() {
    E::Model_Analyzer::SSA_SDM SDM_Simulator;
    
    std::cout << "Initializing the SSA_SDM Worker." << std::endl << std::endl;
    ELOG(MILESTONE_ALL) << "Initializing the SSA_SDM_Worker.";
    SDM_Simulator.Initialize(Int_Rep);
    
    E::Query::TimeSeries_Amounts_Manager TSM;
    TSM.Initialize(Int_Rep);
    
    std::cout << "Starting the SSA_SDM Worker." << std::endl << std::endl;
    ELOG(MILESTONE_ALL) << "Starting the SSA_SDM_Worker.";
    
                ////
                //   Print raw parsed debug file if necessary
                ////
    
                if (1 == 1) {

                    std::stringstream Debug_Protobuf_Filename;
                    Debug_Protobuf_Filename << "Formatted_Protobuf_Base_Filename.str()" << ".2-debug-beforeSimulation.txt";
        
                    // std::fstream output(Debug_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
                    // output << Int_Rep.Internal_Rep_ptr->DebugString();          
                    
                        ELOG(STATE_ALL) << "Full detailed quest data from EIR before starting and after initializing simulation: \n\n" 
                         << Int_Rep.Internal_Rep_ptr->DebugString();          
                            // Int_Rep      is      Evolvix::Internal_Rep::Interface_Output 
                            // and has a public     Protobuf::Quest* Internal_Rep_ptr   
                            // that can give a ->DebugString()

                    // output.close();
                }
    
    SDM_Simulator.Start(TSM);
    ELOG(MILESTONE_ALL) << "SSA_SDM_Worker finished.";
}
