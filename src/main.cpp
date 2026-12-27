#include "filesystem.cpp"   // TODO: remove when using ccargo to compile the project
#include "logger.cpp"       // TODO: remove when using ccargo to compile the project
#include "builder.cpp"      // TODO: remove when using ccargo to compile the project

int main(int argc, char** argv)
{
    Logger::log("<CCARGO STARTED>");

    Logger::log_status(CCargo::try_parse_config());

    Logger::log("<CCARGO STOPPED>");
}
