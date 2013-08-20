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

#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/utility/empty_deleter.hpp>
#include <boost/log/attributes.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>

#include <Evolvix_Headers/Types.hpp>

///  @brief     Use this macros for logging. The first parameter is severity,
///             and the second parameter is the message.
#define ELOG(Sev, Msg) (Evolvix::Logger::Log((Sev), (Msg)))

///  @brief     Use these macros for reporting the severity level of messages.
#define ERROR   Evolvix::Severity::Error
#define WARNING Evolvix::Severity::Warning
#define INFO    Evolvix::Severity::Info
#define DEBUG   Evolvix::Severity::Debug

namespace Sinks   = boost::log::sinks;
namespace Logging = boost::log;
namespace Expr    = boost::log::expressions;

namespace Evolvix {
    ///  @brief     Defines the possibly severity levels for all logging message.
    enum Severity {
        Debug,
        Info,
        Warning,
        Error
    };
    
    ///  @brief     Used by the Logger to create the records.   
    std::ostream& operator<<(std::ostream& Stream_rpar, const Severity& Sev_rpar) {
        static const char* Sev_Strings[] =
        {
            "Debug",
            "Info",
            "Warning",
            "Error"
        };
        
        assert(static_cast<std::size_t>(Sev_rpar) <
               sizeof(Sev_Strings) / sizeof(*Sev_Strings));
        
        Stream_rpar << Sev_Strings[Sev_rpar];
        return Stream_rpar;
    }
    
////////////////////////////////////////////////////////////////////////////////
///  @brief   ￼Use the static methods of this class for logging in Evolvix.  ￼
////////////////////////////////////////////////////////////////////////////////
    class Logger {
    public:
        Logging::sources::severity_logger<Severity> Sev_Logger;
        
        typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_stdout_t;
        boost::shared_ptr<Sink_stdout_t> Sink_stdout_ptr;
        
        typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_File_t;
        boost::shared_ptr<Sink_File_t> Sink_File_ptr;

        Logger() {
            Logging::add_common_attributes();
            Initialize_stdout_Sink();
            Initialize_File_Sink();
            Set_To_Default_Logging();
        }
        
        void Set_To_Default_Logging() {
            Logging::core::get()->set_filter
            (
             Logging::expressions::attr<Severity>("Severity") >= Info
            );
            
            Sink_stdout_ptr->set_filter
            (
                Expr::attr<Severity>("Severity") >= Warning
            );
        }
        
        void Set_To_Debug_Logging() {
            Logging::core::get()->set_filter
            (
                Logging::expressions::attr<Severity>("Severity") >= Debug
            );
            
            Sink_stdout_ptr->set_filter
            (
                Expr::attr<Severity>("Severity") >= Debug
            );
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     ￼
        ///  @details   ￼
        ///  @param     ￼ ￼
        ///  @param   ￼ ￼       ￼
        ///
        static void Log(const Severity& Severity_rpar,
                        const std::string& Message_rpar) {
            BOOST_LOG_SEV(Instance_ptr->Sev_Logger, Severity_rpar) << Message_rpar;
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the logging filter to debug.
        ///  @details   All logging messages are recorded.
        ///
        static void Log_With_Debug_Settings() {
            Instance_ptr->Set_To_Debug_Logging();
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Sets the logging filter to its normal behavior.
        ///  @details   Warning and error messages are displayed in the terminal.
        ///             Info, warning, and error messages are printed to the log file.
        ///
        static void Log_With_Default_Settings() {
            Instance_ptr->Set_To_Default_Logging();
        }

    private:
        static std::unique_ptr<Logger> Instance_ptr;
        
        void Initialize_stdout_Sink() {
            Logging::formatter Fmt = Expr::stream
                << std::setw(8) << Expr::attr<Severity>("Severity") << "|\t"
                << Expr::smessage;
            
            boost::shared_ptr<Sinks::text_ostream_backend> Backend_ptr =
                boost::make_shared<Sinks::text_ostream_backend>();
            
            boost::shared_ptr<std::ostream> ostream_ptr
            (
                &std::clog,
                Logging::empty_deleter()
            );
            
            Backend_ptr->add_stream(ostream_ptr);
            Backend_ptr->auto_flush(true);
        
            Sink_stdout_ptr = boost::make_shared<Sink_stdout_t>(Backend_ptr);
            Sink_stdout_ptr->set_formatter(Fmt);
            Logging::core::get()->add_sink(Sink_stdout_ptr);
        }
        
        void Initialize_File_Sink() {
            auto Fmt = Expr::stream
                << std::setw(6) << Expr::attr<uint32>("LineID") << " "
                << "|" << std::setw(8) << Expr::attr<Severity>("Severity") << "|\t"
                << Expr::attr<boost::posix_time::ptime>("TimeStamp") << "  |\t"
                << Expr::smessage;

            Sink_File_ptr = boost::make_shared<Sink_File_t>();
            
            typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_t;
            boost::shared_ptr<Sink_t> Sink_ptr = boost::make_shared<Sink_t>();

            Sink_File_ptr->locked_backend()->add_stream
            (
                boost::make_shared< std::ofstream >("Evolvix_Log.log")
            );
            
            Sink_File_ptr->set_formatter(Fmt);
            Logging::core::get()->add_sink(Sink_File_ptr);
        }
    };
        std::unique_ptr<Logger> Logger::Instance_ptr(new Logger);
}
#endif
