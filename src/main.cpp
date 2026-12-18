#include "filesystem.hpp"
#include "logger.hpp"

#include "logger.cpp" // TODO: remove when usign ccargo to compoile the project

#define FS std::filesystem

constinit const char* CCARGO_TOML{"CCargo.toml"};

int main(int argc, char** argv)
{
    Logger::log("CCargo Started");
	auto ret{FileSystem::try_find_file(CCARGO_TOML)};
    Logger::log("CCargo Stopped");
}