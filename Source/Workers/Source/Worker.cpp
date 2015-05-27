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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     Implements the Worker.
////////////////////////////////////////////////////////////////////////////////

#include "Evolvix_Headers/Workers/Worker.hpp""
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Version.hpp"

namespace E = ::Evolvix;
namespace EIR = Evolvix::Internal_Rep; 
namespace EPB = EIR::Protobuf;
namespace BFS = ::boost::filesystem;

E::Worker::Worker()
: Opts_Desc("Allowed options") {}

int E::Worker::execute(int argc, char* argv[]) {
    try {
        Set_Opts(argc, argv);
        
        if(Help_Opt_Used()) {
            std::stringstream Detailed_Version_String;
            Detailed_Version_String << std::endl << "This is the Evolvix Worker version " << EVOLVIX_VERSION_DISPLAY;
            if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {
                Detailed_Version_String << std::endl << std::endl;
                Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
                Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
                Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
            }

            std::cout << Detailed_Version_String.str() << std::endl << std::endl;
            
            std::cout << "Usage:  Worker_MultiWorker [Quest_File] [options]"
                      << std::endl << std::endl
                      << Opts_Desc << std::endl;
            return 0;
        }
        
        /// \todo add ELOG way to communicate with user
        std::cout << "Evolvix Worker Version " << EVOLVIX_VERSION_DISPLAY << " is starting." << std::endl;
        loadQuest();
        run();
        
    } catch(const std::exception& Ex_rpar) {
        ELOG(CRITICAL) << Ex_rpar.what();
        return 1;
    }
    return 0;
}

void E::Worker::Set_Opts(int argc, char* argv[]) {
    namespace BFS = ::boost::filesystem;
    namespace PO = ::boost::program_options;
    
    Define_Basic_Opts(argc, argv);
    
    if(BFS::exists("Evolvix_Config.txt")) {
        std::ifstream Config_stream("Evolvix_Config.txt");
        if(!Config_stream) {
            throw Worker_Exception("Could not open Evolvix_Config.txt");
        }
        PO::store(PO::parse_config_file(Config_stream, Opts_Desc), variables_map);
    }
    
    PO::store(PO::command_line_parser(argc, argv)
              .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
              variables_map);
    PO::notify(variables_map);
}

void E::Worker::Define_Basic_Opts(int argc, char* argv[]) {
    namespace PO = ::boost::program_options;
    
    Opts_Desc.add_options()
    ("Help,h", "Produce help message.")
    ("Quest,q", PO::value<std::string>(), "Set path to Evolvix Quest file.")
    ("Change_Model", PO::value<std::vector<Model_Change>>()->composing()->multitoken(),
     "Change a field in the model. This overwrites data in the Quest file.");
    
    Pos_Opts_Desc.add("Quest", 1); //the "1" means max # of quests is 1
}

bool E::Worker::Help_Opt_Used() const {
    return variables_map.count("Help") > 0; //returns true if --help option used
}

void E::Worker::loadQuest(){
    
    auto protobuf_msgs = openQuestProtobufFile(getQuestPath());    
    internal_representation.loadInstructions(protobuf_msgs->expressionlistmemory(0));

    Apply_Model_Changes();
}

std::string E::Worker::getQuestPath() {
    BFS::path quest_path;
    if(variables_map.count("Quest")) {
        quest_path = BFS::current_path() / variables_map["Quest"].as<std::string>();
    }
    else {
        quest_path = BFS::current_path();
        if (BFS::exists(quest_path / "Debug" / "Default_Quest.Evolvix.epb")) {
            quest_path = quest_path / "Debug" / "Default_Quest.Evolvix.epb";
        }
        else {
            quest_path = BFS::current_path() / "Default_Quest.Evolvix.epb";
        }
    }

    if (!BFS::exists(quest_path)) {
        std::stringstream stream;
        stream << "Could not find Quest file at " << quest_path.string();
        throw Worker_Exception(stream.str());
    }
    ELOG(INFO) << "Using Quest file at " << quest_path.string();
    
    return quest_path.string();
}

void E::Worker::Apply_Model_Changes() {
    if(variables_map.count("Change_Model") == 0) return;
    
    std::vector<Model_Change> Changes
        = variables_map["Change_Model"].as<std::vector<Model_Change>>();
    
    // Check for bad things in the model change requests
    Warn_If_Duplicates(Changes);
    Warn_If_New_Parameters(Changes);

    // Here we create a small quest that will contain the model change instructions
    EPB::Quest* change_instructions = new EPB::Quest;
    EIR::InterfaceInput interface_input;

    // And here is where the change instructions are actually applied to the model
    for(auto Change : std::move(Changes)) {
        std::cout << "Change model parameter: " << Change.Get_Field() << "  Value: " << Change.Get_Value() << std::endl;
        interface_input.call({ "setValue", Change.Get_Field(), Change.Get_Value()});        
    }
    interface_input.loadtoQuestFile(change_instructions);
    internal_representation.loadInstructions(change_instructions->expressionlistmemory(0));
}

void E::Worker::Warn_If_Duplicates(const std::vector<Model_Change>& Changes_rpar) const {
    //first we insert the Model_Change elements into a multimap
    std::multimap<std::string, Model_Change> Changes_Set;
    for (auto Change : Changes_rpar) {
        Changes_Set.insert(std::make_pair<>(Change.Get_Field(), Change));
    }

    //now we check for duplicates
    auto it = Changes_Set.begin();
    while (it != Changes_Set.end()) {
        if (Changes_Set.count(it->first) > 1) {
            std::stringstream ss;
            ss << "Duplicated --Change_Model option. "
                << "Field: " << it->second.Get_Field();
            ELOG(WARNING) << ss.str();
        }
        it = Changes_Set.upper_bound(it->first);
    }
}

void E::Worker::Warn_If_New_Parameters(const std::vector<Model_Change>& Changes_rpar) {

    //get parts from current model
    auto task = internal_representation.getTask();
    auto model = task->model;
    auto parts = model->getParts();

    // Iterate over the changes and then iterate over the parts looking for a match with each change
    for (auto change : Changes_rpar) {
        bool found = false;
        for (auto part : parts) {
            if (!part.get()->name.compare(change.Get_Field())) found = true;}

        // No match is found, so print a warning and move on
        if (!found) {
            std::stringstream ss;
            ss << "Unknown paramater detected in --Change_Model option. "
                << "Field: " << change.Get_Field();
            ELOG(WARNING) << ss.str();
        }
    }
}


void E::Worker::run() {
    throw Worker_Exception("Cannot run the Worker base class. Make sure "
                           "that the main function creates a derived Worker "
                           "object. Also check that the virtual Run() function "
                           "is overridden in the derived Worker class.");
}
