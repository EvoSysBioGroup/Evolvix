///
///  @file  Coordinator.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/26/13  Authors and contributors as listed in the corresponding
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


//////////////////////////////////////////////////////////////////////////////////////////
//
// Prototype Workflow steps:

// Evolvix
//  +   Executable initialization
//  +   Determine which file to parse from command line or default, and verify it's existence.
//  -   Tell the Coordinator to run the quest

// Coordinator
//
//  +   Create an protobuf message instance object and pass that to the parser with the file name

// Parser
//
//  +   Test file existence/access
//  +   Create quest message object
//  /   Determine if the file is a pb message stored to disk or ascii text Quest file
//  +   Parse the file by calling the Evolvix_Parser library
//  +   After parsing everything should be stored in the internal representation.

// Coordinator
//
//  +   Tell interface to convert to full (either in one func or in several steps)

// Interface
//
//  +   Perform Transformations

// Coordinator
//
//  +   Tell interface to dump to disk
//
//  +   Tell interface to print debug_string
//  -   Get summaries from Interface (Item counts, etc.)
//  +   Prep folder structure (Run folder, job folders, etc.)
//  +   Create worker threads and exec() to the worker or dump in condor
//

#include "Evolvix_Headers/Coordinator.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Parser.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include <string>

namespace E   = Evolvix;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

E::Coordinator::Coordinator() {

}

E::Coordinator::~Coordinator() {
    
}

void E::Coordinator::Run_Quest(BFS::path quest_file_path) {
    
    BFS::path Application_File_Path( BFS::initial_path<BFS::path>() );
    
    ////
    //   Create a parser object to parse the Quest file
    ////
    Evolvix::Parser myParser;

    // Parses the actual file input
    EPB::Quest* Internal_Rep_ptr = myParser.Evolvix_File_Parsing_glob(quest_file_path.string().c_str());
    
    if (Internal_Rep_ptr == NULL){
        std::stringstream exception_msg;
        exception_msg << "Unhandled error in parser.  NULL was returned from processing: " << quest_file_path.string();
        ELOG(CRITICAL) << exception_msg.str();
        throw E::Coordinator_Exception(exception_msg.str());
    }
     
    ////
    //   Dump Evolvix protobuf to disk
    ////

    time_t Right_Now;
    struct tm * timeinfo;
    time (&Right_Now);
    timeinfo = localtime (&Right_Now);

    char Time_Stamp[80];
    strftime(Time_Stamp, 80, ".%Y%m%d_%H%M%S", timeinfo);

    std::stringstream Formatted_Protobuf_Base_Filename;
    std::stringstream Formatted_Protobuf_Filename;
    Formatted_Protobuf_Base_Filename << quest_file_path.filename().string() << Time_Stamp;
    Formatted_Protobuf_Filename << Formatted_Protobuf_Base_Filename.str() << ".epb";

    std::fstream output(Formatted_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);

    if(!Internal_Rep_ptr->SerializeToOstream(&output)){
        std::stringstream exception_msg;
        exception_msg << "Error in the coordinator: Failed to write protobuf file to disk";
        ELOG(CRITICAL) << exception_msg.str();
        throw E::Coordinator_Exception(exception_msg.str());
    }
    output.close();

    ////
    //   Print debug file if necessary
    ////

    if (1 == 1) {
        std::stringstream Debug_Protobuf_Filename;
        Debug_Protobuf_Filename << Formatted_Protobuf_Base_Filename.str() << ".debug.txt";

        output.open(Debug_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
        output << Internal_Rep_ptr->DebugString();
        output.close();
    }
    
     
     
     ////
     //   Set up run command and execute simulator
     ////
     
     std::stringstream run_cmd;
     
     
    #ifdef _WIN32
        run_cmd << "\"\"" << Application_File_Path.string() << "\\Scripts\\Run_and_Plot.bat\" \"";
    #else
        run_cmd << "\"" << Application_File_Path.string() << "/Scripts/Run_and_Plot.sh\" \"";
    #endif
    
     run_cmd << quest_file_path.string() << "\" \"" << Formatted_Protobuf_Base_Filename.str() << "\" ";
     
     //std::cout << "Script text: " << run_cmd.str() << std::endl << std::endl;
     
     EIR::Interface_Output Quest_Read(Internal_Rep_ptr);
     Evolvix::uint64 Simulation_Count = 0;
     
     for (Evolvix::Task_ID Current_Task_ID = 0; Current_Task_ID < Quest_Read.Get_EIR__Task__ID_Maximal(); Current_Task_ID++)
     {
         if ( !Quest_Read.Get_EIR__Task__Exists( Current_Task_ID )){}//{throw exception}
         for (Evolvix::Simulation_ID Current_Simulation_ID = 0; Current_Simulation_ID < Quest_Read.Get_EIR__Simulation__ID_Maximal(); Current_Simulation_ID++)
         {
         Quest_Read.Set_EIR__Task__Task_ID(Current_Task_ID); // This currently does nothing, maybe some day it will...
         switch(Quest_Read.Get_EIR__Simulation__Type(Current_Simulation_ID)){
         
         case 0:
         if(!Quest_Read.Get_EIR__Simulation__DAE_IDAS_Dense__Exists()){}//{throw exception}
         //  if condor, write submit code
         //  if local, use std::system(xargs)
         //  std::system(Test_Script_Path.c_str());
         run_cmd << "stochastic";
         Simulation_Count++; // = Simulation_Count + num_sims_run
         break;
         case 1:
         if(!Quest_Read.Get_EIR__SSA_SDM_Task__Exists(Current_Task_ID)){}//{throw exception}
         run_cmd << "deterministic";
         Simulation_Count++; // = Simulation_Count + num_sims_run
         break;
         }
         #ifdef _WIN32
         run_cmd << "\"";
         #endif
         
         //std::cout << run_cmd.str().c_str() << std::endl;
         std::system(run_cmd.str().c_str());
         }
     }
}


