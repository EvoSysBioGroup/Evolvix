//
//  @file  Worker_CFD_Tests.cpp
//
//  Licensing of this file is governed by the Evolvix Contributors License Agreement
//  as described at http://evolvix.org/intro/legal
//
//  The license chosen for this file is the BSD-3-Clause
//  ( http://opensource.org/licenses/BSD-3-Clause ):
//
//  Copyright (c) 7/11/13  Authors and contributors as listed in the corresponding
//                code repository of this file and associated organizations if applicable.
//                All rights reserved.
//////////////////////////////////////////////////////////////////////////////
//  Redistribution and use in source and binary forms, with or without modification,
//  are permitted provided that the following conditions are met:
//   - Redistributions of source code must retain the above copyright notice,
//     this list of conditions and the following disclaimer.
//   - Redistributions in binary form must reproduce the above copyright notice,
//     this list of conditions and the following disclaimer in the documentation
//     and/or other materials provided with the distribution.
//   - Neither the names of authors nor the names of their organizations nor
//     the names of other contributors to the project may be used to endorse or promote
//     products derived from this software without specific prior written permission.
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
//  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
//  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
//  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
//  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
//  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
//  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
//  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
//  OF THE POSSIBILITY OF SUCH DAMAGE.
//////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>
#include <boost/filesystem/operations.hpp>
#include <Evolvix_Headers/Workers/worker_cfd.hpp>
#include <cstdlib>

namespace E = ::Evolvix;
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
    BFS::current_path(Dir); //not thread safe
    return RUN_ALL_TESTS();
}

class Worker_CFD_Quest_Tests : public ::testing::Test {
protected:
    //SetUp puts the Evolvix Quest file path into Quest_Path
    //the name of the current test dictates which Quest file is chosen
    virtual void SetUp() {
        std::stringstream Worker_CFD_Path_Stream;
        Worker_CFD_Path_Stream << Build_Dir << "/Worker_CFD";
        if(! boost::filesystem::exists(Worker_CFD_Path_Stream.str())) FAIL();
            
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
        << Build_Dir
        << "/Quest_Files/"
        << ::testing::UnitTest::GetInstance()->current_test_info()->name()
        << ".epb";
        if(! boost::filesystem::exists(Quest_Path_Stream.str())) FAIL();
        
        std::stringstream Start_Worker_Command_Stream;
        Start_Worker_Command_Stream
        << Worker_CFD_Path_Stream.str() << " "
        << Quest_Path_Stream.str() << " ";
        
        Start_Worker_Command = Start_Worker_Command_Stream.str();
    }
    
    std::string Start_Worker_Command;
};

class Worker_CFD_Tests : public ::testing::Test {
protected:
    //SetUp puts the Evolvix Quest file path into Quest_Path
    //the name of the current test dictates which Quest file is chosen
    virtual void SetUp() {
        BFS::copy("./Quest_Files/Default_Quest.Evolvix.epb",
                  "./Default_Quest.Evolvix.epb");
    }
    
    virtual void TearDown() {
        BFS::remove("./Default_Quest.Evolvix.epb");
    }
};

//check that the output matches the paper's results
//paper is by David Anderson, and it's on coupled finite differences
//
//Expected value of the number of proteins at time 30 is approx. 79.941
//
//derivative of the E[# proteins] at time 30 with respect to
//mRNA degradation is approx. -318.073
TEST_F(Worker_CFD_Quest_Tests, Transcription_Translation) {
    std::string Basic_Command = Start_Worker_Command;
    
    std::string Mean_cmd(Basic_Command + "-m 0.5 --Rel_Eps 0.05");
    std::cout << "cmd: " << Mean_cmd;
    EXPECT_EQ(0, std::system(Mean_cmd.c_str())/256);
    
    std::string Deriv_cmd(Basic_Command + "-d 0.5 --Rel_Eps 0.05");
    EXPECT_EQ(0, std::system(Deriv_cmd.c_str())/256);
}


TEST_F(Worker_CFD_Tests, Desired_Output_Underspecified) {
    EXPECT_EQ(1, std::system("./Worker_CFD --Rel_Eps 0.1")/256);
    EXPECT_EQ(1, std::system("./Worker_CFD -m --Rel_Eps 0.1")/256);
}

TEST_F(Worker_CFD_Tests, Desired_Output_Overspecified) {
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0.1 -m 0.2 --Rel_Eps 0.1")/256);
    EXPECT_EQ(1, std::system("./Worker_CFD -d 0.1 -d 0.2 --Rel_Eps 0.1")/256);
}

TEST_F(Worker_CFD_Tests, Invalid_Rel_Tol) {
    EXPECT_EQ(1, std::system("./Worker_CFD -m -0.25")/256);
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0")/256);
}

TEST_F(Worker_CFD_Tests, Invalid_Rel_Eps) {
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0.1 --Rel_Eps -0.25")/256);
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0.1 --Rel_Eps 0")/256);
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0.1 --Rel_Eps 1.1")/256);
}

TEST_F(Worker_CFD_Tests, Multiple_Opts_Errors) {
    EXPECT_EQ(1, std::system("./Worker_CFD -m 0 --Rel_Eps 0")/256);
}

