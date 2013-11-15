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

#include <Evolvix_Headers/Workers/Worker.hpp>

namespace E = ::Evolvix;

int main(int argc, char* argv[]) {
    try {
        E::Worker Worker(argc, argv);
        
        //do not continue if the user is just using the --help option
        if(Worker.Help_Opt_Used()) return 0;

        std::cout << "Evolvix Worker Version 0.1.6 is starting."
                  << std::endl <<std::endl;
        
        ELOG(INFO) << "Starting the Worker.";
        Worker.Load_Quest();
        //Worker.Start(IntRep);
    } catch(const E::Worker_Exception& Ex_rpar) {
        ELOG(ERROR) << Ex_rpar.what();
        return 1;
    }
    return 0;
    
    /// @todo Provide a way for ELOG to "tee" messages to screen
    

    
    /*
     // Write a debug EIR to file before transforming.
     // Give it the same name as the epb file with some addon
     std::string Quest_Path_AsParsed = Quest_Path + ".AsParsed.txt";
     std::ofstream Quest_Stream_AsParsed (Quest_Path_AsParsed.c_str(), std::ios::out | std::ios::trunc);
     //Quest_Stream_AsParsed << Internal_Rep_ptr->DebugString() ;
     if(!  Quest_Stream_AsParsed  ) {
     ELOG(ERROR) << "Failed to write Quest_Stream_AsParsed in Worker.";
     return 1;
     }
     Quest_Stream_AsParsed.close();*/
    
    
  
    /*
     // std::cout << Internal_Rep_ptr->DebugString() ;
     
     // Write a debug EIR to file after transforming.
     // Give it the same name as the epb file with some addon
     
     std::string Quest_Path_AsExpanded = Quest_Path + ".AsExpanded.txt";
     std::ofstream Quest_Stream_AsExpanded (Quest_Path_AsExpanded.c_str(), std::ios::out | std::ios::trunc);
     //Quest_Stream_AsExpanded << Internal_Rep_ptr->DebugString() ;
     if(!  Quest_Stream_AsExpanded ) {
     ELOG(ERROR) << "Failed to write Quest_Stream_AsExpanded in Worker.";
     return 1;
     }
     Quest_Stream_AsExpanded.close();
     
     // DEBUG Protofile to screen:  std::cout << Internal_Rep_ptr->DebugString();
     */

        /*
         // Write a debug EIR to file after transforming.
         // Give it the same name as the epb file with some addon
         std::string Quest_Path_AfterSio on mulation_error = Quest_Path + ".AfterSimulation_error.txt";
         std::ofstream Quest_Stream_AfterSimulation_error (Quest_Path_AfterSimulation_error.c_str(), std::ios::out | std::ios::trunc);
         //Quest_Stream_AfterSimulation_error << Internal_Rep_ptr->DebugString() ;
         
         if(!  Quest_Stream_AfterSimulation_error ) {
         ELOG(ERROR) << "Failed to write Quest_Stream_AfterSimulation_error in Worker.";
         return 1;
         }
         
         Quest_Stream_AfterSimulation_error.close();
         return 1;*/
    
    /*
     // Write a debug EIR to file after transforming.
     // Give it the same name as the epb file with some addon
     std::string Quest_Path_AfterSimulation = Quest_Path + ".AfterSimulation.txt";
     std::ofstream Quest_Stream_AfterSimulation (Quest_Path_AfterSimulation.c_str(), std::ios::out | std::ios::trunc);
     //Quest_Stream_AfterSimulation << Internal_Rep_ptr->DebugString() ;
     if(!  Quest_Stream_AfterSimulation ) {
     ELOG(ERROR) << "Failed to write Quest_Stream_AfterSimulation in Worker.";
     return 1;
     }
     
     Quest_Stream_AfterSimulation.close();*/
}

E::Worker::Worker() {}

E::Worker::Worker(int argc_vpar, char* argv_vpar[])
    : Opts_Desc("Allowed options:") {
    Set_Opts(argc_vpar, argv_vpar);
}

void E::Worker::Set_Opts(int argc_vpar, char* argv_vpar[]) {
    namespace PO = ::boost::program_options;
    
    try {
        Opts_Desc.add_options()
        ("help,h", "Produce help message.")
        ("quest,q", PO::value<std::string>(), "Set Evolvix quest path.")
        ;
        
        Pos_Opts_Desc.add("quest", 1); //the "1" means max # of quests is 1
        
        PO::store(PO::command_line_parser(argc_vpar, argv_vpar)
                  .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
                  Var_Map);
        PO::notify(Var_Map);
        
        //return if "help" was chosen
        if(Var_Map.count("help")) {
            std::cout << std::endl
            << "Worker_CFD [Quest_File] [options]"
            << std::endl << std::endl
            << Opts_Desc << std::endl;
        }
    }
    catch(std::exception& Ex_rpar) {
        std::cerr << Ex_rpar.what() << std::endl;
        //put in message saying to use --help
    }
}

void E::Worker::Load_Quest() {
    /// \todo Change the code in this function once the Internal_Rep class exists
    namespace EIR = Evolvix::Internal_Rep;
    
    Set_Quest_Path();
    
    EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
    std::ifstream Quest_Stream(Quest_Path.c_str(), std::ios::in | std::ios::binary);
    if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
        throw Worker_Exception("Failed to parse Quest file in the Worker.");
    }
    
    ELOG(INFO) << "Using Quest file at " << Quest_Path;
    
    EIR::Interface_Transformer Quest_Transform ( Internal_Rep_ptr ) ;
    EIR::Interface_Output IntRep(Internal_Rep_ptr);
    try {
        Quest_Transform.Expand_Representation();
        
    } catch(const E::Worker_Exception& Ex_rpar) {
        ELOG(ERROR) << Ex_rpar.what();
    }
    
    IntRep.Set_EIR__Simulation__Simulation_ID(0);
}
    
void E::Worker::Set_Quest_Path() {
    if(Var_Map.count("quest")) {
        Quest_Path = Var_Map["quest"].as<std::string>();
    } else {
        Quest_Path = "Default_Quest.Evolvix.epb";
    }
    
    if(! ::boost::filesystem::exists(Quest_Path)) {
        std::stringstream stream;
        stream << "Could not find Quest file at " << Quest_Path;
        throw Worker_Exception(stream.str());
    }
}

E::Worker::~Worker(){}

bool E::Worker::Help_Opt_Used() const {
    return Var_Map.count("help") > 0; //returns true if --help option used
}
