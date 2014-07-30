#include <mlmc/evolvix_server.hpp>

using namespace evolvix;

int main() {
	#ifdef DEBUG
		Logger::Enable_Debug_Logging();
	#endif
	EvolvixServer myServer;
	myServer.Start();
}
