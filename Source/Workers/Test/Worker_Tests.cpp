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

//since Build_Dir is in an unnamed namespace, it is not accessible outside the
//translation unit
namespace {
    std::string Build_Dir;
}

class Build_Dir_Env : public ::testing::Environment {
public:
    Build_Dir_Env(const std::string& Dir_rpar) {
        Build_Dir = Dir_rpar;
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    //argv[0] contains the path to the executable for this file
    std::string Dir =
        boost::filesystem::path(argv[0]).parent_path().string();
    ::testing::AddGlobalTestEnvironment(new Build_Dir_Env(Dir));
    
    return RUN_ALL_TESTS();
}

class Prog_Opts_Tests : public ::testing::Test {
protected:
    virtual void SetUp() {
        Run_Regex = std::regex("Test run.");
        
        #if defined(__linux__) || defined(__APPLE__)
                chdir(Build_Dir.c_str());
        #elif _WIN32
                SetCurrentDirectory(Build_Dir.c_str());
        #else
                ELOG(CRITICAL) << "Can't detect the OS.";
        #endif
    }
    
    static std::pair<int, std::string> Get_Ret_Code_And_Output(std::string Command) {
		FILE* Pipe;
		#if defined(__linux__) || defined(__APPLE__)
			Pipe = popen(Command.c_str(), "r");
		#elif _WIN32
			Pipe = _popen(Command.c_str(), "r");
		#else
			ELOG(WARNING) << "Can't detect the OS.";
		#endif

        if (!Pipe) return std::make_pair<>(1, "");
        
        char Buffer[128];
        std::string Output = "";
        while(!feof(Pipe)) {
            if(fgets(Buffer, 128, Pipe) != NULL)
                Output += Buffer;
        }
        //ret value of command is pclose(Pipe)/256
        
		#if defined(__linux__) || defined(__APPLE__)
			return std::make_pair<>(pclose(Pipe)/256, Output);
		#elif _WIN32
			return std::make_pair<>(_pclose(Pipe)/256, Output);
		#endif
		throw std::runtime_error("Failed test");
		return std::make_pair<>(0, "");
    }
    
    static bool Regex_Found(const std::string& Output_rpar,
                            const std::regex& Regex_rpar) {
        if(std::regex_search(Output_rpar, Regex_rpar)) return true;
        return false;
    }

    std::regex Run_Regex;
};

TEST_F(Prog_Opts_Tests, Help) {
    auto Info_Long_Opt  = Get_Ret_Code_And_Output("./Worker_Mock --Help");
    auto Info_Short_Opt = Get_Ret_Code_And_Output("./Worker_Mock -h");
    
    EXPECT_EQ(0, Info_Long_Opt.first);
    EXPECT_EQ(0, Info_Short_Opt.first);
    
    //checks that the help menu displays and that Worker_Mock's
    //Define_Extra_Opts function is called.
    std::string Regex_str("Mock_Extra_Opt");
    std::regex Regex(Regex_str);
    EXPECT_TRUE(Regex_Found(Info_Long_Opt.second, Regex));
    EXPECT_TRUE(Regex_Found(Info_Short_Opt.second, Regex));
}

TEST_F(Prog_Opts_Tests, Default_Quest_Not_There) {
    auto Info = Get_Ret_Code_And_Output("./Worker_Mock");
    EXPECT_EQ(1, Info.first); //ret code is 1 because default quest not found
}

TEST_F(Prog_Opts_Tests, Default_Quest_Is_There) {
    BFS::copy("./Quest_Files/Default_Quest.Evolvix.epb",
              "./Default_Quest.Evolvix.epb");
    auto Info = Get_Ret_Code_And_Output("./Worker_Mock");
    BFS::remove("./Default_Quest.Evolvix.epb");
    
    //check that the worker ran successfully
    EXPECT_EQ(0, Info.first); //ret code should be 0
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
}

TEST_F(Prog_Opts_Tests, Bad_Quest_Path) {
    auto Info = Get_Ret_Code_And_Output("./Worker_Mock Bad_Path.epb");
    EXPECT_EQ(1, Info.first);
}

TEST_F(Prog_Opts_Tests, Non_Default_Quest) {
    std::string Cmd1 = "./Worker_Mock Quest_Files/Transcription_Translation.epb";
    auto Info_Positional
        = Get_Ret_Code_And_Output(Cmd1.c_str());
    
    std::string Cmd2 = "./Worker_Mock -qQuest_Files/Transcription_Translation.epb";
    auto Info_Explicit
        = Get_Ret_Code_And_Output(Cmd2.c_str());
    
    //check that the worker ran
    EXPECT_EQ(0, Info_Positional.first);
    EXPECT_EQ(0, Info_Explicit.first);
    EXPECT_TRUE(Regex_Found(Info_Positional.second, Run_Regex));
    EXPECT_TRUE(Regex_Found(Info_Explicit.second,   Run_Regex));
}

TEST_F(Prog_Opts_Tests, Help_Does_Not_Run_Quest) {
    auto Info
        = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb -h");
    EXPECT_EQ(0, Info.first);
    
    //checks that the help menu displays and that Worker_Mock's
    //Define_Extra_Opts function is called.
    EXPECT_TRUE(Regex_Found(Info.second, std::regex("*Mock_Extra_Opt*")));
    
    //check that the worker did not run
    EXPECT_FALSE(Regex_Found(Info.second, Run_Regex));
    
}

//in the future, check warning for "overriding initial amount of mRNA"
TEST_F(Prog_Opts_Tests, Change_Model_Single_Token) {
    auto Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5");
    EXPECT_EQ(0, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5=");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model \"mRNA 5\"");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA-");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5=10");
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=ABC");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA= 1");
    EXPECT_EQ(1, Info.first);
}

TEST_F(Prog_Opts_Tests, Change_Model_Multi_Token) {
    auto Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5 Protein=2 Gene=6");
    EXPECT_EQ(0, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5TF=2");
    EXPECT_EQ(1, Info.first);
    
    Info
    = Get_Ret_Code_And_Output("./Worker_Mock Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5,TF=2");
    EXPECT_EQ(1, Info.first);
}

