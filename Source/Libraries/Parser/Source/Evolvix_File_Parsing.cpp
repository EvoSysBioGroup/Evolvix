/// 
///  @file  Evolvix_File_Parsing.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/26/13  Authors and contributors as listed in the corresponding 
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

#include    <iostream>
#include    "Evolvix_Headers/Parser.hpp"
#include    "boost/filesystem.hpp"



namespace BFS = boost::filesystem;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

Evolvix::Parser::Parser() {}

Evolvix::Parser::Parser(EPB::Quest* IR_ptr) : Interface_In(IR_ptr) {}

Evolvix::Parser::~Parser() {}

EPB::Quest* Evolvix::Parser::Create_Predator_Prey_Internal_Rep() {

//    // Create the Quest message object
//    EPB::Quest* DemoQuest = new EPB::Quest;
//    EIR::Interface_Input Quest_Write(DemoQuest);
//
//    //set constants (these aren't actually used)
//    Evolvix::Item_ID NamespaceID = 0;
//    std::string UserIndex = "";
//    std::string SubCatName = "";
//    Evolvix::Item_ID SubCatID = 0;
//    std::string AmountForPropensity = "0";
//    
//    //set constants that ARE actually used
//    std::string Sim_Time_Start = "0";
//    std::string Sim_Time_Stop = "30";
//    Evolvix::uint64 Number_Of_Runs = 1;
//    std::string Rate_0 = ".8";
//    std::string Rate_1 = ".008";
//    std::string Rate_2 = ".005";
//    std::string Rate_3 = ".6";
//    
//    Evolvix::Simulation_ID Sim_ID = Quest_Write.Add_Simulation();
//    Quest_Write.Set_EIR__Simulation__SSA_SDM_Details(Sim_ID, Number_Of_Runs);
//    Quest_Write.Set_EIR__Simulation__Time(Sim_ID, Sim_Time_Start, Sim_Time_Stop);
//    
//    
//    Evolvix::Part_ID ID_Rabbit = Quest_Write.Get_Part_ID(NamespaceID, "Rabbit", UserIndex, SubCatName, SubCatID);
//    Evolvix::Part_ID ID_Fox    = Quest_Write.Get_Part_ID(NamespaceID, "Fox", UserIndex, SubCatName, SubCatID);
//    Quest_Write.Set_EIR__Part__Amount_Initial(ID_Rabbit, "100");
//    Quest_Write.Set_EIR__Part__Amount_Initial(ID_Fox, "20");
//    
//    Evolvix::Action_ID Action_0_ID = Quest_Write.Get_Action_ID(NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Evolvix::Action_ID Action_1_ID = Quest_Write.Get_Action_ID(NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Evolvix::Action_ID Action_2_ID = Quest_Write.Get_Action_ID(NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Evolvix::Action_ID Action_3_ID = Quest_Write.Get_Action_ID(NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_0_ID, "Rabbit", "1", "2", AmountForPropensity, "Produced");
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_0_ID, "Rabbit", "-1", "1", AmountForPropensity, "Consumed");
//    
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_1_ID, "Rabbit", "-1", "1", AmountForPropensity, "Consumed");
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_1_ID, "Fox", "-1", "1", AmountForPropensity, "Consumed");
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_1_ID, "Fox", "1", "1", AmountForPropensity, "Produced");
//    
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_2_ID, "Rabbit", "-1", "1", AmountForPropensity, "Consumed");
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_2_ID, "Fox", "-1", "1", AmountForPropensity, "Consumed");
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_2_ID, "Fox", "1", "2", AmountForPropensity, "Produced");
//    
//    Quest_Write.Add_Part_Transformation(NamespaceID, Action_3_ID, "Fox", "-1", "1", AmountForPropensity, "Consumed");
//    
//    Quest_Write.Add_Rate(Rate_0, Action_0_ID, NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Quest_Write.Add_Rate(Rate_1, Action_1_ID, NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Quest_Write.Add_Rate(Rate_2, Action_2_ID, NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    Quest_Write.Add_Rate(Rate_3, Action_3_ID, NamespaceID, "", UserIndex, SubCatName, SubCatID);
//    
//    Evolvix::TimeSeries_ID TS_1_ID = Quest_Write.Add_TimeSeries();
//    Evolvix::TimeSeries_ID TS_2_ID = Quest_Write.Add_TimeSeries();
//    
//    Quest_Write.Set_EIR__TimeSeries_Details(TS_1_ID,
//                                             "0",
//                                             Sim_Time_Start,
//                                             Sim_Time_Stop,
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "");
//    
//    Quest_Write.Set_EIR__TimeSeries_Details(TS_2_ID,
//                                             "1",
//                                             Sim_Time_Start,
//                                             Sim_Time_Stop,
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "",
//                                             "");
//    
//    return DemoQuest;

	return nullptr;

}


EPB::Quest* Evolvix::Parser::Evolvix_File_Parsing_glob(const std::string Quest_File_Path)
{

////
//   Test file existence
////
    if (Quest_File_Path.empty())
    {
        std::cerr << "File path passed to Evolvix_File_Parsing was empty. This should be an error." << std::endl;
    }else
    {
        BFS::path Quest_Path = Quest_File_Path;
        if (! BFS::exists(Quest_Path)) {
            std::cerr << "\nError in Parser: " << Quest_Path.string() << " was not found.";
            std::cerr << "Please check that the name is correct and that the file exists." << std::endl;
            return nullptr;
        }
    }

	Evolvix_Language_Definition_ANTLRLexer::InputStreamType input((ANTLR_UINT8*)Quest_File_Path.c_str(), ANTLR_ENC_8BIT);
	Evolvix_Language_Definition_ANTLRLexer eLexer(&input);	    // CLexerNew is generated by ANTLR
	Evolvix_Language_Definition_ANTLRParser::TokenStreamType tstream(ANTLR_SIZE_HINT, eLexer.get_tokSource() );
	Evolvix_Language_Definition_ANTLRParser eParser(&tstream);  // CParserNew is generated by ANTLR3
    
    EPB::Quest* myNewQuest = new EPB::Quest;
    
    if (eParser.Set_Quest(myNewQuest)){
        std::cerr << "FATAL ERROR: Setting the new Quest object in the Parser failed." << std::endl;
        return nullptr;
    }
    
        
    // The following text structure is made to play well with the optics of google test output like:
    //
    //    [----------] Global test environment set-up.
     //    [ RUN      ] SampleParserTests.firstTest
    //                 ========== Parse Start ==========
    std::cout << "             ========== Parse Start =========="  << std::endl;  //"<<=== Parse Start"
    eParser.c_QuestFile();
    std::cout << "             ========== Parse End   =========="  << std::endl;  //"<<=== Parse End"
    //std::cout << Internal_Rep_ptr->DebugString();
    return myNewQuest;
}

