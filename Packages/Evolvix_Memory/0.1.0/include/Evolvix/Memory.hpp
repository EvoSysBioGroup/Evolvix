///
///  @file  Memory.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 08/09/2014  Authors and contributors as listed in the corresponding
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

#ifndef EVOLVIX_MEMORY_H
#define	EVOLVIX_MEMORY_H

#include "Evolvix/Memory/Exception.hpp"
#include "Evolvix_Headers/Logger.hpp"

 

////////////////////////////////////////////////////////////////////////////////
///  @brief   <#ToDo_brief_description#>
///  @details <#ToDo_detailed_description#>
///  @sa      <#ToDo_see_also_name#>
////////////////////////////////////////////////////////////////////////////////
namespace Evolvix {
    class Memory {
    public:
        Memory();
        
		~Memory();
        
        int run();
		
		
		////////////////////////////////////////////////////////////////////////////////
        ///  @brief   Test error reporting in panic situations
        ///  @details Purpose of the function is to test if Evolvix Memory is 
        ///  working well enough to report *any* error at Evolvix Runtime. 
        ///  It does so by 
        ///    1. try catch an official error to test recognize EIR problems
        ///    2. pass it on to the offical error log (to allow outside checks 
        ///       if everything works)
        ///  @sa      ToDo_see_also_name
		///  @param    ErrorMessage   Configure the output to show up in the Log
		///  @return   Result of the test: 0 for Fail and 1 for OK.
        ////////////////////////////////////////////////////////////////////////////////
		bool Test_Memory_Error_Log (std::string ErrorMessage);
     
        
//       https://github.com/NickStrupat/CacheLineSize   
//       #ifndef CACHELINESIZE_H_INCLUDED
//  #define CACHELINESIZE_H_INCLUDED

// Author: Nick Strupat
// Date: October 29, 2010
// Returns the cache line size (in bytes) of the processor, or 0 on failure

// #include <stddef.h>

    std::size_t CacheLineSizeBytes();


		
		
		
		
    };
}
#endif	/* EVOLVIX_MEMORY_H */







/// LL development scraps:

        
		
		
		////////////////////////////////////////////////////////////////////////////////
        ///  @brief   <#ToDo_brief_description#>
        ///  @details <#ToDo_detailed_description#>
        ///  @sa      <#ToDo_see_also_name#>
		///  @param    ToDo_Name   ToDo_Description
		///  @return   ToDo_Description_of_return
        ////////////////////////////////////////////////////////////////////////////////

        
		
