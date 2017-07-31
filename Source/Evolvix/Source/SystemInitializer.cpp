///
///  @file  SystemInitializer.cpp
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

#ifndef _WIN32
#include <unistd.h>
#else
#include <stdio.h>
#include <direct.h>
#include <Windows.h>
#endif

#include "Evolvix_Headers/Evolvix.hpp"
#include "Evolvix_Headers/Version.hpp"
#include "Evolvix_Headers/SystemInitializer.hpp"
#include "Evolvix_Headers/CommandLineUI.hpp"
#include "Evolvix_Headers/Coordinator.hpp"
#include "Evolvix_Headers/Logger.hpp"

#include <string>

namespace E = ::Evolvix;
namespace BPO = ::boost::program_options;

E::SystemInitializer::SystemInitializer() :
Opts_Desc("Allowed options")
{}

E::SystemInitializer::~SystemInitializer(){}

E::SystemInitializer::SystemInitializer(int argc, char* argv[]) :
Opts_Desc("Allowed options")
{
    try {
                
        Initialize_Options(argc, argv);
        
        if(Help_Opt_Used()) {
                                        //             std::stringstream Detailed_Version_String;
                                        //             Detailed_Version_String << std::endl << "This is Evolvix version " << EVOLVIX_VERSION_DISPLAY;
                                        //             if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {
                                        //                 Detailed_Version_String << std::endl << std::endl;
                                        //                 Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
                                        //                 Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
                                        //                 Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
                                        //             }
                                        // 
                                        //             std::cout << Detailed_Version_String.str() << std::endl << std::endl;
            
            std::cout << "Usage:  Evolvix [options] [[-Q] Quest_File]"
                      << std::endl << std::endl
                      << Opts_Desc << std::endl;
            
            exit(0);
        }
        
        ELOG(INFO) << "Evolvix Version " << EVOLVIX_VERSION_DISPLAY << " is ready.";
        
        std::stringstream Detailed_Version_String;
        Detailed_Version_String   
                << "Worker Prototype DisplayVariant= "  << EVOLVIX_VERSION_DISPLAY
                << "  , PublicReleaseMerge= "           << EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE
                << "  , VersionMerge= "                 << EVOLVIX_VERSION_MERGE
                << "  , Based on recent GitCommit= "    << EVOLVIX_GIT_SHA1_RECENT
                << "  , from GitBranch= "               << EVOLVIX_GIT_BRANCH_RECENT
                << "  , of GitDeveloper= "              << EVOLVIX_GIT_USER_NAME
                ;

            ELOG(MILESTONE_ALL) << "Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant " << EVOLVIX_VERSION_DISPLAY << " is starting ... " ; // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
            ELOG(DEBUG_KEY)     << "Log Worker::Initialize_And_Run:  Evolvix Worker Prototype Variant Details of Compiled Executable: " <<  Detailed_Version_String.str() << "  " ; // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE

        
        
        
        
        
#ifdef _WIN32
        char *pathbuff = new char[_MAX_PATH];
        
        GetModuleFileName(NULL,pathbuff,_MAX_PATH);
        Application_File_Path = BFS::path(pathbuff);
        
        free(pathbuff);
#else
        Application_File_Path = BFS::path((argv[0]));
#endif
        Application_File_Path.remove_filename();

    } catch(const std::exception& Ex_rpar) {
        ELOG(ERROR_JAMMEDJOB) << Ex_rpar.what();
        std::stringstream exception_msg;
        exception_msg << "The Evolvix initializer failed to initialize correctly." <<
        "The exception thrown was: " << Ex_rpar.what();
        throw SI_Exception(exception_msg.str());
    }
}

void E::SystemInitializer::Initialize_Options(int argc, char* argv[]) {
    
    Define_Basic_Opts(argc, argv);
    
    std::string config_file = "Evolvix_Config.txt";
    if (Var_Map.count("config"))
    {
        config_file = Var_Map["compression"].as<std::string>();
    }
    
    if(BFS::exists(config_file)) {
        std::ifstream Config_stream(config_file);
        if(!Config_stream) {
            std::stringstream exception_msg;
            exception_msg << "Could not open " << config_file;
            throw SI_Exception(exception_msg.str());
        }
        BPO::store(BPO::parse_config_file(Config_stream, Opts_Desc), Var_Map);
    }
        BPO::store(BPO::command_line_parser(argc, argv)
                  .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
                  Var_Map);
        BPO::notify(Var_Map);
}
void E::SystemInitializer::Define_Basic_Opts(int argc, char* argv[]) {
    Opts_Desc.add_options()
    ("help,h", "Produce help message.")
    ("server,s", "Force Evolvix to run in server mode. Not currently implemented. Will give error.")
    ("commandline,l", "Force Evolvix to run in command line mode. This is the default.")
    ("quest,q", BPO::value<std::string>(), "An Evolvix Quest file to run")
    ("parse_only,p", BPO::value<std::string>()->implicit_value(""), "Parse a quest file into an epb file, but do not run the quest")
    ("config,c", BPO::value<std::string>(), "Specify configuration file to use");
    
    Pos_Opts_Desc.add("quest", 1); //the "1" means max # of quests is 1
}

bool E::SystemInitializer::Help_Opt_Used() const {
    return Var_Map.count("help"); //returns true if --help option used
}

void E::SystemInitializer::Execute_And_Monitor() {
// Figure out what to run, run it, then keep an eye on it to make sure it's working.
    
    ELOG(MILESTONE_ALL) << "Evolvix Version " << EVOLVIX_VERSION_DISPLAY << " is ready.";

    
    Evolvix::CommandLineUI cmd_line(Opts_Desc, Pos_Opts_Desc, Var_Map, Application_File_Path);
    
    cmd_line.Run();
    
}

void E::SystemInitializer::Shutdown() {
    // Kill everything, as nicely as possible, clean up, then exit.
}

