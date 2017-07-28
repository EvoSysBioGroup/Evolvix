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
//  the macros we use. For sending a message to the Logger (stout + File),
//  add this to your code, choosing an appropriate SeverityMacro:
//              
//      ELOG(Severity) << "Severity Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:=  one of MAXALL, DEBUGMAX, DEBUG, DEBUGMIN, INFOMAX, INFO, INFOMIN, WARNMAX, WARNING, WARNMIN, ERRORTRIVIAL, ERRORCOMPUTE, ERRORSCIENCE, CRITICALBAD, CATASTROPHE, MINALL 
//
//  The macro does not evaluate the insertion operators unless
//  the message will actually be recorded, so you do not have to
//  worry about unrecorded messages slowing down the code.
//  (List of SeverityMacros was expanded by Lion 2017-07-27)
//
////////////////////////////////////////////////////////////////////////////////



///  @brief     Use this macro for logging.
///  @details   Use it like this: ELOG(Severity) << "My message"
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.
#define ELOG(Sev) if(Evolvix::Logger::Accepting_Sink_Exists(Sev)) \
                        *Evolvix::Logger::Create_Record(Sev)


///  @brief     Use these macros for reporting the severity level of messages.
#define MAXALL              Evolvix::Severity::MaxAll
#define DEBUGMAX            Evolvix::Severity::DebugMax
#define DEBUG               Evolvix::Severity::Debug
#define DEBUGMIN            Evolvix::Severity::DebugMin
#define INFOMAX             Evolvix::Severity::InfoMax
#define INFO                Evolvix::Severity::Info
#define INFOMIN             Evolvix::Severity::InfoMin
#define WARNMAX             Evolvix::Severity::WarnMax
#define WARNING             Evolvix::Severity::Warning
#define WARNMIN             Evolvix::Severity::WarnMin
#define ERRORTRIVIAL        Evolvix::Severity::ErrorTrivial
#define ERRORCOMPUTE        Evolvix::Severity::ErrorCompute
#define ERRORSCIENCE        Evolvix::Severity::ErrorScience
#define CRITICALBAD         Evolvix::Severity::CriticalBad      // ErrorCritical
#define CRITICAL            Evolvix::Severity::CriticalBad      // Hack to be removed once list is consolidated; to meet older code using only critical...
#define CATASTROPHE         Evolvix::Severity::Catastrophe      // CatastropheBad
#define MINALL              Evolvix::Severity::MinAll

// Lion, 2017-07-27 + 2:42am : All my bugs are my enemies. Let's kill them all!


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
