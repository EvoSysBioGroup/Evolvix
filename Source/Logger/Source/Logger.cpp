/// 
///  @file  Logger.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 8/19/13  Authors and contributors as listed in the corresponding 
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

#include <Evolvix_Headers/Logger.hpp>

namespace E = Evolvix;

std::unique_ptr<E::Logger> E::Logger::Instance_ptr(new E::Logger);

std::ostream& E::operator<<(std::ostream& Stream_rpar,
                            const E::Severity& Sev_rpar) {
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

E::Logger::Logger() {
    Logging::add_common_attributes();
    Initialize_stdout_Sink();
    Initialize_File_Sink();
    Set_To_Default_Logging();
}

void E::Logger::Set_To_Default_Logging() {
    Logging::core::get()->set_filter
    (
        Logging::expressions::attr<Severity>("Severity") >= Info
    );
    
    Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= Warning
    );
    
    //when auto_flush is on, performance is degraded
    Sink_File_ptr->locked_backend()->auto_flush(false);
}

void E::Logger::Set_To_Debug_Logging() {
    Logging::core::get()->set_filter
    (
        Logging::expressions::attr<Severity>("Severity") >= Debug
    );
    
    Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= Debug
    );
    
    Sink_File_ptr->locked_backend()->auto_flush(true);
}

void E::Logger::Log(const Severity& Severity_rpar,
                    const std::string& Message_rpar) {
    BOOST_LOG_SEV(Instance_ptr->Sev_Logger, Severity_rpar) << Message_rpar;
}

void E::Logger::Log_With_Debug_Settings() {
    Instance_ptr->Set_To_Debug_Logging();
}

void E::Logger::Log_With_Default_Settings() {
    Instance_ptr->Set_To_Default_Logging();
}

void E::Logger::Initialize_stdout_Sink() {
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

void E::Logger::Initialize_File_Sink() {
    Logging::formatter Fmt = Expr::stream
    << std::setw(6) << Expr::attr<uint32>("LineID") << " "
    << "|" << std::setw(8) << Expr::attr<Severity>("Severity") << "|\t"
    << Expr::attr<boost::posix_time::ptime>("TimeStamp") << "  |\t"
    << Expr::smessage;
    
    boost::shared_ptr<Sinks::text_file_backend> Backend_ptr =
        boost::make_shared<Sinks::text_file_backend>
        (
            Logging::keywords::file_name = "Evolvix_Log.txt"
        );
                                                        
    Sink_File_ptr = boost::make_shared<Sink_File_t>(Backend_ptr);
    Sink_File_ptr->set_formatter(Fmt);
    Logging::core::get()->add_sink(Sink_File_ptr);
}