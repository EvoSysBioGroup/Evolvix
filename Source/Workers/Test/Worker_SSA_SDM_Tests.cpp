//
//  @file  Worker_SSA_SDM_Tests.cpp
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
#include <boost/filesystem.hpp>

namespace Evolvix {}
namespace E = ::Evolvix;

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

class Worker_And_Quest_Tests : public ::testing::Test {
protected:
    
    //SetUp puts the Evolvix Quest file path into Quest_Path_Stream
    //the name of the current test dictates which Quest file is chosen
    virtual void SetUp() {
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
        << Build_Dir
        << "/SSA_SDM_Quest_Files/"
        << ::testing::UnitTest::GetInstance()->current_test_info()->name()
        << ".epb";
        
        std::stringstream SSA_SDM_Worker_Path_Stream;
        SSA_SDM_Worker_Path_Stream << Build_Dir << "/Worker_SSA_SDM";
        
        std::stringstream Command_Stream;
        Command_Stream
        << SSA_SDM_Worker_Path_Stream.str()
        << " " << Quest_Path_Stream.str();
        Command = Command_Stream.str().c_str();

    }
    
    const char* Command;
};

TEST_F(Worker_And_Quest_Tests, Uninitialized_Part_Amounts) {
    std::system(Command);
}

