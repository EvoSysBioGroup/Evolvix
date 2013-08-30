/// 
///  @file  Main.cpp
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

// Coordinator
//
//  +   Executable initialization
//  +   Determine which file to parse from command line or default, and verify it's existence.
//  +   Create an protobuf message instance object and pass that to the parser with the file name

// Parser
//
//  +   Test file existence/access
//  +   Create quest message object
//  /   Determine if the file is a pb message stored to disk or ascii text Quest file
//  +   Parse the file by calling the Evolvix_Parser library that uses ANTLR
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
//  +   exec() to the worker script or dump in condor
//  +   Celebrate with some wine!
//

#include <sys/types.h>

#ifndef _WIN32
#include <unistd.h>
#else
#include <stdio.h>
#include <direct.h>
#endif

#include <iostream>
#include <fstream>
#include <string>

#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Parser.hpp"
#include "boost/filesystem.hpp"


namespace BFS = boost::filesystem;
namespace EPB = Evolvix::Internal_Rep::Protobuf;


void Print_Usage(char*);

void Print_Usage(char* Executable_Name){
        std::cerr << "Usage:  " << Executable_Name << "    Name_Of_Your_Evolvix_File" << std::endl;
        std::cerr << "Usage:  " << Executable_Name << "    Name_Of_Your_Evolvix_File" << std::endl;
}

int main(int argc, char* argv[]) {

    const std::string Test_Script_Path = "../../../../Evolvix_Application/scripts/_Run_Me_In_Terminal.sh";
    const std::string ODE_IDAS_Executable_Path = "../../../Worker/Debug";
    

///  @todo      Set up better command line arg handling code
///  @todo      Make a --condor arg to direct jobs to condor

	char cCurrentPath[FILENAME_MAX];

#ifdef _WIN32
	GetModuleFileName(NULL,cCurrentPath,_MAX_PATH);
#endif

////
//   Coordinator Initialization
////
    std::cout    << "Welcome to Evolvix!\n"
            << "Version 0.0.1 will end after processing your file " << std::endl ;

    BFS::path Application_File_Path = cCurrentPath;
    
////
//   Determine which file to parse from command line (or use default), and verify it's existence.
////
    BFS::path Quest_File_Path;
    bool default_file = false;
    
    if (argc > 2) {
        std::cerr << "\nYou entered too many arguments on the command line.\n\n" << std::endl;
        Print_Usage(argv[0]);
        return -1;
    }else if (argc == 2){
        Quest_File_Path = argv[1];
    }else{

#ifdef _WIN32

	BFS::path Default_Filename = "e.txt";
		
	Quest_File_Path = Application_File_Path.remove_filename();
	Quest_File_Path /= Default_Filename;

		
		
		//std::stringstream Build_Quest_Path;

		//Quest_File_Path = Application_File_Path.remove_filename();
		//Quest_File_Path.append(Default_Filename,Default_Filename.codecvt());

//		Build_Quest_Path << Application_File_Path.generic_string() << Default_Filename;
//		Quest_File_Path = Build_Quest_Path.str();

		std::cout << std::endl << Quest_File_Path << std::endl << std::endl;
#else
		Quest_File_Path = "./e.txt";
#endif
        default_file = true;
    }
    
    if (! BFS::exists(Quest_File_Path)) {
        if (default_file){
            std::cerr << "\nNo default file e.txt was found in the current working directory.\n\n" << std::endl;
        }else{
            std::cerr << "\nThe input argument: " << Quest_File_Path.string() << " was not found.";
            std::cerr << "Please check that the name is correct and that the file exists." << std::endl;
        }
        
        Print_Usage(argv[0]);
        return -1;

    }
    
        std::cout << "Processing quest file: " << Quest_File_Path.string() << std::endl ;
    

///  @todo      Determine if the file is text or a pre-parsed proto file

    
////
//   Create an protobuf message instance object and pass that to the parser with the file name
////
    Evolvix::Parser myParser;

    // Parses the actual file input
	EPB::Quest* Internal_Rep_ptr = myParser.Evolvix_File_Parsing_glob(Quest_File_Path.string().c_str());
    
    // Runs the demo model
    //EPB::Quest* Internal_Rep_ptr = myParser.Create_Predator_Prey_Internal_Rep();

    if (Internal_Rep_ptr == NULL){
        std::cerr << "Unhandled error in parser.  NULL was returned from processing: " << Quest_File_Path.string() << std::endl;
        return -1;
    }


    
////
//   Tell interface to convert to full (either in one func or in several steps)
////


    // For now we're just running all the transformers without checking if it's necessary.
    // This is probably more efficient than iterating through tasks and simulations to see if a particular
    // type of simulation is present.  This will also be handled by a post processing step for generalization
    // and easy analyzer expansion later, so it's not worth writing the code to iterate twice here.  (It
    // should be in the interface anyway...)


////
//   Dump to disk
////

    time_t Right_Now;
    struct tm * timeinfo;
    time (&Right_Now);
    timeinfo = localtime (&Right_Now);
    
    char Time_Stamp[80];
    strftime(Time_Stamp, 80, ".%Y%m%d_%H%M%S", timeinfo);
    
    std::stringstream Formatted_Protobuf_Filename;
    Formatted_Protobuf_Filename << Quest_File_Path.string() << Time_Stamp << ".epb";

    std::fstream output(Formatted_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);

    if(!Internal_Rep_ptr->SerializeToOstream(&output)){
        std::cerr << "Error in the coordinator: Failed to write protobuf file to disk" << std::endl;
        return -1;
    }

    output.close();

    std::stringstream run_cmd;
    run_cmd << "./scripts/Run_and_Plot.sh " << Formatted_Protobuf_Filename.str();

    std::system(run_cmd.str().c_str());


/*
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
                        Simulation_Count++; // = Simulation_Count + num_sims_run
                        break;
                case 1:
                    if(!Quest_Read.Get_EIR__SSA_SDM_Task__Exists(Current_Task_ID)){}//{throw exception}
                        //  if condor, write submit code
                        std::system(Test_Script_Path.c_str());
                        Simulation_Count++; // = Simulation_Count + num_sims_run
                        break;
            }
        }
    }

*/




////
//   Print debug_string
////

//    std::cout << Internal_Rep_ptr->DebugString();



////
//   Get summaries from Interface (Item counts, etc.)
////



    
  return 0;
}

