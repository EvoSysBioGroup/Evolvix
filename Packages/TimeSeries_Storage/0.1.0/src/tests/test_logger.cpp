#include <sstream>
#include <regex>
#include <gtest/gtest.h>
#include <time_series_storage/evolvix_logger.hpp>


using namespace evolvix;

class LoggerTests : public ::testing::Test {
protected:
    typedef boost::shared_ptr<std::stringstream> Stream_ptr_t;
    
    LoggerTests(std::string message)
        : message_Regex(message),
          stdout_Stream_ptr(new std::stringstream),
          Log_File_Stream_ptr(new std::stringstream) {}
    
    ~LoggerTests() {
        Logger::Enable_Default_Logging();
    }
    
    virtual void SetUp() {
        Logger::Add_Stream_stdout_Testing(stdout_Stream_ptr);
        Logger::Add_Stream_Log_File_Testing(Log_File_Stream_ptr);
    }
    
    bool Check_For_message(Stream_ptr_t Stream_ptr) const {
        if(std::regex_search(Stream_ptr->str(), message_Regex)) {
            return true;
        }
        return false;
    }
    
    std::regex message_Regex;
    Stream_ptr_t stdout_Stream_ptr;
    Stream_ptr_t Log_File_Stream_ptr;
};

class LoggerCriticalTests : public LoggerTests {
protected:
    LoggerCriticalTests() : LoggerTests("critical message") {}
    
    virtual void SetUp() {
        LoggerTests::SetUp();
    }
};

class LoggerWarningTests : public LoggerTests {
protected:
    LoggerWarningTests() : LoggerTests("warning message") {}
    
    virtual void SetUp() {
        LoggerTests::SetUp();
    }
};

class LoggerInfoTests : public LoggerTests {
protected:
    LoggerInfoTests() : LoggerTests("info message") {}
    
    virtual void SetUp() {
        LoggerTests::SetUp();
    }
};

class LoggerDebugTests : public LoggerTests {
protected:
    LoggerDebugTests() : LoggerTests("debug message") {}
    
    virtual void SetUp() {
        LoggerTests::SetUp();
    }
};

class LoggerNotifyUserTests : public LoggerTests {
protected:
    LoggerNotifyUserTests() : LoggerTests("invalid regex") {}
    
    virtual void SetUp() {
        LoggerTests::SetUp();
    }
};

///////////// CRITICAL TESTS /////////////

TEST_F(LoggerCriticalTests, DISABLED_DefaultLoggingBeforeEnable) {
    LOG(CRITICAL) << "critical message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerCriticalTests, DISABLED_DefaultLoggingAfterEnable) {
    Logger::Enable_Default_Logging();
    LOG(CRITICAL) << "critical message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerCriticalTests, DISABLED_DebuggingLogging) {
    Logger::Enable_Debug_Logging();
    LOG(CRITICAL) << "critical message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerCriticalTests, DISABLED_DebuggingThenDefaultLogging) {
    Logger::Enable_Debug_Logging();
    Logger::Enable_Default_Logging();
    LOG(CRITICAL) << "critical message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

///////////// WARNING TESTS /////////////

TEST_F(LoggerWarningTests, DISABLED_DefaultLoggingBeforeEnable) {
    LOG(WARNING) << "warning message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerWarningTests, DISABLED_DefaultLoggingAfterEnable) {
    Logger::Enable_Default_Logging();
    LOG(WARNING) << "warning message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerWarningTests, DISABLED_DebuggingLogging) {
    Logger::Enable_Debug_Logging();
    LOG(WARNING) << "warning message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerWarningTests, DISABLED_DebuggingThenDefaultLogging) {
    Logger::Enable_Debug_Logging();
    Logger::Enable_Default_Logging();
    LOG(WARNING) << "warning message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

///////////// INFO TESTS /////////////

TEST_F(LoggerInfoTests, DISABLED_DefaultLoggingBeforeEnable) {
    LOG(INFO) << "info message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerInfoTests, DISABLED_DefaultLoggingAfterEnable) {
    Logger::Enable_Default_Logging();
    LOG(INFO) << "info message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerInfoTests, DISABLED_DebuggingLogging) {
    Logger::Enable_Debug_Logging();
    LOG(INFO) << "info message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerInfoTests, DISABLED_DebuggingThenDefaultLogging) {
    Logger::Enable_Debug_Logging();
    Logger::Enable_Default_Logging();
    LOG(INFO) << "info message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

///////////// DEBUGGING TESTS /////////////

TEST_F(LoggerDebugTests, DISABLED_DefaultLoggingBeforeEnable) {
    LOG(DEBUGGING) << "debug message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_FALSE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerDebugTests, DISABLED_DefaultLoggingAfterEnable) {
    Logger::Enable_Default_Logging();
    LOG(DEBUGGING) << "debug message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_FALSE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerDebugTests, DISABLED_DebuggingLogging) {
    Logger::Enable_Debug_Logging();
    LOG(DEBUGGING) << "debug message";
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerDebugTests, DISABLED_DebuggingThenDefaultLogging) {
    Logger::Enable_Debug_Logging();
    Logger::Enable_Default_Logging();
    LOG(DEBUGGING) << "debug message";
    EXPECT_FALSE(Check_For_message(stdout_Stream_ptr));
    EXPECT_FALSE(Check_For_message(Log_File_Stream_ptr));
}

///////////// NOTIFY_USER TESTS /////////////

TEST_F(LoggerNotifyUserTests, DISABLED_DefaultLoggingBeforeEnable) {
    NOTIFY_USER << "notify user message";
    
    message_Regex = std::regex("^notify user message");
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    
    message_Regex = std::regex("|\tnotify user message");
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerNotifyUserTests, DISABLED_DefaultLoggingAfterEnable) {
    Logger::Enable_Default_Logging();
    NOTIFY_USER << "notify user message";
    
    message_Regex = std::regex("^notify user message");
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    
    message_Regex = std::regex("|\tnotify user message");
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerNotifyUserTests, DISABLED_DebuggingLogging) {
    Logger::Enable_Debug_Logging();
    NOTIFY_USER << "notify user message";
    
    message_Regex = std::regex("^notify user message");
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    
    message_Regex = std::regex("|\tnotify user message");
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}

TEST_F(LoggerNotifyUserTests, DISABLED_DebuggingThenDefaultLogging) {
    Logger::Enable_Debug_Logging();
    NOTIFY_USER << "notify user message";
    
    message_Regex = std::regex("^notify user message");
    EXPECT_TRUE(Check_For_message(stdout_Stream_ptr));
    
    message_Regex = std::regex("|\tnotify user message");
    EXPECT_TRUE(Check_For_message(Log_File_Stream_ptr));
}
