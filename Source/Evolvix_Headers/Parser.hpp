/// 
///  @file  Parser.hpp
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

#ifndef Parser_hpp
#define Parser_hpp

#include <string>
#include <iostream>

#include    "boost/filesystem.hpp"
namespace BFS = boost::filesystem;


#include "Evolvix_Headers/Internal_Rep.hpp"

#include "Parser/Evolvix_Language_Definition_ANTLRLexer.hpp"
#include "Parser/Evolvix_Language_Definition_ANTLRParser.hpp"

namespace EPB = Evolvix::Internal_Rep::Protobuf;
namespace EIR = Evolvix::Internal_Rep;


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///  @brief   Top level namespace for the Evolvix project
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace Evolvix {

    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   ￼
    ///  @details ￼
    ///  @sa      ￼
    ////////////////////////////////////////////////////////////////////////////////
    class Parser {

        // Quest *currentQuest;

         ///< The path of the Evolvix Quest file to parse
        
        public:
        
            // Constructors

            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Parser class constructor
            ///  @details   The Parser is where an Evolvix Quest file is processed from text into the Internal Representation
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            Parser ();
        
            
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Parser class constructor
            ///  @details   The Parser is where an Evolvix Quest file is processed from text into the Internal Representation
            ///  @param     Input_File_Name     A char string with the path and file name of the Quest file to process
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            Parser (char  Input_File_Name[]);

            
            
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Parser class constructor
            ///  @details   The Parser is where an Evolvix Quest file is processed from text into the Internal Representation
            ///  @param     Input_File_Name     A char string with the path and file name of the Quest file to process
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            Parser(Evolvix::Internal_Rep::Protobuf::Quest*);
        
        
        
            ~Parser();
            

            ////////////////////////////////////////////////////////////////////////////////
			///  @brief     Calls the actual code to parse a Quest
			///  @details   <#ToDo_detailed_description#>
			///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
			///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
			///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
			///  @sa        <#ToDo_see_also_name#>
			///
            EPB::Quest* Evolvix_File_Parsing_glob(const std::string);

            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Initalize the Quest file to Parse
            ///  @details   ￼
            ///  @param     Input_File_Name     A char string with the path and file name of the Quest file to process
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            void Set_Quest(char  Input_File_Name[]);
        
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Get the file path of current Evolvix Quest
            ///  @details   ￼
            ///  @return    ToDo_return_parameter ￼
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            const std::string Quest_File_Path();
        
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Initalize the Quest file to Parse
            ///  @details   ￼
            ///  @param     Input_File_Name     A char string with the path and file name of the Quest file to process
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            // quest_pb_message_or_interface_object Parse()

            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Initalize the Quest file to Parse
            ///  @details   ￼
            ///  @param     Input_File_Name     A char string with the path and file name of the Quest file to process
            ///  @exception ￼ ￼
            ///  @sa        ￼
            ///
            // quest_pb_message_or_interface_object Parse(Input_File_Name)
        
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Populates a protobuf message with a mock model for testing
            ///  @details   <#ToDo_detailed_description#>
            ///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
            ///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
            ///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
            ///  @sa        <#ToDo_see_also_name#>
            ///
            EPB::Quest* Create_Predator_Prey_Internal_Rep();


        
        
        
        
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Parse the stream using the given lens
            ///
            EPB::Quest* Parse(const std::istream*, const std::istream*);
        
        
            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     Parse the file at the given boost path
            ///  @details   This should not be used.  It is a demo.  Use the stream based parse method instead.
            ///
            EPB::Quest* Parse(const BFS::path*);

            ////////////////////////////////////////////////////////////////////////////////
            ///  @brief     A demo of the LLVM code
            ///
            EPB::Quest* LLVM_Demo(std::istream* Quest_Stream);

        private:
            EIR::Interface_Input Interface_In;

    };

}

#endif
