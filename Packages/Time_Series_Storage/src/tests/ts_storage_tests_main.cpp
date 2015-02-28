#include <gtest/gtest.h>

#ifdef _WIN32
	#include <Windows.h>
#endif

class TestEnvironment : public ::testing::Environment {
public:
	TestEnvironment(const std::string& redisServerPath)
		: redisServerPath(redisServerPath) {}

	virtual ~TestEnvironment() {};

	virtual void SetUp() {
		std::stringstream cmd;
		cmd << "cmd.exe /c " << redisServerPath << " --port 6379 > redis_server.log";
		#ifdef _WIN32
			STARTUPINFO startupInfo = {sizeof(startupInfo)};
			if (!CreateProcess(NULL, const_cast<char *>(cmd.str().c_str()), NULL,
				NULL, false, 0, NULL, NULL, &startupInfo, &redisServerInfo))
			{
				FAIL() << "Could not spawn the redis-server process.";
			};
		#endif
	}

	virtual void TearDown() {
		#ifdef _WIN32
			std::stringstream cmd;
			cmd << "TASKKILL /pid " << redisServerInfo.dwProcessId << " /T /F > NUL";
			if (system(cmd.str().c_str())) {
				FAIL() << "Could not kill the redis-server process.";
			}
		#endif
	}

private:
	const std::string redisServerPath;

	#ifdef _WIN32
		PROCESS_INFORMATION redisServerInfo;
	#endif
};

int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	TestEnvironment* env = new TestEnvironment(argv[1]);
	::testing::AddGlobalTestEnvironment(env);
	return RUN_ALL_TESTS();
}