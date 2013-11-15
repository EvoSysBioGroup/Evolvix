/// 
///  @file  Worker_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 11/15/13  Authors and contributors as listed in the corresponding 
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

#include <gtest/gtest.h>
#include <stdio.h>
#include <regex>
#include <boost/filesystem.hpp>

namespace BFS = ::boost::filesystem;

class Prog_Opts_Tests : public ::testing::Test {
protected:
    virtual void SetUp() {}
    
    static std::string Capture_Output(std::string Command) {
        FILE* Pipe = popen(Command.c_str(), "r");
        if (!Pipe) return "";
        
        char Buffer[128];
        std::string Output = "";
        while(!feof(Pipe)) {
            if(fgets(Buffer, 128, Pipe) != NULL)
                Output += Buffer;
        }
        pclose(Pipe);
        return Output;
    }
    
    static void Check_Output(const std::string& Output_rpar,
                             const std::regex& Regex_rpar) {
        if(std::regex_search(Output_rpar.begin(),
                             Output_rpar.end(),
                             Regex_rpar))
        {
            SUCCEED();
        } else {
            FAIL();
        }
    }
};

TEST_F(Prog_Opts_Tests, Default) {
    BFS::copy("./Quest_Files/Default_Quest.Evolvix.epb",
              "./Default_Quest.Evolvix.epb");
    std::string Output = Capture_Output("./Mock_Worker");
    BFS::remove("./Default_Quest.Evolvix.epb");
        std::cout << Output;
    std::regex Regex("Evolvix Worker Version [0-9]+.[0-9]+.[0-9]+ is starting.");
    Check_Output(Output, Regex);
    
    std::smatch result;
    std::regex Error_Regex("Error*");

    ASSERT_FALSE(std::regex_search(Output.begin(),
                                   Output.end(),
                                   Error_Regex));
}

TEST_F(Prog_Opts_Tests, No_Default_Quest) {
    std::string Output = Capture_Output("./Mock_Worker");
    std::regex Regex("*Could not find Quest file at*");
    Check_Output(Output, Regex);
}

TEST_F(Prog_Opts_Tests, Help) {
    std::string Output_Long = Capture_Output("./Mock_Worker --help");
    std::string Output_Short = Capture_Output("./Mock_Worker -h");
    
    std::regex Regex("Allowed options:");
    Check_Output(Output_Long, Regex);
    Check_Output(Output_Short, Regex);
}