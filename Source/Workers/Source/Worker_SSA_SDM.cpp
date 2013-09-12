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

E::Worker_SSA_SDM::Worker_SSA_SDM() {}

E::Worker_SSA_SDM::~Worker_SSA_SDM() {}

void E::Worker::Start(const EIR::Interface_Output& IntRep_rpar) {
    E::Worker_SSA_SDM SDM_Worker;
    SDM_Worker.Start(IntRep_rpar);
}

void E::Worker_SSA_SDM::Start(const EIR::Interface_Output& IntRep_rpar) {
    E::Model_Analyzer::SSA_SDM SDM_Simulator;
    
    std::cout << "Initializing the SSA_SDM Worker." << std::endl << std::endl;
    ELOG(INFO) << "Initializing the SSA_SDM_Worker.";
    SDM_Simulator.Initialize(IntRep_rpar);
    
    E::Query::TimeSeries_Amounts_Manager TSM;
    TSM.Initialize(IntRep_rpar);
    
    std::cout << "Starting the SSA_SDM Worker." << std::endl << std::endl;
    ELOG(INFO) << "Starting the SSA_SDM_Worker.";
    SDM_Simulator.Start(TSM);
    ELOG(INFO) << "SSA_SDM_Worker finished.";
}
