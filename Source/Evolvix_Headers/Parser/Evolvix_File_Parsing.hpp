//
//  Evolvix_File_Initial_Parsing.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/17/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef	DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
#define  DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai

#include <string>

#include "Evolvix_Protobuf_Full.pb.h"
#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Transformer.hpp"

namespace EPB = Evolvix::Internal_Rep::Protobuf;
namespace EIR = Evolvix::Internal_Rep;


namespace Evolvix {
    class Parser {
    public:
        Parser();
        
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
///  @brief     Populates a protobuf message with a mock model for testing
///  @details   <#ToDo_detailed_description#>
///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
///  @sa        <#ToDo_see_also_name#>
///
        EPB::Quest* Create_Predator_Prey_Internal_Rep();
        
    private:
        EIR::Interface_Input Interface_In;
    };
}


#endif	//DEFINED_Evolvix_File_Initial_Parsing_h___lskdjflweiojflskdfjlsijeflai
