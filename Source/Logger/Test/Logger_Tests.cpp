/// 
///  @file  Logging_Tests.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 8/16/13  Authors and contributors as listed in the corresponding 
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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     Tests logging in Evolvix.
////////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>
#include <Evolvix_Headers/Logger.hpp>

namespace E = Evolvix;

TEST(Logger, Switch_Between_Debug_Normal) {
    ELOG(DEBUG) << "1st debug  message";
    ELOG(INFO) << "1st info  message";
    ELOG(WARNING) << "1st warning message";
    ELOG(CRITICAL) << "1st error message";

    E::Logger::Log_With_Debug_Settings();
    
    ELOG(DEBUG) << "2nd debug  message";
    ELOG(INFO) << "2nd info  message";
    ELOG(WARNING) << "2nd warning message";
    ELOG(CRITICAL) << "2nd error message";
    
    E::Logger::Log_With_Default_Settings();
    
    ELOG(DEBUG) << "3rd debug  message";
    ELOG(INFO) << "3rd info  message";
    ELOG(WARNING) << "3rd warning message";
    ELOG(CRITICAL) << "3rd error message";
}

TEST(Logger, Fast_Logging) {
    int a = 42;
    int b = 55;
    ELOG(WARNING) << "first msg" << "second msg: " << a << b;
}