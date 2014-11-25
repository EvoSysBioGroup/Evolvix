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

#include "Evolvix_Headers/parser.hpp"
#include "Evolvix_Headers/internal_rep.hpp"

#include <sstream>
#include <iostream>

#include "gtest/gtest.h"

#include "boost/filesystem.hpp"

namespace E   = ::Evolvix;
namespace EPB = ::Evolvix::Internal_Rep::Protobuf;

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

class SampleParserTests : public ::testing::Test {
protected:
    
    //SetUp puts the Evolvix quest file into an internal representation
    //the name of the current test dictates which quest file is chosen
    virtual void SetUp() {
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
            << Build_Dir
            << "/Quest_Files/"
            << ::testing::UnitTest::GetInstance()->current_test_info()->name()
            << ".txt";
        
        E::Parser myParser;
        //Internal_Rep_ptr = myParser(Quest_Path_Stream.str().c_str());
        
        myParser.parseEvolvixFile(Quest_Path_Stream.str().c_str());

//        Interface_Out.Set_Internal_Rep(Internal_Rep_ptr);
  //      Interface_In.Set_Internal_Rep(Internal_Rep_ptr);
    }
	
	void parserShouldFail() const {
		ASSERT_EQ(nullptr, Internal_Rep_ptr);
	}
	
	void Message_ParserShould_Succeed() const {
		std::cout << " +++++++++++++++++++++ Parse Above Should Have Succeed ++++++++++++++++++++" << std::endl;
	}
	
	void Message_ParserShould_Fail () const {
		std::cout << " --------------------- Parse Above Should Have Failed  --------------------" << std::endl;
	}
	
	/*
			        if (Internal_Rep_ptr == NULL){
            std::cerr
                << "Parser error while processing: "
                << Quest_Path_Stream.str() << std::endl;
            FAIL();
        }
		*/
    
	EPB::Quest* Internal_Rep_ptr;
  //  E::Internal_Rep::Interface_Output Interface_Out;
   // E::Internal_Rep::Interface_Input Interface_In;
};



//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//
//			TESTS
//
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//
// All tests for EvolvixCode have the test code a file with the followiing 
// Naming rules
// 
// testIDsortedCounting_MustPassOrFAIL_Test__CommentonWhatIsBeingTested.txt
//
//	a1_MustPass_Test__Default_Quest_File_2014_08.txt
//	b10_MustPass_Test__SimpleActionParsing.txt
//	b11_MustPass_Test__ActionArrowWithoutRate.txt
//	b12_MustPass_Test__ActionArrowLength.txt
//	b13_MustFAIL_Test__ActionArrowsTooShort.txt
//	b21_MustPass_Test__rule_b_Number_Unsigned.txt
//	b31_MustPass_Test__Comments.txt
//
// Do not use the ".txt" when adding the test below: Example:
//
//	File:				b31_MustPass_Test__Comments.txt
//  is used in test:	b31_MustPass_Test__Comments
//
// Where a MustPass_Test always calls at the end:
//
//	  Message_ParserShould_Succeed() ;
//
// and a MustFAIL_Test in the file name always indicates a call to 
//
//	  Message_ParserShould_Fail () ;  
//
//
//
//////////////////////////////////////////////////////////////////////////////// 


 
///////// Pure simple parser tests....
TEST_F(SampleParserTests, a1_MustPass_Test__Default_Quest_File_2014_08) {   
	
	  Message_ParserShould_Succeed() ;
	
	//  Message_ParserShould_Succeed() ;
	//  Message_ParserShould_Fail () ;  
}

TEST_F(SampleParserTests, b10_MustPass_Test__SimpleActionParsing) {
    // EXPECT_EQ(2, Interface_Out.Get_EIR__Part__ID_Maximal());
    // EXPECT_EQ(1, Interface_Out.Get_EIR__Action__ID_Maximal());
    
    std::vector<E::Part_ID> Affected_Parts;
   // Affected_Parts = Interface_Out.Get_EIR__Action__AffectedBy_Part__ID(0);
    
    //params are (Action_ID, Part_ID)
  //  double Net_Change_PartA = Interface_Out.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, Affected_Parts[0]);
    //EXPECT_EQ(-1, Net_Change_PartA);
    
   // double Net_Change_PartB = Interface_Out.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(0, Affected_Parts[1]);
    // EXPECT_EQ(1, Net_Change_PartB);
}
 
   
 
///////// Pure simple parser tests....
TEST_F(SampleParserTests, b11_MustPass_Test__ActionArrowWithoutRate) {   // Test_Comments == file name without ".txt" ending.
	
	  Message_ParserShould_Succeed() ;
	
	//  Message_ParserShould_Succeed() ;
	//  Message_ParserShould_Fail () ;  
}
 
 
  
 
///////// Pure simple parser tests....
TEST_F(SampleParserTests, b12_MustPass_Test__ActionArrowLength) {   // Test_Comments == file name without ".txt" ending.
	
	  Message_ParserShould_Succeed() ;
	
	//  Message_ParserShould_Succeed() ;
	//  Message_ParserShould_Fail () ;  
}
 
 

 
///////// Pure simple parser tests....
//TEST_F(SampleParserTests, b13_MustFAIL_Test__ActionArrowsTooShort) {   // Test_Comments == file name without ".txt" ending.
//	
	//  Message_ParserShould_Succeed() ;
//	  Message_ParserShould_Fail () ;  
//}
 







 
///////// Pure simple parser tests....
TEST_F(SampleParserTests, b21_MustPass_Test__Comments) {   // Test_Comments == file name without ".txt" ending.
	
	  Message_ParserShould_Succeed() ;
	
	//  Message_ParserShould_Succeed() ;
	//  Message_ParserShould_Fail () ;  
}






/*
TEST_F(SampleParserTests, b31_MustPass_Test__rule_b_Number_Unsigned  ) {
    // The goal: test the floating point parsing capabilities of Evolvix and how these end up in the internal representaiton. 
    // A series of Parts are initialized by a series of weird b_Number_Unsigned uses that users may use to put numbers into Evolvix.
    
    // EXPECT_EQ(2, Interface_Out.Get_EIR__Part__ID_Maximal());
    
    
    // variations of Zero
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_A"     )))  <<  " Initial Amount of zero_A     = 0.0"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_B"     )))  <<  " Initial Amount of zero_B     = .0"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_C"     )))  <<  " Initial Amount of zero_C     = .0000000000"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_D"     )))  <<  " Initial Amount of zero_D     = 0.0000000000"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_E"     )))  <<  " Initial Amount of zero_E     =  00000"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_F"     )))  <<  " Initial Amount of zero_F     =  00000."  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_G"     )))  <<  " Initial Amount of zero_G     =  00000.00000"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_H"     )))  <<  " Initial Amount of zero_G     =  ((100 zeros...))"  ;  
    EXPECT_EQ(0 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "zero_H"     )))  <<  " Initial Amount of zero_G     =  ((>1000 zeros... ; in a one off test, E didn't break by having 5MBs of 0s... wich we don't need to commit))"  ;  
         
    
    std::cout  << Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_A"     ))  <<  " test   Initial Amount of int_A     = 4"  ;
    
    // integers
    EXPECT_DOUBLE_EQ(4 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_A"     )))  <<  " Initial Amount of int_A     = 4"  ;  
    EXPECT_DOUBLE_EQ(43934875 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_B"     )))  <<  " Initial Amount of int_B     = 43934875"  ;  
    EXPECT_DOUBLE_EQ(1234567890123456 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_C"     )))  <<  " Initial Amount of int_C     =  1234567890123456"  ;  
    EXPECT_DOUBLE_EQ(12393485 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_D"     )))  <<  " Initial Amount of int_D     = 00000000000000000000000000000000000000000012393485"  ;  
    
    EXPECT_DOUBLE_EQ(9.485793487593847e21 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_E"     )))  <<  " Initial Amount of int_E     = 9485793487593847593847"  ;  
    EXPECT_DOUBLE_EQ(1.23456789e+42 , Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     )))  <<  " Initial Amount of int_F     =  1234567890000000000000000000000000000000000"  ;  

    
    // for debug purposes: The internal representation has the correct numbers, as manually verified by printout.
    // However, 
    
    // TODO: PROBLEM:  The following call to the Interface returns "0", whereas the internal representation has the correct number... 
    std::cout << "\nPROBLEM:  The following call to the Interface returns 0, whereas the internal representation has the correct number... \nManual test output...: ";
    Interface_Out.Quest_Internal_Rep_ReadOnly4Debug_ptr()->part(
                                                                (int)Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     )  ).specific().does().population().PrintDebugString()  ;
    Interface_Out.Quest_Internal_Rep_ReadOnly4Debug_ptr()->part(
                                                                (int)Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     )  ).specific().does().PrintDebugString()  ;
    Interface_Out.Quest_Internal_Rep_ReadOnly4Debug_ptr()->part(
                                                                (int)Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     )  ).specific().PrintDebugString()  ;
    Interface_Out.Quest_Internal_Rep_ReadOnly4Debug_ptr()->part(
                                                                (int)Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     )  ).PrintDebugString()  ;
    std::cout << "\nCheck this manually: The function that is supposed to find the right name doesn't find it, as the internal name finding index is not initialized...A manual check of int_F shows it should be 14, but it actually is : "<< Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "int_F"     ) <<"\n";

    
    // Check this manually: here are the right numbers in there...
    std::cout << "\nCheck this manually: here are the right numbers in there...\nManual test output of full protobut...: \n";
    //Interface_In.Quest_Internal_Rep_ReadOnly4Debug_ptr()->PrintDebugString() ;
    
    
    

    
    // floats without exponent
    
    
    // floats with exponent
    
    

    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "B"     )));

    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "C"     )));

    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "D"     )));

    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "E"     )));

    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "F"     )));
    EXPECT_EQ(4, Interface_Out.Get_EIR__Part__Amount_Initial(   Interface_In.Get_Part_ID_From_String_in_Current_Namespace (      "F"     )));
 
 

    
}
*/




 
///////// Pure simple parser tests....
TEST_F(SampleParserTests, b40_MustPass_Test__Units) {   // Test_Comments == file name without ".txt" ending.
	
	  Message_ParserShould_Succeed() ;
	
	//  Message_ParserShould_Succeed() ;
	//  Message_ParserShould_Fail () ;  
}




