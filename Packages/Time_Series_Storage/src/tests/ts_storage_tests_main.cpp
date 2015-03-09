#include <gtest/gtest.h>

#ifdef _WIN32
	#include <Windows.h>
#else
    #include <signal.h>
    #include <fcntl.h>
#endif

class TestEnvironment : public ::testing::Environment {
public:
	TestEnvironment(const std::string& redisServerPath)
		: redisServerPath(redisServerPath) {}

	virtual ~TestEnvironment() {};

	virtual void SetUp() {
		#ifdef _WIN32
            std::stringstream cmd;
            cmd << "cmd.exe /c " << redisServerPath << " --port 6379 > redis_server.log";
			STARTUPINFO startupInfo = {sizeof(startupInfo)};
			if (!CreateProcess(NULL, const_cast<char *>(cmd.str().c_str()), NULL,
				NULL, false, 0, NULL, NULL, &startupInfo, &redisServerInfo))
			{
				FAIL() << "Could not spawn the redis-server process.";
			};
		#else
            pid = vfork();
            if(pid == 0) {
                //redirect stdout and stderr to the log file
                int fd = open("redis_server.log", O_RDWR | O_CREAT, 666);
                dup2(fd, 1);
                dup2(fd, 2);
                close(fd);
                int err = execl(redisServerPath.c_str(),
                                "redis-server",
                                "--unixsocket /tmp/redis.sock",
                                nullptr);
                if(err) {
                    FAIL() << "Could not exec the redis-server.";
                }
            } else if(pid < 0) {
              FAIL() << "Could not spawn the redis-server process.";
            }
        #endif
	}

	virtual void TearDown() {
		#ifdef _WIN32
			std::stringstream cmd;
			cmd << "TASKKILL /pid " << redisServerInfo.dwProcessId << " /T /F > NUL";
			if (system(cmd.str().c_str())) {
				FAIL() << "Could not kill the redis-server process.";
			}
		#else
            kill(pid, SIGTERM);
        #endif
	}

private:
	const std::string redisServerPath;

	#ifdef _WIN32
		PROCESS_INFORMATION redisServerInfo;
	#endif
    
    pid_t pid;
};

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    assert(argc == 2);
	TestEnvironment* env = new TestEnvironment(argv[1]);
	::testing::AddGlobalTestEnvironment(env);
	return RUN_ALL_TESTS();
}
