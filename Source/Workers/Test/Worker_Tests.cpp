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

//std::regex isn't yet supported on gcc
#include <boost/regex.hpp>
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
        Run_Regex = boost::regex("Mock worker would have run here");
        Help_Regex = boost::regex("Usage:");
        Dupe_Change_Regex = boost::regex("Duplicated");
        New_Change_Regex = boost::regex("Unknown paramater detected");

        BFS::current_path(Build_Dir);
    }

    static std::pair<int, std::string> Get_Ret_Code_And_Output(std::string Command) {
		FILE* Pipe;
		#if defined(__linux__) || defined(__APPLE__)
			Pipe = popen((std::string("./") + Command).c_str(), "r");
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

		int returnCode = 1;
#if defined(__linux__) || defined(__APPLE__)
		returnCode = pclose(Pipe)/256;
#elif _WIN32
		returnCode = _pclose(Pipe);
#else
		throw std::runtime_error("Failed test due to unknown system");
		return std::make_pair<>(0, "");
#endif

		return std::make_pair<>(returnCode, Output);
    }

    static bool Regex_Found(const std::string& Output_rpar,
                            const boost::regex& Regex_rpar) {
        if(boost::regex_search(Output_rpar, Regex_rpar)) return true;
        return false;
    }
    

    void remove_ts_output(const std::string& output_path) {
        
        const boost::regex ts_file_filter("TS_.*");
        
        BFS::directory_iterator dir_end;
        for(BFS::directory_iterator current_file(output_path);
            current_file != dir_end; ++current_file)
        {
            // Ignore anything that is not a regular file
            if(!BFS::is_regular_file(current_file->status())) continue;

            boost::smatch matches;
            if(boost::regex_match( current_file->path().filename().string(), matches, ts_file_filter)){
                BFS::remove(current_file->path().filename().string());
            }
        }
    }

    boost::regex Run_Regex;
    boost::regex Help_Regex;
    boost::regex New_Change_Regex;
    boost::regex Dupe_Change_Regex;
};

TEST_F(Prog_Opts_Tests, Help) {
    auto Info_Long_Opt  = Get_Ret_Code_And_Output("Worker_MultiWorker -m --Help");
    auto Info_Short_Opt = Get_Ret_Code_And_Output("Worker_MultiWorker -m -h");

    EXPECT_EQ(0, Info_Long_Opt.first);
    EXPECT_EQ(0, Info_Short_Opt.first);

    //checks that the help menu displays and that Worker_MultiWorker's
    //Define_Extra_Opts function is called.
    EXPECT_TRUE(Regex_Found(Info_Long_Opt.second, Help_Regex));
    EXPECT_TRUE(Regex_Found(Info_Short_Opt.second, Help_Regex));
}

TEST_F(Prog_Opts_Tests, Default_Quest_Not_There) {
    auto Info = Get_Ret_Code_And_Output("Worker_MultiWorker -m 2>&1");
    EXPECT_EQ(1, Info.first); //ret code is 1 because default quest not found
	std::string Regex_str("Could not find Quest file at");
	boost::regex Regex(Regex_str);
	EXPECT_TRUE(Regex_Found(Info.second, Regex));
}

TEST_F(Prog_Opts_Tests, Default_Quest_Is_There) {
    BFS::copy("Quest_Files/Default_Quest.Evolvix.epb",
              "./Default_Quest.Evolvix.epb");
    auto Info = Get_Ret_Code_And_Output("Worker_MultiWorker -m 2>&1");
    BFS::remove("./Default_Quest.Evolvix.epb");
//    remove_ts_output(BFS::current_path().string());

    //check that the worker ran successfully
    EXPECT_EQ(0, Info.first); //ret code should be 0
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
}

TEST_F(Prog_Opts_Tests, Bad_Quest_Path) {
    auto Info = Get_Ret_Code_And_Output("Worker_MultiWorker -m Bad_Path.epb");
    EXPECT_EQ(1, Info.first);
}

TEST_F(Prog_Opts_Tests, Bad_Quest_Fails_Gracefully) {
    std::string Cmd = "Worker_MultiWorker -m Quest_Files/garbage.epb";
    auto run_garbage = Get_Ret_Code_And_Output(Cmd.c_str());
    
    remove_ts_output(BFS::current_path().string());
    
    //check that the worker caught the issue and failed in a controlled way
    EXPECT_EQ(1, run_garbage.first);
    EXPECT_FALSE(Regex_Found(run_garbage.second, Run_Regex));
    
}

TEST_F(Prog_Opts_Tests, DISABLED_Old_Quest_Format_Fails_Gracefully) {
    std::string Cmd = "Worker_MultiWorker -m Quest_Files/int_rep_0.1.epb";
    auto run_old = Get_Ret_Code_And_Output(Cmd.c_str());
    
    remove_ts_output(BFS::current_path().string());
    
    // This will cause a segmentation fault in protocol buffers
    // This should be handled better, but it's not, so this is what we have
    // The worker should be able to catch this and throw a return code and message
    EXPECT_EQ(1, run_old.first);
    boost::regex handled_segfault = boost::regex("Some useful message");
    EXPECT_TRUE(Regex_Found(run_old.second, handled_segfault));
    EXPECT_FALSE(Regex_Found(run_old.second, Run_Regex));
}

TEST_F(Prog_Opts_Tests, Non_Default_Quest) {
    std::string Cmd1 = "Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb";
    auto Info_Positional = Get_Ret_Code_And_Output(Cmd1.c_str());
    
    std::string Cmd2 = "Worker_MultiWorker -m -qQuest_Files/Transcription_Translation.epb";
    auto Info_Explicit = Get_Ret_Code_And_Output(Cmd2.c_str());
    
    remove_ts_output(BFS::current_path().string());
    
    //check that the worker ran
    EXPECT_EQ(0, Info_Positional.first);
    EXPECT_EQ(0, Info_Explicit.first);
    EXPECT_TRUE(Regex_Found(Info_Positional.second, Run_Regex));
    EXPECT_TRUE(Regex_Found(Info_Explicit.second,   Run_Regex));
}

TEST_F(Prog_Opts_Tests, Help_Does_Not_Run_Quest) {
    auto Info
        = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb -h");
    EXPECT_EQ(0, Info.first);

    //checks that the help menu displays and that
    //Define_Extra_Opts function is called.
    EXPECT_TRUE(Regex_Found(Info.second, Help_Regex));

    //check that the worker did not run
    EXPECT_FALSE(Regex_Found(Info.second, Run_Regex));

}

//in the future, check warning for "overriding initial amount of mRNA"
TEST_F(Prog_Opts_Tests, Change_Model_Single_Token) {
    auto Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5");
    EXPECT_EQ(0, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5=");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model \"mRNA 5\"");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA-");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5=10");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=ABC");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA= 1");
    EXPECT_EQ(1, Info.first);
    
    remove_ts_output(BFS::current_path().string());
}

TEST_F(Prog_Opts_Tests, Change_Model_Multi_Token) {
    auto Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5 Protein=2 Gene=6");
    EXPECT_EQ(0, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5TF=2");
    EXPECT_EQ(1, Info.first);

    Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5,TF=2");
    EXPECT_EQ(1, Info.first);

    remove_ts_output(BFS::current_path().string());
}

TEST_F(Prog_Opts_Tests, Change_Model_Duplicate_Generates_Warning) {
    auto Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model mRNA=5 mRNA=10 2>&1");
    EXPECT_EQ(0, Info.first);
    
    //checks that the warning message is displayed
    EXPECT_TRUE(Regex_Found(Info.second, Dupe_Change_Regex));
    //checks that the worker actually ran
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
    
    Info = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                                   "--Change_Model mRNA=5 mRNA=10 Gene=14 Gene=24 2>&1");
    EXPECT_EQ(0, Info.first);
    
    EXPECT_TRUE(Regex_Found(Info.second, Dupe_Change_Regex));
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
    
}

TEST_F(Prog_Opts_Tests, Change_Model_New_Parameter_Generates_Warning) {
    auto Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model ribosome=5 2>&1");
    EXPECT_EQ(0, Info.first);
    //checks that the warning message is displayed
    EXPECT_TRUE(Regex_Found(Info.second, New_Change_Regex));
    //checks that the worker actually ran
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
    
    Info = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                                   "--Change_Model ribosome=5 polymerase=9 2>&1");
    EXPECT_EQ(0, Info.first);
    EXPECT_TRUE(Regex_Found(Info.second, New_Change_Regex));
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
    
}

TEST_F(Prog_Opts_Tests, Change_Model_New_Duplicate_Generates_Warning) {
    auto Info
    = Get_Ret_Code_And_Output("Worker_MultiWorker -m Quest_Files/Transcription_Translation.epb "
                              "--Change_Model meh=6 meh=4 2>&1");
    //checks that the worker actually ran properly
    EXPECT_EQ(0, Info.first);
    EXPECT_TRUE(Regex_Found(Info.second, Run_Regex));
    
    //checks that the warning message is displayed
    EXPECT_TRUE(Regex_Found(Info.second, Dupe_Change_Regex));
    EXPECT_TRUE(Regex_Found(Info.second, New_Change_Regex));
    
}

