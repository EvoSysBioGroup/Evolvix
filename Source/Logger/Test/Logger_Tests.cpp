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
    
            ELOG(SEVERITY_ALL) << "SEVERITY_ALL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(STATE_ALL) << "STATE_ALL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(STATE_MID) << "STATE_MID Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(STATE_KEY) << "STATE_KEY Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(DEBUG_ALL) << "DEBUG_ALL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(DEBUG_MID) << "DEBUG_MID Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
                    ELOG(DEBUG) << "DEBUG Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(DEBUG_KEY) << "DEBUG_KEY Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(MILESTONE_ALL) << "MILESTONE_ALL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(MILESTONE_MID) << "MILESTONE_MID Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
                    ELOG(INFO) << "INFO Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(MILESTONE_KEY) << "MILESTONE_KEY Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(WARNING_ALL) << "WARNING_ALL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(WARNING_MID) << "WARNING_MID Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
                    ELOG(WARNING) << "WARNING Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(WARNING_KEY) << "WARNING_KEY Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_EASY) << "ERROR_EASY Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_BY_USER) << "ERROR_BY_USER Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
                    ELOG(CRITICAL) << "CRITICAL Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
                    ELOG(CRITICALBAD) << "CRITICALBAD Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_BY_CODER) << "ERROR_BY_CODER Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_JAMMEDJOB) << "ERROR_JAMMEDJOB Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_IN_SCIENCE) << "ERROR_IN_SCIENCE Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(ERROR_CATASTROPHE) << "ERROR_CATASTROPHE Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
            ELOG(SEVERITY_NONE) << "SEVERITY_NONE Log Severity Message from EvolvixBoostLogger of 1_Switch_Between_Debug_Normal";
    
    

    E::Logger::Log_With_Debug_Settings();

            ELOG(DEBUG) << "2nd debug  message";
            ELOG(INFO) << "2nd info  message";
            ELOG(WARNING) << "2nd warning message";
            ELOG(CRITICAL) << "2nd error message";
            
            ELOG(SEVERITY_ALL) << "SEVERITY_ALL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(STATE_ALL) << "STATE_ALL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(STATE_MID) << "STATE_MID Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(STATE_KEY) << "STATE_KEY Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(DEBUG_ALL) << "DEBUG_ALL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(DEBUG_MID) << "DEBUG_MID Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
                    ELOG(DEBUG) << "DEBUG Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(DEBUG_KEY) << "DEBUG_KEY Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(MILESTONE_ALL) << "MILESTONE_ALL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(MILESTONE_MID) << "MILESTONE_MID Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
                    ELOG(INFO) << "INFO Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(MILESTONE_KEY) << "MILESTONE_KEY Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(WARNING_ALL) << "WARNING_ALL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(WARNING_MID) << "WARNING_MID Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
                    ELOG(WARNING) << "WARNING Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(WARNING_KEY) << "WARNING_KEY Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_EASY) << "ERROR_EASY Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_BY_USER) << "ERROR_BY_USER Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
                    ELOG(CRITICAL) << "CRITICAL Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
                    ELOG(CRITICALBAD) << "CRITICALBAD Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_BY_CODER) << "ERROR_BY_CODER Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_JAMMEDJOB) << "ERROR_JAMMEDJOB Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_IN_SCIENCE) << "ERROR_IN_SCIENCE Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(ERROR_CATASTROPHE) << "ERROR_CATASTROPHE Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
            ELOG(SEVERITY_NONE) << "SEVERITY_NONE Log Severity Message from EvolvixBoostLogger of 2_Log_With_Debug_Settings";
    

    E::Logger::Log_With_Default_Settings();

            ELOG(DEBUG) << "3rd debug  message";
            ELOG(INFO) << "3rd info  message";
            ELOG(WARNING) << "3rd warning message";
            ELOG(CRITICAL) << "3rd error message";
            
            
    
            ELOG(SEVERITY_ALL) << "SEVERITY_ALL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(STATE_ALL) << "STATE_ALL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(STATE_MID) << "STATE_MID Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(STATE_KEY) << "STATE_KEY Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(DEBUG_ALL) << "DEBUG_ALL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(DEBUG_MID) << "DEBUG_MID Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
                    ELOG(DEBUG) << "DEBUG Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(DEBUG_KEY) << "DEBUG_KEY Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(MILESTONE_ALL) << "MILESTONE_ALL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(MILESTONE_MID) << "MILESTONE_MID Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
                    ELOG(INFO) << "INFO Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(MILESTONE_KEY) << "MILESTONE_KEY Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(WARNING_ALL) << "WARNING_ALL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(WARNING_MID) << "WARNING_MID Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
                    ELOG(WARNING) << "WARNING Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(WARNING_KEY) << "WARNING_KEY Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_EASY) << "ERROR_EASY Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_BY_USER) << "ERROR_BY_USER Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
                    ELOG(CRITICAL) << "CRITICAL Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
                    ELOG(CRITICALBAD) << "CRITICALBAD Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_BY_CODER) << "ERROR_BY_CODER Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_JAMMEDJOB) << "ERROR_JAMMEDJOB Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_IN_SCIENCE) << "ERROR_IN_SCIENCE Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(ERROR_CATASTROPHE) << "ERROR_CATASTROPHE Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
            ELOG(SEVERITY_NONE) << "SEVERITY_NONE Log Severity Message from EvolvixBoostLogger of 3_Log_With_Default_Settings";
    
    
            
            
}

TEST(Logger, Fast_Logging) {
    int a = 42;
    int b = 55;
    ELOG(WARNING_KEY) << "first msg" << "second msg: " << a << b;
}
