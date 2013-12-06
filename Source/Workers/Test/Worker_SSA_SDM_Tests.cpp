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

#include "gtest/gtest.h"
#include "boost/filesystem.hpp"

namespace BFS = boost::filesystem;

class Worker_SSA_SDM_Option_Tests : public ::testing::Test {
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

TEST_F(Worker_SSA_SDM_Option_Tests, Lazy_Update_Valid_Settings) {
    EXPECT_EQ(0, std::system("./Worker_SSA_SDM --Lazy_Update mRNA=0.1")/256);
    EXPECT_EQ(0, std::system("./Worker_SSA_SDM -l mRNA=0.1")/256);
    EXPECT_EQ(0, std::system("./Worker_SSA_SDM -l mRNA=0.1 Protein=0.2")/256);
    EXPECT_EQ(0, std::system("./Worker_SSA_SDM -l mRNA=0")/256);
}

TEST_F(Worker_SSA_SDM_Option_Tests, Lazy_Update_Invalid_Settings) {
    EXPECT_EQ(1, std::system("./Worker_SSA_SDM -l mRNA= 0.1")/256);
    EXPECT_EQ(1, std::system("./Worker_SSA_SDM -l mRNA=0.1Protein=0.2")/256);
    EXPECT_EQ(1, std::system("./Worker_SSA_SDM -l mRNA=-0.1")/256);
}

TEST_F(Worker_SSA_SDM_Option_Tests, Lazy_Update_Duplicate_Warning) {
    EXPECT_EQ(0, std::system("./Worker_SSA_SDM -l mRNA=0.1 mRNA=0.2")/256);
}