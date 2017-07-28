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

#include <Evolvix_Headers/Workers/Worker.hpp>
#include "Evolvix_Headers/Version.hpp"

namespace E = ::Evolvix;
namespace BFS = ::boost::filesystem;

E::Worker::Worker()
: Opts_Desc("Allowed options") {}

E::Worker::~Worker(){}

int E::Worker::Initialize_And_Run(int argc, char* argv[]) {

    std::stringstream Detailed_Version_String;
    Detailed_Version_String   
            << "Worker Prototype DisplayVariant= "  << EVOLVIX_VERSION_DISPLAY
            << "  , PublicReleaseMerge= "           << EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE
            << "  , VersionMerge= "                 << EVOLVIX_VERSION_MERGE
            << "  , Based on recent GitCommit= "    << EVOLVIX_GIT_SHA1_RECENT
            << "  , from GitBranch= "               << EVOLVIX_GIT_BRANCH_RECENT
            << "  , of GitDeveloper= "              << EVOLVIX_GIT_USER_NAME
            ;
            
                                                    //     if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {
                                                    //         Detailed_Version_String << std::endl << std::endl;
                                                    //         Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
                                                    //         Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
                                                    //         Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
                                                    //     }

     std::cout << "Test: Direct output from cout (not ELOG): " <<    Detailed_Version_String.str()  << std::endl << std::endl;
        
     ELOG(DEBUG)        << "DEBUG    Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " <<  Detailed_Version_String.str() << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
     ELOG(INFO)         << "INFO     Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " <<  Detailed_Version_String.str() << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
     ELOG(WARNING)      << "WARNING  Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " <<  Detailed_Version_String.str() << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
  //    ELOG(ERROR)        << "ERROR    Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " <<  Detailed_Version_String.str() << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
    ELOG(CRITICAL)     << "CRITICAL Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " <<  Detailed_Version_String.str() << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 


    try {
        Set_Opts(argc, argv);
        
        if(Help_Opt_Used()) {
                                                    //             std::stringstream Detailed_Version_String;
                                                    //             Detailed_Version_String << std::endl << "This is the Evolvix Worker version " << EVOLVIX_VERSION_DISPLAY;
                                                    //             if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {// 
                                                    //                 Detailed_Version_String << std::endl << std::endl;
                                                    //                 Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
                                                    //                 Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
                                                    //                 Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
                                                    //             }

                                                    //           std::cout << Detailed_Version_String.str() << std::endl << std::endl;
            
            std::cout << "Usage:  Worker_Name [Quest_File] [options]"
                      << std::endl << std::endl
                      << Opts_Desc << std::endl;
            return 0;
        }
        
        ELOG(INFO) << "INFO Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " << EVOLVIX_VERSION_DISPLAY << " is starting ... " ; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
        
        ///  todo add ELOG way to communicate with user
        // std::cout << "Evolvix Worker Prototype Variant " << EVOLVIX_VERSION_DISPLAY << " is starting." << std::endl;
        
        Load_Quest();
        Apply_Model_Changes();
        Run();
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
    Define_Extra_Opts(argc, argv);
    
            if(BFS::exists("Evolvix_Config.txt")) {
                std::ifstream Config_stream("Evolvix_Config.txt");
                if(!Config_stream) {
                    throw Worker_Exception("Could not open Evolvix_Config.txt");
                }
                PO::store(PO::parse_config_file(Config_stream, Opts_Desc), Var_Map);
            }
    
    PO::store(PO::command_line_parser(argc, argv)
              .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
              Var_Map);
    PO::notify(Var_Map);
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

void E::Worker::Define_Extra_Opts(int argc, char* argv[]) {}

bool E::Worker::Help_Opt_Used() const {
    return Var_Map.count("Help") > 0; //returns true if --help option used
}

void E::Worker::Load_Quest() {
    /// \todo Change the code in this function once the Internal_Rep class exists
    namespace EIR = Evolvix::Internal_Rep;
    
    std::string Quest_Path = Get_Quest_Path();
    
    EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
    std::ifstream Quest_Stream(Quest_Path.c_str(), std::ios::in | std::ios::binary);
    if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
        throw Worker_Exception("Failed to parse Quest file in the Worker.");
    }
    
    ELOG(INFO) << "Using Quest file at " << Quest_Path;
    
    EIR::Interface_Transformer Quest_Transform(Internal_Rep_ptr);
    Int_Rep = EIR::Interface_Output(Internal_Rep_ptr);
    Quest_Transform.Expand_Representation();
    Int_Rep.Set_EIR__Simulation__Simulation_ID(0);
}
    
std::string E::Worker::Get_Quest_Path() {
    BFS::path Quest_Path;
    if(Var_Map.count("Quest")) {
        Quest_Path = Var_Map["Quest"].as<std::string>();
    }
    else {
        Quest_Path = BFS::current_path();
        if (BFS::exists(Quest_Path / "Debug" / "Default_Quest.Evolvix.epb")) {
            Quest_Path = Quest_Path / "Debug" / "Default_Quest.Evolvix.epb";
        }
        else {
            Quest_Path = BFS::current_path() / "Default_Quest.Evolvix.epb";
        }
    }

    if (!BFS::exists(Quest_Path)) {
        std::stringstream stream;
        stream << "Could not find Quest file at " << Quest_Path.string();
        throw Worker_Exception(stream.str());
    }
    return Quest_Path.string();
}

void E::Worker::Apply_Model_Changes() {
    if(Var_Map.count("Change_Model") == 0) return;
    
    std::vector<Model_Change> Changes
        = Var_Map["Change_Model"].as<std::vector<Model_Change>>();
    
    Warn_If_Duplicates(Changes);
    
    for(auto Change : std::move(Changes)) {
        std::string Part_Name = Change.Get_Field();
        double Amount;

        bool Success = true;
        try {
            Amount = boost::lexical_cast<double>(Change.Get_Value());
            if(! Int_Rep.Set_EIR__Part__Amount_Initial(std::move(Part_Name), Amount)) Success = false;
        } catch(const boost::bad_lexical_cast& Ex_rpar) {
            Success = false;
        }

        if(!Success) {
            std::stringstream ss;
            ss << "Could not change model. Invalid option. "
            << "Field: " << Change.Get_Field() << "\t"
            << "Value: " << Change.Get_Value();
            throw Worker_Exception(ss.str());
        }
    }
}

void E::Worker::Warn_If_Duplicates(const std::vector<Model_Change>& Changes_rpar) const {
    //first we insert the Model_Change elements into a multimap
    std::multimap<std::string, Model_Change> Changes_Set;
    for(auto Change : Changes_rpar) {
        Changes_Set.insert(std::make_pair<>(Change.Get_Field(), Change));
    }
    
    //now we check for duplicates
    auto it = Changes_Set.begin();
    while(it != Changes_Set.end()) {
        if(Changes_Set.count(it->first) > 1) {
            std::stringstream ss;
            ss << "Duplicated --Change_Model option. "
               << "Field: " << it->second.Get_Field();
            ELOG(WARNING) << ss.str();
        }
        it = Changes_Set.upper_bound(it->first);
    }
}

void E::Worker::Run() {
    throw Worker_Exception("Cannot run the Worker base class. Make sure "
                           "that the main function creates a derived Worker "
                           "object. Also check that the virtual Run() function "
                           "is overridden in the derived Worker class.");
}
