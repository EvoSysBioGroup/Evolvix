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

#include "Evolvix_Headers/coordinator.hpp"

void Evolvix::Coordinator::Parse_Quest(BFS::path quest_file_path, BFS::path output_file_path) {
    writeProtoBuffToFile(parseQuest(quest_file_path), output_file_path);
}

void Evolvix::Coordinator::Run_Quest(BFS::path quest_file_path) {
    auto internal_representation = parseQuest(quest_file_path);
    //   Dump Evolvix protobuf to disk, Set up run command
    std::string run_cmd = prepareFile(internal_representation, quest_file_path);
    //   Execute simulator
    std::system(run_cmd.c_str());
}

EPB::Quest* Evolvix::Coordinator::parseQuest(BFS::path quest_file_path) {
    Evolvix::Parser parser;
    auto internal_representation = parser.parseEvolvixFile(quest_file_path.string().c_str());
    
    if (internal_representation == NULL){
        std::stringstream exception_msg;
        exception_msg << "Unhandled error in parser.  NULL was returned from processing: " << quest_file_path.string();
        ELOG(CRITICAL) << exception_msg.str();
        throw Evolvix::Coordinator_Exception(exception_msg.str());
    }
    
    return internal_representation;
}

void Evolvix::Coordinator::writeProtoBuffToFile(EPB::Quest* quest_ptr, BFS::path output_file_path) {
    std::fstream output(output_file_path.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    
    if(!quest_ptr->SerializeToOstream(&output)){
        std::stringstream exception_msg;
        exception_msg << "Error in the coordinator: Failed to write protobuf file: \"" << output_file_path << "\" to disk";
        ELOG(CRITICAL) << exception_msg.str();
        throw Evolvix::Coordinator_Exception(exception_msg.str());
    }
    output.close();
}

std::string Evolvix::Coordinator::prepareFile(EPB::Quest* internal_representation, BFS::path quest_file_path){
    auto time_stamp = getTimeStamp();
    
    std::stringstream base_filename;
    std::stringstream filename;
    base_filename << quest_file_path.filename().string();
    //base_filename << time_stamp;
    filename << base_filename.str() << ".epb";
    
    std::stringstream run_cmd;
    
#ifdef _WIN32
    run_cmd << "\"\"" << application_file_path.string() << "\\Scripts\\Run_and_Plot.bat\" \"";
#else
    run_cmd << "\"" << application_file_path.string() << "/Scripts/Run_and_Plot.sh\" \"";
#endif
    
    run_cmd << quest_file_path.string() << "\" \"" << base_filename.str() << "\" ";
    
#ifdef _WIN32
    run_cmd << "\"";
#endif
    
    writeProtoBuffToFile(internal_representation, BFS::path(filename.str()));
    writeDebugFile( base_filename.str(), internal_representation);
    
    return run_cmd.str();
}

std::string Evolvix::Coordinator::getTimeStamp(){
    time_t current_time;
    struct tm * timeinfo;
    time(&current_time);
    timeinfo = localtime (&current_time);
    
    char time_stamp[80];
    strftime(time_stamp, 80, ".%Y%m%d_%H%M%S", timeinfo);
    return std::string(time_stamp);
}

void Evolvix::Coordinator::writeDebugFile(std::string protobuf_filename, EPB::Quest* internal_representation){
    std::stringstream Debug_Protobuf_Filename;
    Debug_Protobuf_Filename << protobuf_filename << ".debug.txt";
    
    std::fstream output(Debug_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    output << internal_representation->DebugString();
    output.close();
}


