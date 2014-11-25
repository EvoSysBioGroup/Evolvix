///
///  @file  Coordinator.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 08/09/2014  Authors and contributors as listed in the corresponding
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

#ifndef COORDINATOR_H
#define	COORDINATOR_H

#include <string>
#include <sstream>

#include "Evolvix_Headers/logger.hpp"
#include "Evolvix_Headers/internal_rep.hpp"
#include "Evolvix_Headers/parser.hpp"
#include "Evolvix_Headers/Coordinator/exception.hpp"

#include "boost/filesystem.hpp"

namespace BFS = boost::filesystem;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

////////////////////////////////////////////////////////////////////////////////
///  @brief   <#ToDo_brief_description#>
///  @details <#ToDo_detailed_description#>
///  @sa      <#ToDo_see_also_name#>
////////////////////////////////////////////////////////////////////////////////
namespace Evolvix {
    class Coordinator {
    public:
        Coordinator(BFS::path application_file_path):
        application_file_path(application_file_path){}
        
        void Run_Quest(BFS::path);
        void Parse_Quest(BFS::path, BFS::path);

    private:
        EPB::Quest* parseQuest(BFS::path);
        void writeDebugFile(std::string, EPB::Quest*);
        
        std::string prepareFile(EPB::Quest*, BFS::path);
        std::string getTimeStamp();
        
        void writeProtoBuffToFile(EPB::Quest*, BFS::path);
        
        BFS::path application_file_path;
    };
}
#endif	/* COORDINATOR_H */