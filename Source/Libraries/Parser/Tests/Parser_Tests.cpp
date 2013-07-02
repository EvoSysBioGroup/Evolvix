/// 
///  @file  Parser.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/27/13  Authors and contributors as listed in the corresponding 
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

#define BOOST_TEST_MODULE "Parser_Tests"

#include "boost/test/unit_test.hpp"

#include "Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/SSA_SDM.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Output.hpp"

namespace EP = Evolvix::Parser;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

BOOST_AUTO_TEST_CASE(SSA_SDM_Predator_Prey) {
    EPB::Quest* Internal_Rep_ptr = new EPB::Quest();

    //setup the model
    EP::Parser MyParser(Internal_Rep_ptr);
    MyParser.Create_Predator_Prey_Internal_Rep();
    
    EIR::Interface_Output Interface_Out(Internal_Rep_ptr);
    EIR::Interface_Transformer Transformer(Internal_Rep_ptr);
    
    //run SDM
    Evolvix::Model_Analyzer::SSA_SDM SDM_Sim;
    Evolvix::Query::TimeSeries_Amounts_Manager TSM;
    Interface_Out.Set_EIR__Simulation__Simulation_ID(0);
    Transformer.Construct_muParser_Expressions_SSA();
    TSM.Initialize(Interface_Out);
    SDM_Sim.Initialize(Interface_Out);
    SDM_Sim.Start(TSM);
}