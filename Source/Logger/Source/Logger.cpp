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

E::Logger::Logger() {
    Logging::add_common_attributes();
    Initialize_stdout_Sink();
    Initialize_File_Sink();
    
    //  (Lion 2017-07)  currently better every error will also be recorded in case of crashes Matters less for production runs far away...
    Set_To_Debug_Logging() ; /// WAS this ===>    Set_To_Default_Logging();    ////////<<<<< Reporting Level chosen here in constructor!
}

void E::Logger::Set_To_Default_Logging() {
    Logging::core::get()->set_filter
    (
        Logging::expressions::attr<Severity>("Severity") >= Info  // MaxAll was Debug  >= Info
    );

    Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= Warning  // MaxAll was Debug >= Warning
    );

    // when auto_flush is on, performance is degraded   BUT every error will also be recorded in case of crashes Matters less for production runs far away...
     Sink_File_ptr->locked_backend()->auto_flush(false);
    
    // currently mysterious errors are more costly than the slight performance reductions 
    // Sink_File_ptr->locked_backend()->auto_flush(true);
}

void E::Logger::Set_To_Debug_Logging() {
    Logging::core::get()->set_filter
    (
        Logging::expressions::attr<Severity>("Severity") >= SeverityAll  // was Debug 
    );

    Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= SeverityAll  // was Debug 
    );

    // when auto_flush is on, performance is degraded
    // currently mysterious errors are more costly than the slight performance reductions
    Sink_File_ptr->locked_backend()->auto_flush(true);   
}

bool E::Logger::Accepting_Sink_Exists(const Severity& Sev_rpar) {
    Logging::record rec =
        Instance_ptr->Sev_Logger.open_record
        (
            Logging::keywords::severity = Sev_rpar
        );

    if(rec) return true;
    return false;
}

std::unique_ptr<E::Record> E::Logger::Create_Record(const Severity& Sev_rpar) {
    return std::unique_ptr<Record>(new Record(Sev_rpar));
}

            void E::Logger::Log_With_Debug_Settings() {
                Instance_ptr->Set_To_Debug_Logging();
            }

            void E::Logger::Log_With_Default_Settings() {
                Instance_ptr->Set_To_Default_Logging();
            }

void E::Logger::Initialize_stdout_Sink() {
    Logging::formatter Fmt = Expr::stream
    << std::setw(8) << Expr::attr<Severity>("Severity") << " | "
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

    Sink_stdout_ptr = boost::make_shared<Sink_t>(Backend_ptr);
    Sink_stdout_ptr->set_formatter(Fmt);
    Logging::core::get()->add_sink(Sink_stdout_ptr);
}

void E::Logger::Initialize_File_Sink() {
    Sink_File_ptr = boost::make_shared<Sink_t>();
    
    // Bug 1 : opening the file in a way that overwrites existing logs (=> confusing picture of activity...)
    //         See also https://stackoverflow.com/questions/34607462/how-to-set-open-mode-for-a-boost-sink-non-global-to-append
    //
    // ====>   MUST APPEND Error Logs in Evolvix,  need this sink for output to file :
    // 
    //          sink->locked_backend()->add_stream(boost::make_shared<std::ofstream>(
    //                  mLoggerConfig.getFileName().c_str(), std::ios::out | std::ios::app));    
    //                      was previously (BUG!): Sink_File_ptr->locked_backend()->add_stream(
    //                      boost::make_shared<std::ofstream>("../Log/Evolvix_BoostLogger.txt"));
    // 
    // Bug 2:   There was no folder in place ==> nothing gets recorded! ===> auto-create folder, but only if necessary
    //          https://stackoverflow.com/questions/45196838/how-to-create-a-new-folder-using-boost-when-a-folder-with-the-same-name-already
    //
    
    std::cout << "BoostLogger expects to write/append to ../Log/Evolvix_BoostLogger.txt as reached from current_path:  " << boost::filesystem::current_path().string() << "" << std::endl;
    
    // creates only one folder ==> error if the others do not exist 
    // boost::filesystem::create_directory("./Results/Most_Recent/Log/");
    
    // creates  several folders
    // boost::filesystem::create_directories("./Results/Most_Recent/Log/");
    // This next call goes with the previous location (but this is in Raw_Time_Series folder... ==> see change below by Lion 2017-07
    // Sink_File_ptr->locked_backend()->add_stream(boost::make_shared<std::ofstream>(
    //     "./Results/Most_Recent/Log/Evolvix_BoostLogger.txt", std::ios::out | std::ios::app ));

    
     Sink_File_ptr->locked_backend()->add_stream(boost::make_shared<std::ofstream>(
         "../Log/Evolvix_BoostLogger.txt", std::ios::out | std::ios::app ));
    
    
    Sink_File_ptr->set_formatter
    (
         Expr::stream 
            << std::setw(4) << Expr::attr<uint32>("LineID") << " | "    
            << std::setw(8) << Expr::attr<Severity>("Severity") << " | "
            << Expr::attr<boost::posix_time::ptime>("TimeStamp") << " |>  "
            << Expr::smessage
    );
    Logging::core::get()->add_sink(Sink_File_ptr);
}



