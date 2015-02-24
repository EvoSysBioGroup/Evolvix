#include <time_series_storage/evolvix_logger.hpp>

evolvix::Logger evolvix::Logger::Logger_Instance;

evolvix::Logger::Logger() {
    Logging::add_common_attributes();
    Initialize_Usr_Comm_Logger();
    Initialize_stdout_Sink();
    Initialize_File_Sink();
    Enable_Default_Logging_Member_Func();
}

evolvix::Logger::~Logger() {}

void evolvix::Logger::Enable_Default_Logging() {
    Logger_Instance.Enable_Default_Logging_Member_Func();
}

void evolvix::Logger::Enable_Default_Logging_Member_Func() {
    Logging::core::get()->set_filter
    (
        Expr::attr<Severity>("Severity") >= Info ||
        (Expr::has_attr(Notify_User_Attr) && Notify_User_Attr)
    );
    
    assert(Sink_stdout_ptr);
    Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= Warning ||
        (Expr::has_attr(Notify_User_Attr) && Notify_User_Attr)
    );
    
    //when auto_flush is on, performance is degraded
    assert(Sink_File_ptr);
    Sink_File_ptr->locked_backend()->auto_flush(false);
}

void evolvix::Logger::Enable_Debug_Logging() {
    Logging::core::get()->set_filter
    (
        Logging::expressions::attr<Severity>("Severity") >= Debug ||
        (Expr::has_attr(Notify_User_Attr) && Notify_User_Attr)
    );
    
    Logger_Instance.Sink_stdout_ptr->set_filter
    (
        Expr::attr<Severity>("Severity") >= Debug ||
        (Expr::has_attr(Notify_User_Attr) && Notify_User_Attr)
    );
    
    //when auto_flush is on, performance is degraded
    Logger_Instance.Sink_File_ptr->locked_backend()->auto_flush(true);
}

void evolvix::Logger::Add_Stream_stdout_Testing(const boost::shared_ptr<std::stringstream> Stream_ptr) {
    Logger_Instance.Sink_stdout_ptr->locked_backend()->add_stream(Stream_ptr);
}

void evolvix::Logger::Add_Stream_Log_File_Testing(const boost::shared_ptr<std::stringstream> Stream_ptr) {
    Logger_Instance.Sink_File_ptr->locked_backend()->add_stream(Stream_ptr);
}

void evolvix::Logger::Initialize_stdout_Sink() {
    boost::shared_ptr<Sinks::text_ostream_backend> Backend_ptr =
        boost::make_shared<Sinks::text_ostream_backend>();
    
    boost::shared_ptr<std::ostream> ostream_ptr
    (
        &std::clog,
        boost::empty_deleter()
    );
    
    Backend_ptr->add_stream(ostream_ptr);
    Backend_ptr->auto_flush(true);
    
    Sink_stdout_ptr = boost::make_shared<Sink_t>(Backend_ptr);
    
    Sink_stdout_ptr->set_formatter
    (
        Expr::stream
        << Expr::if_ (! Expr::has_attr<bool>("Notify_User"))
            [
                Expr::stream << std::setw(8)
                << Expr::attr<Severity>("Severity")
                << "|\t"
            ]
        << Expr::smessage
    );
    
    Logging::core::get()->add_sink(Sink_stdout_ptr);
}

void evolvix::Logger::Initialize_File_Sink() {
    Sink_File_ptr = boost::make_shared<Sink_t>();
    
    Sink_File_ptr->locked_backend()->add_stream
    (
        boost::make_shared<std::ofstream>("Log.txt")
    );
    
    Sink_File_ptr->set_formatter
    (
        Expr::stream
        << std::setw(6) << Expr::attr<uint32_t>("LineID") << "|\t"
        << Expr::if_ (! Expr::has_attr<bool>("Notify_User"))
            [
                Expr::stream << std::setw(11)
                << Expr::attr<Severity>("Severity")
                << "|\t"
            ]
            .else_
            [
                 Expr::stream << std::setw(11)
                 << "Notify_User"
                 << "|\t"
            ]
        << Expr::attr<boost::posix_time::ptime>("TimeStamp") << "  |\t"
        << Expr::smessage
    );
    
    Logging::core::get()->add_sink(Sink_File_ptr);
}

void evolvix::Logger::Initialize_Usr_Comm_Logger() {
    Usr_Comm_Logger.add_attribute("Notify_User", Attrs::constant<bool>(true));
}
