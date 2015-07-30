///
///  @file  Evolvix_Core_Interpreter.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 2015-07-27  Authors and contributors as listed in the corresponding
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
        Run_Regex = boost::regex("script completed.");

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
		while (!feof(Pipe)) {
			if (fgets(Buffer, 128, Pipe) != NULL)
				Output += Buffer;
		}

		int returnCode = 1;
#if defined(__linux__) || defined(__APPLE__)
		returnCode = pclose(Pipe)/256;
#elif _WIN32
		returnCode = _pclose(Pipe);
#else
		throw std::runtime_error("Failed test due to unknown system");
		return std::make_pair<>(returnCode, "");
#endif
		return std::make_pair<>(returnCode, Output);
	}

    static bool Regex_Found(const std::string& Output_rpar,
                            const boost::regex& Regex_rpar) {
        if(boost::regex_search(Output_rpar, Regex_rpar)) return true;
        return false;
    }

    boost::regex Run_Regex;
};


// 
// TEST_F(Prog_Opts_Tests, Help) {
//     auto Run_Info_Long_Opt  = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter --help  2>&1");
//     auto Run_Info_Short_Opt = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter -h  2>&1");
// 
//     // Return code should be 0
//     EXPECT_EQ(0, Run_Info_Long_Opt.first);
//     EXPECT_EQ(0, Run_Info_Short_Opt.first);
// 
//     //checks that the help menu displays and that Evolvix_Core_Interpreter's
//     //Define_Extra_Opts function is called.
//     std::string Regex_str("Usage:  Evolvix_Core_Interpreter");
//     boost::regex Regex(Regex_str);
//     EXPECT_TRUE(Regex_Found(Run_Info_Long_Opt.second, Regex));
//     EXPECT_TRUE(Regex_Found(Run_Info_Short_Opt.second, Regex));
// }
// 
// TEST_F(Prog_Opts_Tests, Default_Quest_Not_There) {
//     auto Run_Info = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter 2>&1");
// 
//     EXPECT_TRUE(Regex_Found(Run_Info.second, boost::regex("No default file")));
// }
// 
// TEST_F(Prog_Opts_Tests, Default_Quest_Is_There) {
// 	BFS::copy("Quest_Files/Default_Quest.Evolvix.txt",
//              "Default_Quest.Evolvix.txt");
// 	
//     auto Run_Info = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter -m 2>&1");
// 	BFS::remove("Default_Quest.Evolvix.txt");
// 
//     //check that the worker ran successfully
//     EXPECT_EQ(0, Run_Info.first); //ret code should be 0
//     EXPECT_TRUE(Regex_Found(Run_Info.second, Run_Regex));
// }
// 
// TEST_F(Prog_Opts_Tests, Bad_Quest_Path) {
//     auto Run_Info = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter Bad_Path.txt 2>&1");
//     
//     std::string Regex_str("The quest file: \"Bad_Path.txt\" was not found.");
//     boost::regex Regex(Regex_str);
//     EXPECT_TRUE(Regex_Found(Run_Info.second, Regex));
// }
// 
// TEST_F(Prog_Opts_Tests, Non_Default_Quest) {
//     BFS::copy("Quest_Files/Default_Quest.Evolvix.txt",
//               "Not_Default.txt");
//     std::string Cmd1 = "Evolvix_Core_Interpreter -m Not_Default.txt  2>&1";
//     auto Info_Positional
//         = Get_Ret_Code_And_Output(Cmd1.c_str());
// 
//     std::string Cmd2 = "Evolvix_Core_Interpreter -m -qNot_Default.txt  2>&1";
//     auto Info_Explicit
//         = Get_Ret_Code_And_Output(Cmd2.c_str());
//     BFS::remove("./Not_Default.txt");
// 
//     //check that the worker ran
//     EXPECT_EQ(0, Info_Positional.first);
//     EXPECT_EQ(0, Info_Explicit.first);
//     EXPECT_TRUE(Regex_Found(Info_Positional.second, Run_Regex));
//     EXPECT_TRUE(Regex_Found(Info_Explicit.second,   Run_Regex));
// }
// 
// TEST_F(Prog_Opts_Tests, Help_Does_Not_Run_Quest) {
//     auto Run_Info
//     = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter -m -h Quest_Files/Default_Quest.Evolvix.txt  2>&1");
//     EXPECT_EQ(0, Run_Info.first);
//     
//     //checks that the help menu displays and that Worker_Mock's
//     //Define_Extra_Opts function is called.
//     EXPECT_TRUE(Regex_Found(Run_Info.second, boost::regex("options")));
//     
//     //check that the worker did not run
//     EXPECT_FALSE(Regex_Found(Run_Info.second, Run_Regex));
//     
// }
// 
// TEST_F(Prog_Opts_Tests, Parse_Quest_Only) {
//     auto Run_Info
//     = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter -m --quest Quest_Files/Default_Quest.Evolvix.txt --parse_only parsed_quest.epb  2>&1");
//     EXPECT_EQ(0, Run_Info.first);
//     
//     //checks that the help menu displays and that Worker_Mock's
//     //Define_Extra_Opts function is called.
//     EXPECT_TRUE(BFS::exists(BFS::path("parsed_quest.epb")));
//     
//     BFS::remove("Default_Quest.Evolvix.txt");
//     
//     //check that the worker did not run
//     EXPECT_FALSE(Regex_Found(Run_Info.second, Run_Regex));
//     
// }
// 
// TEST_F(Prog_Opts_Tests, Parse_Errors_Cause_Nonzero_Return_Code) {
//     BFS::copy("Quest_Files/Broken_Quest.Evolvix.txt",
//               "Default_Quest.Evolvix.txt");
//     
//     auto Run_Info = Get_Ret_Code_And_Output("Evolvix_Core_Interpreter -m  2>&1");
//     BFS::remove("Default_Quest.Evolvix.txt");
//     
//     //check that the worker ran successfully
//     EXPECT_NE(0, Run_Info.first); //ret code should not be 0
// }


