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
#include "Evolvix/Parser.hpp"
#include "Evolvix_Headers/Logger.hpp"

////////////////////////////////////////////////////////////////////////////////

Evolvix::Coordinator::Coordinator(const BFS::path& application_file_path)
:applicationFilePath(application_file_path)
{}


////////////////////////////////////////////////////////////////////////////////

void Evolvix::Coordinator::RunQuest(const BFS::path& questFilePath) {
    
    // Parse the quest file and write it to disk
    GenerateQuestFile(questFilePath);
    
    //Set up run command
    std::string runCmd = getRunCmd(questFilePath, "");
    
    //   Execute simulator
    std::system(runCmd.c_str());
}


////////////////////////////////////////////////////////////////////////////////

void Evolvix::Coordinator::MockRunQuest(const BFS::path& questFilePath) {
    
    // Parse the quest file and write it to disk
    GenerateQuestFile(questFilePath);
    
    // Set up run command with the mock option. This would be easier if Windows didn't
    // require the extra quotes so we could just append the flag to the run command
    std::string runCmd = getRunCmd(questFilePath, "-m");
    
    std::cout << "Run command: " << runCmd << std::endl;
    
    //   Execute simulator
    std::system(runCmd.c_str());
}

////////////////////////////////////////////////////////////////////////////////

BFS::path Evolvix::Coordinator::GenerateQuestFile(const BFS::path& questFilePath) {
    
    // Generate the EPB file path
    BFS::path epbPath = questFilePath;
    epbPath.replace_extension(".epb");
    
    // Parse the input quest
    auto internalRepresentation = ParseQuest(questFilePath);
    
    // Write the parsed quest to disk
    writeEPBFile(internalRepresentation, epbPath);
    
    // Write debug file
    writeDebugFile(internalRepresentation, BFS::path(epbPath.string() + ".debug.txt"));
    
    return epbPath;
}


////////////////////////////////////////////////////////////////////////////////

void Evolvix::Coordinator::ParseQuestToDisk(const BFS::path& questFilePath, const BFS::path& outputFilePath) {
    
    auto internalRepresentation = ParseQuest(questFilePath);
    writeEPBFile(internalRepresentation, outputFilePath);
}


////////////////////////////////////////////////////////////////////////////////

EPB::Quest* Evolvix::Coordinator::ParseQuest(const BFS::path &questFilePath) {
    
    Evolvix::Parser myParser;
    
    // Parses the input file
    try {
        auto internalRepresentation = myParser.parseEvolvixFile(questFilePath.string().c_str());
        if (internalRepresentation == nullptr){
            std::stringstream exception_msg;
            exception_msg << "Unhandled error in parser.  NULL was returned from processing: " << questFilePath.string();
            ELOG(CRITICAL) << exception_msg.str();
            throw Evolvix::Coordinator_Exception(exception_msg.str());
        }
        
        return internalRepresentation;
    } catch (::Evolvix::Parser_Exception parser_excp) {
        ELOG(CRITICAL) << parser_excp.what();
        exit(1);
    }
}


////////////////////////////////////////////////////////////////////////////////

void Evolvix::Coordinator::writeEPBFile(const EPB::Quest* quest_ptr, const BFS::path &output_file_path) {
    
    std::fstream output(output_file_path.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    
    if(!quest_ptr->SerializeToOstream(&output)){
        std::stringstream exception_msg;
        exception_msg << "Error in the coordinator: Failed to write protobuf file: \"" << output_file_path << "\" to disk";
        ELOG(CRITICAL) << exception_msg.str();
        throw Evolvix::Coordinator_Exception(exception_msg.str());
    }
    output.close();
}


////////////////////////////////////////////////////////////////////////////////

void Evolvix::Coordinator::writeDebugFile(const EPB::Quest* internal_representation, const BFS::path &outputFilePath){
    
    std::fstream output(outputFilePath.string().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    output << internal_representation->DebugString();
    output.close();
}


////////////////////////////////////////////////////////////////////////////////

std::string Evolvix::Coordinator::getRunCmd(const BFS::path &epbFilePath, const std::string &addl_args){
    
    std::stringstream runCmd;
    
#ifdef _WIN32
    runCmd << "\"\"" << applicationFilePath.string() << "\\Scripts\\Run_and_Plot.bat\"";
#else
    runCmd << "\"" << applicationFilePath.string() << "/Scripts/Run_and_Plot.sh\"";
#endif
    
    runCmd << " \"" << epbFilePath.string() << "\"";
    runCmd << " \"" << epbFilePath.stem()   << "\"";
    
    std::istringstream iss_args(addl_args);
    std::vector<std::string> args{
                std::istream_iterator<std::string>{iss_args},
                std::istream_iterator<std::string>{}
    };
    
    for(auto& arg : args) {
        runCmd << " \"" << arg << "\"";
    }
    
#ifdef _WIN32
    runCmd << " \"";
#endif
    
    return runCmd.str();
}
