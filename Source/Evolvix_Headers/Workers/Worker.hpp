///
///  @file  Worker.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 06/18/2013  Authors and contributors as listed in the corresponding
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

#ifndef WORKER_H
#define	WORKER_H

#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Logger.hpp"
#include "Evolvix_Headers/Workers/Worker_Exception.hpp"
#include <fstream>
#include "boost/filesystem.hpp"
#include <sstream>

namespace Evolvix {
class Worker {
public:
    Worker() {}
    virtual ~Worker() {}
    
    /// \todo Change when Internal_Rep class exists.
    /// \todo write documentation
    void Start(const Evolvix::Internal_Rep::Interface_Output& IntRep_rpar);
};
}

////////////////////////////////////////////////////////////////////////////////
///  @brief     Runs a Worker and gives it an Evolvix Quest file.
///  @param     String which points to an Evolvix Quest file.
///  @return    0 if successful, 1 if not successful
///

int main(int argc, char* argv[]) {
    namespace BFS = boost::filesystem;
    namespace E = Evolvix;
    namespace EIR = Evolvix::Internal_Rep;

    /// @todo Provide a way for ELOG to "tee" messages to screen
    std::cout << "Evolvix Worker Version 0.1 is starting" << std::endl <<std::endl;
    
    ELOG(INFO) << "Starting the Worker.";
    
    //should only be passed the path to the internal rep file
    assert(argc < 3);
    
    std::string Quest_Path;
    argc == 2 ? Quest_Path = argv[1] : Quest_Path = "Default_Quest.Evolvix.epb";
    
    if(! BFS::exists(Quest_Path)) {
        ELOG(ERROR) << "Could not find Quest file at " << Quest_Path;
        return 1;
    }
    
    /// \todo Change this code once the Internal_Rep class exists
    EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
    std::ifstream Quest_Stream(Quest_Path.c_str(), std::ios::in | std::ios::binary);
    if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
        ELOG(ERROR) << "Failed to parse Quest file in the Worker.";
        return 1;
    }
    
    ELOG(INFO) << "Using Quest file found at " << Quest_Path;
    
    
    // Write a debug EIR to file before transforming.
    // Give it the same name as the epb file with some addon
    std::string Quest_Path_AsParsed = Quest_Path + ".AsParsed.txt";
    std::ofstream Quest_Stream_AsParsed (Quest_Path_AsParsed.c_str(), std::ios::out | std::ios::trunc);
    Quest_Stream_AsParsed << Internal_Rep_ptr->DebugString() ;
    if(!  Quest_Stream_AsParsed  ) {
        ELOG(ERROR) << "Failed to write Quest_Stream_AsParsed in Worker.";
        return 1;
    }
    Quest_Stream_AsParsed.close();
    
    

    EIR::Interface_Transformer Quest_Transform ( Internal_Rep_ptr ) ;
    EIR::Interface_Output IntRep(Internal_Rep_ptr);
    try {
    Quest_Transform.Expand_Representation();
        
    } catch(const E::Worker_Exception& Ex_rpar) {
        ELOG(ERROR) << Ex_rpar.what();
    }
   
    // std::cout << Internal_Rep_ptr->DebugString() ;
    
    // Write a debug EIR to file after transforming.
    // Give it the same name as the epb file with some addon
    std::string Quest_Path_AsExpanded = Quest_Path + ".AsExpanded.txt";
    std::ofstream Quest_Stream_AsExpanded (Quest_Path_AsExpanded.c_str(), std::ios::out | std::ios::trunc);
    Quest_Stream_AsExpanded << Internal_Rep_ptr->DebugString() ;
    if(!  Quest_Stream_AsExpanded ) {
        ELOG(ERROR) << "Failed to write Quest_Stream_AsExpanded in Worker.";
        return 1;
    }
    Quest_Stream_AsExpanded.close();
    
    // DEBUG Protofile to screen:
    //
    // Please do not use this any more if it can be avoided.
    // instead: please use the equivalent output in the results/Quest folder
    // std::cout << Internal_Rep_ptr->DebugString();
    
    IntRep.Set_EIR__Simulation__Simulation_ID(0);

    E::Worker Worker;
    
    try {
        Worker.Start(IntRep);
    } catch(const E::Worker_Exception& Ex_rpar) {
        ELOG(ERROR) << Ex_rpar.what();

        // Write a debug EIR to file after transforming.
        // Give it the same name as the epb file with some addon
        std::string Quest_Path_AfterSimulation_error = Quest_Path + ".AfterSimulation_error.txt";
        std::ofstream Quest_Stream_AfterSimulation_error (Quest_Path_AfterSimulation_error.c_str(), std::ios::out | std::ios::trunc);
        Quest_Stream_AfterSimulation_error << Internal_Rep_ptr->DebugString() ;
        
        if(!  Quest_Stream_AfterSimulation_error ) {
            ELOG(ERROR) << "Failed to write Quest_Stream_AfterSimulation_error in Worker.";
            return 1;
        }
        
        Quest_Stream_AfterSimulation_error.close();
            return 1;
    }
    
    
    // Write a debug EIR to file after transforming.
    // Give it the same name as the epb file with some addon
    std::string Quest_Path_AfterSimulation = Quest_Path + ".AfterSimulation.txt";
    std::ofstream Quest_Stream_AfterSimulation (Quest_Path_AfterSimulation.c_str(), std::ios::out | std::ios::trunc);
    Quest_Stream_AfterSimulation << Internal_Rep_ptr->DebugString() ;
    if(!  Quest_Stream_AfterSimulation ) {
        ELOG(ERROR) << "Failed to write Quest_Stream_AfterSimulation in Worker.";
        return 1;
    }
    
    Quest_Stream_AfterSimulation.close();
    
    
    

    
}

#endif	/* WORKER_H */