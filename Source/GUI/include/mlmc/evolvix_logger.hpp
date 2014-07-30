#ifndef LOGGER_H
#define LOGGER_H

#include <memory>
#include <fstream>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-register"

#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/logger.hpp>
#include <boost/log/attributes.hpp>
#include <boost/log/expressions/formatters.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/utility/empty_deleter.hpp>

#pragma clang diagnostic pop

namespace Logging = boost::log;
namespace Sinks = boost::log::sinks;
namespace Expr = boost::log::expressions;
namespace Keywords = boost::log::keywords;
namespace Attrs = boost::log::attributes;

#define LOG(Sev) BOOST_LOG_SEV(evolvix::Logger::Logger_Instance.Sev_Logger, Sev)
#define NOTIFY_USER BOOST_LOG(evolvix::Logger::Logger_Instance.Usr_Comm_Logger)

#define CRITICAL evolvix::Severity::Critical
#define WARNING evolvix::Severity::Warning
#define INFO evolvix::Severity::Info
#define DEBUGGING evolvix::Severity::Debug

BOOST_LOG_ATTRIBUTE_KEYWORD(Notify_User_Attr, "Notify_User", bool)

namespace evolvix {
enum Severity {
    Invalid_Sev,
    Debug,
    Info,
    Warning,
    Critical,
};

inline std::ostream& operator<<(std::ostream& Stream, const Severity Sev) {
    static const char* Sev_Str[] =
    {
        "Invalid_Sev",
        "Debug",
        "Info",
        "Warning",
        "Critical",
    };
    
    assert(Sev > Invalid_Sev);
    Stream << Sev_Str[Sev];
    return Stream;
}
    
class Logger {
public:
    static Logger Logger_Instance;
    
    Logging::sources::severity_logger<evolvix::Severity> Sev_Logger;
    
    Logging::sources::logger Usr_Comm_Logger;

    ~Logger();

    static void Enable_Default_Logging();

    static void Enable_Debug_Logging();
    
    static void Add_Stream_stdout_Testing(const boost::shared_ptr<std::stringstream> Stream_ptr);
    
    static void Add_Stream_Log_File_Testing(const boost::shared_ptr<std::stringstream> Stream_ptr);

private:
    typedef Sinks::synchronous_sink<Sinks::text_ostream_backend> Sink_t;

    boost::shared_ptr<Sink_t> Sink_stdout_ptr;

    boost::shared_ptr<Sink_t> Sink_File_ptr;
    
    boost::shared_ptr<std::stringstream> Test_Stream_ptr;

    Logger();
    
    void Initialize_Usr_Comm_Logger();

    void Initialize_stdout_Sink();

    void Initialize_File_Sink();
    
    void Enable_Default_Logging_Member_Func();
};
}
#endif //LOGGER_H
