///
///  @file  Main.cpp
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

// Coordinator
//
//  +   Executable initialization
//  +   Determine which file to parse from command line or default, and verify it's existence.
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
//  +   exec() to the worker script or dump in condor
//  +   Celebrate with some wine!
//

#include <string>

#include "Evolvix_Headers/SystemInitializer.hpp"
#include "Evolvix_Headers/Version.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Parser.hpp"
#include "boost/filesystem.hpp"

namespace E   = Evolvix;
namespace BFS = boost::filesystem;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

int main(int argc, char* argv[]) {

    ///  @todo      Make a --condor arg to direct jobs to condor
    ///  @todo      Make a -PE arg to direct jobs to condor
    

    // Start by reading the command line args and the config files
    Evolvix::SystemInitializer sys_init(argc, argv);
    
    // This runs Evolvix. Whether that's command line or a datacenter node.
    sys_init.Execute_And_Monitor();
    
    sys_init.Shutdown();
    
    exit(0);
    
}



