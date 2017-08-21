///
///  @file  Worker_DAE_IDAS_Dense.cpp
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

#include "Evolvix_Headers/Workers/Worker_DAE_IDAS_Dense.hpp"





            /*

TODO next time: 
                // DEBUG Verbosity Infrastructure as imported and extended from Lion ANTLR parser
    
                if (  Debug_Parser_Verbosity    >=     
                        static_cast<long>(  DebugParser__DetailData_Initialization_enum ) 
                ) {
    
                    ELOG(STATE_ALL) << "Log E::Worker_SSA_SDM::Run:  Full detailed EIR "
                        "Quest data with rate equations in EIR from Interface_Transformer.cpp  "
                        "after initializing and before starting the Worker_SSA_SDM simulation: \n\n" 
                         << "  Changing the Cpp sources of E::Worker_SSA_SDM::Run    "
                        "COULD REPORT the whole EIR Memory HERE for debugging purposes by  "
                        "calling:  Int_Rep.Internal_Rep_ptr->DebugString()\n\n" 
                        //   << Int_Rep.Internal_Rep_ptr->DebugString()
                   ; 
                }


             */
    
    
    
    
//      Logger is enabled. Use as: 
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE






namespace E = Evolvix;

int main(int argc, char* argv[]) {
    E::Worker_DAE_IDAS_Dense myWorker;
    return myWorker.Initialize_And_Run(argc, argv);
}

E::Worker_DAE_IDAS_Dense::Worker_DAE_IDAS_Dense() {}

E::Worker_DAE_IDAS_Dense::~Worker_DAE_IDAS_Dense() {}

void E::Worker_DAE_IDAS_Dense::Run() {
    E::Model_Analyzer::DAE_IDAS_Dense DAE_Solver;


    std::cout << "Initializing the DAE_IDAS_Dense Worker" << std::endl << std::endl;
    ELOG(MILESTONE_ALL) << "Initializing the DAE_IDAS_Dense Worker.";
    DAE_Solver.Initialize(Int_Rep);
    
    E::Query::TimeSeries_Amounts_Manager TSM;
    TSM.Initialize(Int_Rep);
    
    std::cout << "Starting the DAE_IDAS_Dense Worker" << std::endl << std::endl;
    ELOG(MILESTONE_ALL) << "Starting the DAE_IDAS_Dense Worker.";


        // Record raw protobuff debug file if necessary
        //      std::stringstream Debug_Protobuf_Filename;
        //      Debug_Protobuf_Filename  << "Formatted_Protobuf_Base_Filename.str()" << ".2-DAE_IDAS_Dense-beforeSimulation.txt";
        //      std::fstream output(Debug_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
        //      output << Int_Rep.Internal_Rep_ptr->DebugString();      
        //      output.close();



            /*

TODO next time: 
                // DEBUG Verbosity Infrastructure as imported and extended from Lion ANTLR parser
    
                if (  Debug_Parser_Verbosity    >=     
                        static_cast<long>(  DebugParser__DetailData_Initialization_enum ) 
                ) {
    
                    ELOG(STATE_ALL) << "Log E::Worker_DAE_IDAS_Dense::Run:  Full detailed EIR "
                        "Quest data with rate equations in EIR from Interface_Transformer.cpp  "
                        "after initializing and before starting the DAE_IDAS_Dense simulation: \n\n" 
                         << "  Changing the Cpp sources of E::Worker_DAE_IDAS_Dense::Run    "
                        "COULD REPORT the whole EIR Memory HERE for debugging purposes by  "
                        "calling:  Int_Rep.Internal_Rep_ptr->DebugString()\n\n" 
                        //   << Int_Rep.Internal_Rep_ptr->DebugString()
                   ; 
                }


             */
    
        ELOG(STATE_ALL) << "Log E::Worker_DAE_IDAS_Dense::Run:  Full detailed EIR Quest data with rate equations in EIR from Interface_Transformer.cpp after initializing and before starting the DAE_IDAS_Dense simulation: \n\n" 
         << "  Changing the Cpp sources of E::Worker_DAE_IDAS_Dense::Run   COULD REPORT the whole EIR Memory HERE for debugging purposes by calling:  Int_Rep.Internal_Rep_ptr->DebugString()\n\n" 
       //   << Int_Rep.Internal_Rep_ptr->DebugString()
         ;          
            // Item     Int_Rep      is      of Type Evolvix::Internal_Rep::Interface_Output 
            // and has a public     Item    Internal_Rep_ptr   of Type   Protobuf::Quest*    which can give a ->DebugString()

    
    
    
    DAE_Solver.Start(TSM);
    ELOG(MILESTONE_ALL) << "DAE_IDAS_Dense finished.";
    
}
