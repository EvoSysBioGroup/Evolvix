///
///  @file  Logging.hpp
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
///  @brief     Used for all logging messages in Evolvix.
///  @details   This is a singleton class used by all logging clients. It is not currently thread safe.
////////////////////////////////////////////////////////////////////////////////

#ifndef Evolvix_Logging_hpp
#define Evolvix_Logging_hpp

#include <memory>
#include <fstream>

#include "boost/log/core.hpp"
#include "boost/log/expressions.hpp"
#include "boost/log/sinks/text_file_backend.hpp"
#include "boost/log/sinks/text_ostream_backend.hpp"
#include "boost/log/utility/setup/file.hpp"
#include "boost/log/utility/setup/common_attributes.hpp"
#include "boost/log/sources/severity_logger.hpp"
#include "boost/log/sources/record_ostream.hpp"
#include "boost/log/utility/empty_deleter.hpp"
#include "boost/log/attributes.hpp"
#include "boost/date_time/posix_time/posix_time.hpp"
#include "boost/filesystem.hpp"





#include "Evolvix_Headers/Types.hpp"
#include "Evolvix_Headers/Record.hpp"


////////////////////////////////////////////////////////////////////////////////
//
//  Logging in Evolvix Cpp Code requires 
//
//          #include <Evolvix_Headers/Logger.hpp>
//
//  as include file on top of any header file of Evolvix code using the 
//  EvolvixBoostLogger (written by Kurt Ehlert 2015 using Boost). This file defines
//  the macros we use. For sending a message to the EvolvixBoostLogger (stout + File),
//  add this to your code, choosing an appropriate SEVERITY_MACRO: 
//  
//  Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, 
//       DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, 
//       WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE 
//              
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
//
//  These macros do not evaluate the insertion operators unless
//  the message will actually be recorded, so you do not have to
//  worry about unrecorded messages slowing down the code.
//  (List of SEVERITY_MACROs was expanded by Lion 2017-07-27-29 with input from Cecilia)
//
////////////////////////////////////////////////////////////////////////////////


///  @brief     Use this macro for logging.
///  @details   Use it like this: ELOG(Severity) << "My message"
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.
#define ELOG(Sev) if(Evolvix::Logger::Accepting_Sink_Exists(Sev)) \
                        *Evolvix::Logger::Create_Record(Sev)





// Definition of Severity scale for messaging to User to help debugging.
// ----------------------------------------------------------------------
// 
// Lion 2017-07-29 (with input from Cecilia)
// 
// Decision: lets go with "Severity" over Verbosity for now, 
// as we focus on problems vs mere updates.
// 

///  @brief     Use these macros for reporting the severity level of messages 
///             about potential problems. They come in the following triples:
///              - All      will report all messages in this severity type
///              - Mid      will report a "reasonable" mid/median compromise
///              - Key      will only report key messages of this severity type
///              - None     will report NO problems of this severity type
///             
///             The progression of severity types ranges in increasing order:
///              - State    any information on state or state change of potential interest
///              - Debug    any debug condition checked ... of potential interest
///              - Miles    any progress milestone that users would usually want reported (default)
///              - Warn     any warning of possibly getting away from smooth operations
///              - Error    any problems in increasing difficulty and seriousness
///             
///             The list below is sorted in order of 
///                 increasing severity   (= more important messages)
///                 decreasing verbosity  (= less messages)
///             
#define SEVERITY_ALL            Evolvix::Severity::SeverityAll
#define STATE_ALL               Evolvix::Severity::StateAll
#define STATE_MID               Evolvix::Severity::StateMid
#define STATE_KEY               Evolvix::Severity::StateKey
#define DEBUG_ALL               Evolvix::Severity::DebugAll
#define DEBUG_MID               Evolvix::Severity::DebugMid
            #define DEBUG                               Evolvix::Severity::Debug
#define DEBUG_KEY               Evolvix::Severity::DebugKey
#define MILESTONE_ALL           Evolvix::Severity::MilesAll
#define MILESTONE_MID           Evolvix::Severity::MilesMid
            #define INFO                                Evolvix::Severity::Info
#define MILESTONE_KEY           Evolvix::Severity::MilesKey
#define WARNING_ALL             Evolvix::Severity::WarnAll   
#define WARNING_MID             Evolvix::Severity::WarnMid   
            #define WARNING                             Evolvix::Severity::Warning
#define WARNING_KEY             Evolvix::Severity::WarnKey
#define ERROR_EASY              Evolvix::Severity::ErrorEasy
#define ERROR_BY_USER           Evolvix::Severity::ErrorByUser 
            #define CRITICAL                               Evolvix::Severity::Critical 
            #define CRITICALBAD                            Evolvix::Severity::CriticalBad 
#define ERROR_BY_CODER          Evolvix::Severity::ErrorByCoder 
#define ERROR_JAMMEDJOB         Evolvix::Severity::ErrorJammedJob
#define ERROR_IN_SCIENCE        Evolvix::Severity::ErrorInScience
#define ERROR_CATASTROPHE       Evolvix::Severity::ErrorCatastrophe 
#define SEVERITY_NONE           Evolvix::Severity::SeverityNone


// Above inserted are the old Messages from Kurt's code 
// (Keep for now to avoid having to re-write everything; see also file "Record.hpp"):
// Hack to be removed once list is consolidated; to meet older code using only these codes:
//             #define DEBUG               Evolvix::Severity::Debug
//             #define INFO                Evolvix::Severity::Info
//             #define WARNING             Evolvix::Severity::Warning
//             #define CRITICAL            Evolvix::Severity::Critical    

//Maybe not needed:
//             #define ERROR               Evolvix::Severity::Error 
            


// namespace defs for logging library:
namespace Sinks    = boost::log::sinks;
namespace Logging  = boost::log;
namespace Expr     = boost::log::expressions;
namespace Keywords = boost::log::keywords;


namespace Evolvix {
////////////////////////////////////////////////////////////////////////////////
///  @brief   ￼Use the macros and static methods of this class for logging in Evolvix.  ￼
////////////////////////////////////////////////////////////////////////////////
    class Logger {
    public:
        Logging::sources::severity_logger<Severity> Sev_Logger;

        typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_t;

        boost::shared_ptr<Sink_t> Sink_stdout_ptr;

        boost::shared_ptr<Sink_t> Sink_File_ptr;

        Logger();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     <#ToDo_brief_description#>
        ///  @details   <#ToDo_detailed_description#>
        ///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
        ///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
        ///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
        ///  @sa        <#ToDo_see_also_name#>
        ///
        void Set_To_Default_Logging();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     <#ToDo_brief_description#>
        ///  @details   <#ToDo_detailed_description#>
        ///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
        ///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
        ///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
        ///  @sa        <#ToDo_see_also_name#>
        ///
        void Set_To_Debug_Logging();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     <#ToDo_brief_description#>
        ///  @details   <#ToDo_detailed_description#>
        ///  @param     <#ToDo_input_parameter#> <#ToDo_comments#>
        ///  @return    <#ToDo_return_parameter#> <#ToDo_comments#>
        ///  @exception <#ToDo_exception_name#> <#ToDo_comments#>
        ///  @sa        <#ToDo_see_also_name#>
        ///
        static bool Accepting_Sink_Exists(const Severity& Sev_rpar);

        static std::unique_ptr<Record> Create_Record(const Severity& Sev_rpar);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the logging filter to debug.
        ///  @details   All logging messages are recorded.
        ///
        static void Log_With_Debug_Settings();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the logging filter to its normal behavior.
        ///  @details   Warning and error messages are displayed in the terminal.
        ///             Info, warning, and error messages are printed to the log file.
        ///
        static void Log_With_Default_Settings();

    private:
        static std::unique_ptr<Logger> Instance_ptr;

        void Initialize_stdout_Sink();

        void Initialize_File_Sink();
    };
}
#endif
