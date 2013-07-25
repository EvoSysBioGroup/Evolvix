/// 
///  @file  Parser_IntRep_Integration_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/27/13  Authors and contributors as listed in the corresponding 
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

#include "Evolvix_Headers/Parser/Evolvix_File_Parsing.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"

#include <sstream>
#include <iostream>

#include "gtest/gtest.h"

#include "boost/filesystem.hpp"

namespace E = ::Evolvix;

//since Build_Dir is in an unnamed namespace, it is not accessible outside the
//translation unit
namespace {
    std::string Exec_Build_Dir;
}

class Build_Dir_Env : public ::testing::Environment {
public:
    Build_Dir_Env(const std::string& Exec_Path_rpar) {
        Exec_Build_Dir = Exec_Path_rpar;
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    //argv[0] contains the path to the executable for this file
    std::string Exec_Path =
        boost::filesystem::path(argv[0]).parent_path().string();
    ::testing::AddGlobalTestEnvironment(new Build_Dir_Env(Exec_Path));
    
    return RUN_ALL_TESTS();
}

class SampleParserTests : public ::testing::Test {
protected:
    
    //SetUp puts the Evolvix quest file into an internal representation
    //the name of the current test dictates which quest file is chosen
    virtual void SetUp() {
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
            << Exec_Build_Dir
            << "/Quest_Files/"
            << ::testing::UnitTest::GetInstance()->current_test_info()->name()
            << ".txt";
        
        E::Parser myParser;
        EPB::Quest* Internal_Rep_ptr =
            myParser.Evolvix_File_Parsing_glob(Quest_Path_Stream.str().c_str());
        
        if (Internal_Rep_ptr == NULL){
            std::cerr
                << "Parser error while processing: "
                << Quest_Path_Stream.str() << std::endl;
            FAIL();
        }
        Interface_Out.Set_Internal_Rep(Internal_Rep_ptr);
    }
    
    E::Internal_Rep::Interface_Output Interface_Out;
};

TEST_F(SampleParserTests, firstTest) {
    EXPECT_EQ(2, Interface_Out.Get_EIR__Part__ID_Maximal());
}

TEST_F(SampleParserTests, secondTest) {
    EXPECT_EQ(2, Interface_Out.Get_EIR__Part__ID_Maximal());
    EXPECT_EQ(1, Interface_Out.Get_EIR__Action__ID_Maximal());
    
    std::vector<E::Part_ID> Affected_Parts;
    Affected_Parts = Interface_Out.Get_EIR__Action__AffectedBy_Part__ID(0);
    
    //params are (Action_ID, Part_ID)
    double Net_Change_PartA = Interface_Out.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, Affected_Parts[0]);
    EXPECT_EQ(-1, Net_Change_PartA);
    
    double Net_Change_PartB = Interface_Out.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, Affected_Parts[1]);
    EXPECT_EQ(1, Net_Change_PartB);
}
