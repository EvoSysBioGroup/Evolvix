/// 
///  @file  worker_main.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 7/1/13  Authors and contributors as listed in the corresponding 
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

#include <iostream>
#include <fstream>
#include <string>

#include "Evolvix_Headers/Worker.hpp"
#include "boost/filesystem.hpp"
#include "Evolvix_Protobuf_Full.pb.h"


namespace BFS = boost::filesystem;


int main(int argc, char* argv[]) {

////
//   Worker Initialization
////
    std::cout    << "Welcome to the Evolvix Worker!\n"
            << "Version 0.0.1 will end after processing your simulation task " << std::endl;
    
////
//   Determine which file import Evolvix protobuf message from command line and verify it's existence.
////

    BFS::path Quest_File_Path;
    
    if (argc > 2) {
        std::cerr << "Too many arguments for the worker." << std::endl;
        return -1;
    }else if (argc == 2){
        Quest_File_Path = argv[1];
    }else{
        Quest_File_Path = "./e.epb";
    }
    
    if (! BFS::exists(Quest_File_Path)) {
        std::cerr << "Input file not found: " << Quest_File_Path.string() << std::endl;
        return -1;
    }
    
    Evolvix::Worker myWorker;
    Evolvix::Internal_Rep::Protobuf::Quest Quest_to_Simulate;
    
    std::fstream Parsed_Quest_Input(Quest_File_Path.c_str(), std::ios::in | std::ios::binary);

    if (!Quest_to_Simulate.ParseFromIstream(&Parsed_Quest_Input)) {
      std::cerr << "Failed to parse quest file in worker" << std::endl;
      return -1;
    }

    std::cout << Quest_to_Simulate.DebugString();

    Evolvix::Internal_Rep::Interface_Output Quest_Read(&Quest_to_Simulate);
    
    myWorker.Initialize(Quest_Read);
    myWorker.Start();
    
    return 0;
}

    