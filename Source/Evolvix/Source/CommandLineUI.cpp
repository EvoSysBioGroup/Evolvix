///
///  @file  CommandLineUI.cpp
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

#include "Evolvix_Headers/Version.hpp"
#include "Evolvix_Headers/CommandLineUI.hpp"
#include "Evolvix_Headers/CommandLineUI/CLUI_Exception.hpp"


#include <Evolvix_Headers/Logger.hpp>
////////////////////////////////////////////////////////////////////////////////
//
//  Logging in Evolvix Cpp Code requires 
//
//          #include <Evolvix_Headers/Logger.hpp>
//
//  as include file on top of any header file of Evolvix code using the 
//  EvolvixBoostLogger (written by Kurt Ehlert 2015 using Boost). This file defines
//  the macros we use. For sending a message to the Logger (stout + File),
//  add this to your code, choosing an appropriate SeverityMacro:
//              
//      ELOG(Severity) << "Severity Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:=  one of MAXALL, DEBUGMAX, DEBUG, DEBUGMIN, INFOMAX, INFO, INFOMIN, WARNMAX, WARNING, WARNMIN, ERRORTRIVIAL, ERRORCOMPUTE, ERRORSCIENCE, CRITICALBAD, CATASTROPHE, MINALL 
//
//  The macro does not evaluate the insertion operators unless
//  the message will actually be recorded, so you do not have to
//  worry about unrecorded messages slowing down the code.
//  (List of SeverityMacros was expanded by Lion 2017-07-27)
//
////////////////////////////////////////////////////////////////////////////////



namespace E = ::Evolvix;
namespace BPO = ::boost::program_options;

E::CommandLineUI::CommandLineUI()
: Opts_Desc("Allowed options") {}

E::CommandLineUI::~CommandLineUI(){}

E::CommandLineUI::CommandLineUI(BPO::options_description opt_desc_in,
                                BPO::positional_options_description pos_opt_desc_in,
                                BPO::variables_map var_map_in,
                                BFS::path application_file_path)
:
Opts_Desc(opt_desc_in),
Pos_Opts_Desc(pos_opt_desc_in),
Var_Map(var_map_in),
Application_File_Path(application_file_path)
{}

E::CommandLineUI::CommandLineUI(int argc, char* argv[]) {
    try {
        Set_Opts(argc, argv);
        
        if(Help_Opt_Used()) {
            std::stringstream Detailed_Version_String;
            Detailed_Version_String << std::endl << "This is the Evolvix command line interface version " << EVOLVIX_VERSION_DISPLAY;
            if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {
                Detailed_Version_String << std::endl << std::endl;
                Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
                Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
                Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
            }

            std::cout << Detailed_Version_String.str() << std::endl << std::endl;
            
            std::cout << "Usage:  Evolvix [options] [[-Q] Quest_File]"
                      << std::endl << std::endl
                      << Opts_Desc << std::endl;
        }
        
        /// \todo add ELOG way to communicate with user
        ELOG(INFO) << "Evolvix Version " << EVOLVIX_VERSION_DISPLAY << " is starting.";
        // Severity:=  one of MAXALL, DEBUGMAX, DEBUG, DEBUGMIN, INFOMAX, INFO, INFOMIN, WARNMAX, WARNING, WARNMIN, ERRORTRIVIAL, ERRORCOMPUTE, ERRORSCIENCE, CRITICALBAD, CATASTROPHE, MINALL 
        
    } catch(const std::exception& Ex_rpar) {
        ELOG(CRITICALBAD) << Ex_rpar.what();
        std::stringstream exception_msg;
        exception_msg << "An Evolvix command line interface failed to initialize correctly." <<
        "The exception thrown was: " << Ex_rpar.what();
        exit(1);
        // - OR -
        //throw CLUI_Exception(exception_msg.str());
    }
}

void E::CommandLineUI::Set_Opts(int argc, char* argv[]) {
    namespace BFS = ::boost::filesystem;
    namespace PO = ::boost::program_options;
    
    Define_Basic_Opts(argc, argv);
    
    if(BFS::exists("Evolvix_Config.txt")) {
        std::ifstream Config_stream("Evolvix_Config.txt");
        if(!Config_stream) {
            throw CLUI_Exception("Could not open Evolvix_Config.txt");
        }
        PO::store(PO::parse_config_file(Config_stream, Opts_Desc), Var_Map);
    
        PO::store(PO::command_line_parser(argc, argv)
                  .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
                  Var_Map);
        PO::notify(Var_Map);
    }
}
void E::CommandLineUI::Define_Basic_Opts(int argc, char* argv[]) {
    namespace PO = ::boost::program_options;
    Opts_Desc.add_options()
    ("help,h", "Produce help message.")
    ("quest,q", PO::value<std::string>(), "An Evolvix Quest file to run")
    ("config,c", PO::value<std::string>(), "Specify configuration file to use")
    ;
    
    Pos_Opts_Desc.add("quest", 1); //the "1" means max # of quests is 1
}

bool E::CommandLineUI::Help_Opt_Used() const {
    return Var_Map.count("help") > 0; //returns true if --help option used
}

void E::CommandLineUI::Run() {
    
    std::cout << std::endl << std::endl << "Welcome to Evolvix!" << std::endl << std::endl << "Version " << EVOLVIX_VERSION_DISPLAY << " will now process your Quest file." << std::endl << std::endl << std::endl ;

    ////
    //   Determine which file to parse from command line (or use default), and verify it's existence.
    ////
    BFS::path quest_file_path;
    bool default_file = false;

    
    if (Var_Map.count("quest")) {
        quest_file_path = Var_Map["quest"].as<std::string>();
    }else{
        quest_file_path = BFS::current_path() / "Default_Quest.Evolvix.txt";
        default_file = true;
    }

    if (! BFS::exists(quest_file_path)) {
        std::stringstream exception_msg;
        if (default_file){
            exception_msg << std::endl << "No default file " << quest_file_path << " was found in the current working directory." << std::endl << std::endl << std::endl;
        }else{
            exception_msg << std::endl << "The quest file: " << quest_file_path << " was not found." << std::endl;
            exception_msg << "Please check that the name is correct and that the file exists." << std::endl << std::endl;
        }
        ELOG(CRITICALBAD) << exception_msg.str();
        
        exit(1);
        // - OR -
        //throw CLUI_Exception(exception_msg.str());
    }

    std::cout << "Processing quest file: " << quest_file_path << std::endl << std::endl;

    Evolvix::Coordinator local_coord(Application_File_Path);

    if (Var_Map.count("parse_only")){
        local_coord.Parse_Quest(quest_file_path, BFS::path(Var_Map["parse_only"].as<std::string>()));
    } else {
        local_coord.Run_Quest(quest_file_path);
    }

}
