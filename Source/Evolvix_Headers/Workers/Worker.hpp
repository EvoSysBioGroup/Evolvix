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

#include <Evolvix_Headers/Internal_Rep.hpp>

#include <fstream>

#include <boost/filesystem.hpp>
#include <boost/log/core.hpp>
#include <boost/log/trivial.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/utility/empty_deleter.hpp>

namespace Sinks = boost::log::sinks;
namespace Logging = boost::log;

namespace Evolvix {
    class Worker {
    public:
        Worker() {
            Initialize_Logging();
        }
        virtual ~Worker() {}
        
        /// \todo Change when Internal_Rep class exists.
        void Start(const Evolvix::Internal_Rep::Interface_Output& IntRep_rpar);
    
        void Initialize_Logging() {
            Initialize_StdOut_Sink();
            Initialize_ProblemsFile_Sink();
        }
    private:
        void Initialize_StdOut_Sink() {
            boost::shared_ptr<Sinks::text_ostream_backend> Backend =
            boost::make_shared<Sinks::text_ostream_backend>();
            
            boost::shared_ptr<std::ostream> ostream_ptr(&std::clog, Logging::empty_deleter());
            Backend->add_stream(ostream_ptr);
            Backend->auto_flush(true);
            
            typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_t;
            Logging::core::get()->add_sink(boost::make_shared<Sink_t>(Backend));
        }
        
        void Initialize_ProblemsFile_Sink() {
            Logging::add_file_log("myLog.log");
            Logging::core::get()->set_filter
            (
             Logging::trivial::severity >= Logging::trivial::info
            );
        }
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
    
    //should only be passed the path to the internal rep file
    assert(argc < 3);
    
    std::string Quest_Path;
    argc == 2 ? Quest_Path = argv[1] : Quest_Path = "./e.epb";
//    
//    if(! BFS::exists(Quest_Path)) {
//        BFS::path Absolute_Quest_Path(BFS::current_path() / Quest_Path);
//        Absolute_Quest_Path = Absolute_Quest_Path.normalize();
//        
//        /// \todo Should throw an exception, but no code catches right now.
//        std::cerr << "Quest file not found in " << Quest_Path << std::endl;
//        return 1;
//    }
//    
//    
//    /// \todo Change this code once the Internal_Rep class exists
//    EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
//    std::ifstream Quest_Stream(Quest_Path.c_str(), std::ios::in | std::ios::binary);
//    if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
//        std::cerr << "Failed to parse quest file in worker" << std::endl;
//        return 1;
//    }
//
//    std::cout << "\n\n\npath param: " << Quest_Path << "\n";
//    
//    EIR::Interface_Transformer Quest_Transform(Internal_Rep_ptr);
//    EIR::Interface_Output IntRep(Internal_Rep_ptr);
//    
//    Quest_Transform.Expand_Representation();
//    std::cout << Internal_Rep_ptr->DebugString();
//    
//    IntRep.Set_EIR__Simulation__Simulation_ID(0);
//
    E::Worker Worker;
    
    BOOST_LOG_TRIVIAL(warning) << "MY FIRST EVOLVIX LOG MESSAGE!!!";
    
  //  Worker.Start(IntRep);
}

#endif	/* WORKER_H */