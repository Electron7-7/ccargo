#include "filesystem.hpp"
#include "logger.hpp"

#include "filesystem.cpp"   // TODO: remove when using ccargo to compile the project
#include "logger.cpp"       // TODO: remove when using ccargo to compile the project

#define FS std::filesystem

constinit const char* CCARGO_TOML{"CCargo.toml"};

int main(int argc, char** argv)
{
    Logger::log("<CCARGO STARTED>");
	auto file{FileSystem::try_find_file_in_dir(CCARGO_TOML)};
    Logger::log("<CCARGO STOPPED>");
}