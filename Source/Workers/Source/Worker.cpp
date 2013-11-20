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

namespace E = ::Evolvix;

E::Worker::Worker()
: Opts_Desc("Allowed options") {}

E::Worker::~Worker(){}

int E::Worker::Initialize_And_Run(int argc, char* argv[]) {
    try {
        Set_Opts(argc, argv);
        
        if(Help_Opt_Used()) {
            std::cout << "Worker [Quest_File] [options]"
                      << std::endl << std::endl
                      << Opts_Desc << std::endl;
            return 0;
        }
        
        /// \todo add ELOG way to communicate with user
        std::cout << "Evolvix Worker Version 0.1.6 is starting." << std::endl;
        Load_Quest();
        Run();
    } catch(const std::exception& Ex_rpar) {
        ELOG(ERROR) << Ex_rpar.what();
        return 1;
    }
    return 0;
}

void E::Worker::Set_Opts(int argc, char* argv[]) {
    Define_Basic_Opts(argc, argv);
    Define_Extra_Opts(argc, argv);
    
    namespace PO = ::boost::program_options;
    PO::store(PO::command_line_parser(argc, argv)
              .options(Opts_Desc).positional(Pos_Opts_Desc).run(),
              Var_Map);
    PO::notify(Var_Map);
}

void E::Worker::Define_Basic_Opts(int argc, char* argv[]) {
    namespace PO = ::boost::program_options;
    Opts_Desc.add_options()
    ("Help,h", "Produce help message.")
    ("Quest,q", PO::value<std::string>(), "Set path to Evolvix Quest file.");
    
    Pos_Opts_Desc.add("Quest", 1); //the "1" means max # of quests is 1
}

void E::Worker::Define_Extra_Opts(int argc, char* argv[]) {
    throw Worker_Exception("Attempting to set extra program options for the "
                           "base Worker class.");
}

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
    
    EIR::Interface_Transformer Quest_Transform ( Internal_Rep_ptr ) ;
    Int_Rep = EIR::Interface_Output(Internal_Rep_ptr);
    Quest_Transform.Expand_Representation();
    Int_Rep.Set_EIR__Simulation__Simulation_ID(0);
}
    
std::string E::Worker::Get_Quest_Path() {
    std::string Quest_Path;
    if(Var_Map.count("Quest")) {
        Quest_Path = Var_Map["Quest"].as<std::string>();
    } else {
        Quest_Path = "Default_Quest.Evolvix.epb";
    }
    
    if(! ::boost::filesystem::exists(Quest_Path)) {
        std::stringstream stream;
        stream << "Could not find Quest file at " << Quest_Path;
        throw Worker_Exception(stream.str());
    }
    return Quest_Path;
}

void E::Worker::Run() {
    throw Worker_Exception("Cannot run the Worker base class. Make sure "
                           "that the main function creates a derived Worker "
                           "object. Also check that the virtual Run() function "
                           "is overridden in the derived Worker class.");
}
