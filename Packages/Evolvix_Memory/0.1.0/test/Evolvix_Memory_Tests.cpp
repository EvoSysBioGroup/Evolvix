///
///  @file  Coordinator_Tests.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 11/15/13  Authors and contributors as listed in the corresponding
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

#include "Evolvix/Memory.hpp"
#include <gtest/gtest.h>




// More on how Gtest works
// https://code.google.com/p/googletest/wiki/Primer


// Seths initial test to test the testing.
TEST(							// This starts a new test .Copy all of this for next test.
	Evolvix_Memory_Tests,		// Name of the test suite
	Test_1_Run					// Name of the Test, no spaces allowed affects output 
								// any code asking for a test with this name
) {
    ::Evolvix::Memory demo;		// Instantiates the Memory class ready for testing
	
	
    EXPECT_EQ(0, demo.run());	
		// Run the test by calling the "run" function, which is expected 
		// in this case to return an integer with value 0.
		// EXPECT_EQ  is the Google Gtest Magic, which tests equality.
		
		// Other such Magic things are found at: 
		// https://code.google.com/p/googletest/wiki/Primer
}


// To test the panic error reporting for emegencies
TEST(							// This starts a new test .Copy all of this for next test.
	Evolvix_Memory_Tests,		 
	Test_2_Panic_Error_Message_Fn 
) {

    // Set up the Log that reports errors
    

    // Throw the message that should get reported 
    ::Evolvix::Memory PanicTestMemory;			
    EXPECT_EQ(true, PanicTestMemory.Test_Memory_Error_Log( "Panic error reporting test by test suite..."));	
    
    
    // Get the message again out from the log
    
    
		
}


