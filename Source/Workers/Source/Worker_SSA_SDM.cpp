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

#include <Evolvix_Headers/Workers/Worker_SSA_SDM.hpp>
#include <iostream>
namespace E = ::Evolvix;
namespace EIR = ::Evolvix::Internal_Rep;
namespace EMA = ::Evolvix::Model_Analyzer;

int main(int argc, char* argv[]) {
    E::Logger::Log_With_Debug_Settings();
    E::Worker_SSA_SDM myWorker;
    return myWorker.Initialize_And_Run(argc, argv);
}

E::Worker_SSA_SDM::Worker_SSA_SDM()
: Repeats(1),
  TimeSeries_On(true),
  VolumeCorrection_On(true) 
  {
}

E::Worker_SSA_SDM::~Worker_SSA_SDM() {}

void E::Worker_SSA_SDM::Define_Extra_Opts(int argc, char* argv[]) {
    namespace PO = ::boost::program_options;
    Opts_Desc.add_options()
    ("Lazy_Update,l", PO::value<std::vector<Lazy_Update_Opt>>()->composing()->multitoken(),
     "Set a part's Lazy Update tolerance. Syntax:  -l ATP=0.05 ...or more") 
     
        ("Repeats", PO::value<size_t>(&Repeats)->default_value(1, "1")
                       , "Repeat the given run as often as set here.") 
     
        ("TimeSeries_Reporting_On", PO::value<bool>(&TimeSeries_On)->default_value(true, "true")
                       , "Can switch off the reporting of TimeSeries, which can take a lot of CPU-time.") 
     
        ("VolumeCorrection_On", PO::value<bool>(&VolumeCorrection_On)->default_value(false, "false")
                       , "Switches on the correction of all rates for Volume changes (0, 1, 2, 3rd order reactions are treated differently and 4th and more order are not implemented .") 
     
        ;  // boost magic must end with semicolon
}

void E::Worker_SSA_SDM::Run() {
    Apply_Lazy_Update_Opts();
    
    E::Model_Analyzer::SSA_SDM SDM_Simulator  ( TimeSeries_On ) ;
    
    ELOG(INFO) << "Initializing the SSA_SDM_Worker: Setting up reaction network.";
    ELOG(INFO) << "Setting up reaction network: Start";
    SDM_Simulator.Initialize(Int_Rep);
    ELOG(INFO) << "Setting up reaction network: Done";
    
    
    
    ELOG(INFO) << "Starting the SSA_SDM_Worker.";
    for(int i = 0; i <  Repeats ; ++i) {
   
       E::Query::TimeSeries_Amounts_Manager* TSM_ptr
       = new E::Query::TimeSeries_Amounts_Manager(".");  // directory where files will be put
        
        ELOG(INFO) << "Computing Repeat "  <<  i   ;

       if (TimeSeries_On == true) {
            std::stringstream dir_stream;
            dir_stream << getpid() << "/" << "Evolvix_Results_" << i;
            std::stringstream cmd_stream;
            cmd_stream << "mkdir -p " << dir_stream.str();
            std::system(cmd_stream.str().c_str());
            TSM_ptr = new E::Query::TimeSeries_Amounts_Manager(dir_stream.str());
            TSM_ptr->Initialize(Int_Rep);
       }  
           
        SDM_Simulator.Start(*TSM_ptr);
        SDM_Simulator.Reset(Int_Rep);
        delete TSM_ptr;
    }
    
    ELOG(INFO) << "SSA_SDM_Worker finished.";
}

void E::Worker_SSA_SDM::Apply_Lazy_Update_Opts() {
    if(Var_Map.count("Lazy_Update") == 0) return;
    
    auto Lazy_Update_Opts
        = Var_Map["Lazy_Update"].as<std::vector<Lazy_Update_Opt>>();
    
    Warn_If_Duplicates(Lazy_Update_Opts);
    
    for(auto Opt : Lazy_Update_Opts) {
        std::string Part_Name = Opt.Get_Part_Name();
        double Tol;
        bool Successful = true;
        try {
            Tol = boost::lexical_cast<double>(Opt.Get_Tol());
            if(Tol < 0 ||
               ! Int_Rep.Set_EIR__Part__Lazy_Update_Tol(std::move(Part_Name), Tol)) {
               Successful = false;
            }
        } catch(const boost::bad_lexical_cast& Ex_rpar) {
            Successful = false;
        }
        
        if(!Successful) {
            std::stringstream ss;
            ss << "Could not set Lazy Update tolerance. Invalid option. "
            << "Part name: " << Opt.Get_Part_Name() << "  "
            << "Tolerance: " << Opt.Get_Tol();
            throw Worker_Exception(ss.str());
        }
    }
}

void E::Worker_SSA_SDM::Warn_If_Duplicates(const std::vector<Lazy_Update_Opt>& Opts_rpar) {
    //first we insert the Model_Change elements into a multimap
    std::multimap<std::string, Lazy_Update_Opt> Opts_Set;
    for(auto Opt : Opts_rpar) {
        Opts_Set.insert(std::make_pair<>(Opt.Get_Part_Name(), Opt));
    }
    
    //now we check for duplicates
    auto it = Opts_Set.begin();
    while(it != Opts_Set.end()) {
        if(Opts_Set.count(it->first) > 1) {
            std::stringstream ss;
            ss << "Duplicated --Lazy_Update option. "
            << "Part name: " << it->second.Get_Part_Name();
            ELOG(WARNING) << ss.str();
        }
        it = Opts_Set.upper_bound(it->first);
    }
}
