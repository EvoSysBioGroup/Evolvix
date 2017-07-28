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

#include <boost/log/core.hpp>
#include <boost/log/trivial.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/utility/empty_deleter.hpp>

#include <boost/chrono.hpp>

#ifdef _WIN32
#include <windows.h>
#endif


//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG(Severity) << "Severity Log Call_from_FunctionNameID: Logged_Message_saying"; // Severity::=  DEBUG or INFO or WARNING or ERROR or CRITICAL 
//  with these Severity level-macro's for messages: 
//      DEBUG or INFO or WARNING or ERROR or CRITICAL 
//
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.





///  @brief     Use these macros for reporting the severity level of messages.
#define CRITICAL    Evolvix::Logger::Severity::Critical
#define ERROR       Evolvix::Logger::Severity::Error
#define WARNING     Evolvix::Logger::Severity::Warning
#define INFO        Evolvix::Logger::Severity::Info
#define DEBUG       Evolvix::Logger::Severity::Debug

namespace Sinks = boost::log::sinks;
namespace Logging = boost::log;

namespace Evolvix {
    
////////////////////////////////////////////////////////////////////////////////
///  @brief   ￼Use the static methods of this class for logging in Evolvix.  ￼
////////////////////////////////////////////////////////////////////////////////
class Logger {
public:
    ///  @brief     Defines the possibly severity levels for all logging message.
    enum Severity {
        Debug,
        Info,
        Warning,
        Error
    };

    Logger() {
        Initialize_stdout_Sink();
        Initialize_LogFile_Sink();
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     ￼
    ///  @details   ￼
    ///  @param     ￼ ￼
    ///  @param   ￼ ￼       ￼
    ///
    static void Log(const Severity& Severity_rpar,
                    const std::string& Message_rpar) {
        if(!Instance_ptr) {
            Instance_ptr = std::unique_ptr<Logger>(new Logger);
            Set_To_Normal_Logging();
        }
        BOOST_LOG_SEV(Sev_Logger, Severity_rpar) << Message_rpar;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Sets the severity of the logging filter.
    ///  @param     Severity that messages must match or exceed.
    ///
    static void Set_To_Debug_Logging() {
        boost::log::core::get()->reset_filter();
    }
    
    static void Set_To_Normal_Logging() {
        boost::log::core::get()->set_filter
        (
         boost::log::expressions::attr<Severity>("Severity") >= INFO
        );
    }

private:
    static std::unique_ptr<Logger> Instance_ptr;
    static boost::log::sources::severity_logger<Severity> Sev_Logger;
    
    void Initialize_stdout_Sink() {
        boost::shared_ptr<Sinks::text_ostream_backend> Backend =
        boost::make_shared<Sinks::text_ostream_backend>();
        
        boost::shared_ptr<std::ostream> ostream_ptr(&std::clog, Logging::empty_deleter());
        Backend->add_stream(ostream_ptr);
        Backend->auto_flush(true);
        
        typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_t;
        Logging::core::get()->add_sink(boost::make_shared<Sink_t>(Backend));
    }
    
    void Initialize_LogFile_Sink() {
        Logging::add_file_log("myLog.log");
        Logging::core::get()->set_filter
        (
         Logging::trivial::severity >= Logging::trivial::info
        );
    }
};
    std::unique_ptr<Logger> Logger::Instance_ptr = nullptr;
    boost::log::sources::severity_logger<Logger::Severity> Logger::Sev_Logger;
}
#endif
