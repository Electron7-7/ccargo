#ifndef CCARGO_TIME_H
#define CCARGO_TIME_H

#include <string>
#include <chrono>

#define STEADY_NOW std::chrono::steady_clock::now()
#define SYSTEM_NOW std::chrono::system_clock::now()

namespace Runtime
{
    inline const std::chrono::time_point cProgramStartSteady = std::chrono::steady_clock::now();
    inline const std::chrono::time_point cProgramStartSystem = std::chrono::system_clock::now();
    inline constexpr const char* cTimeFormat = "{:%X}";
    inline constexpr const char* cDateFormat = "{:%F}";

    inline double Start()
    { return std::chrono::duration<double>(cProgramStartSteady.time_since_epoch()).count(); }

    inline double Current()
    { return std::chrono::duration<double>(STEADY_NOW.time_since_epoch()).count(); }

    inline double Elapsed()
    { return (Current() - Start()); }

    inline std::string CurrentDateFormatted()
    { return std::format(cDateFormat, std::chrono::current_zone()->to_local(SYSTEM_NOW)); }

    inline std::string StartFormatted()
    { return std::format(cTimeFormat, std::chrono::current_zone()->to_local(cProgramStartSystem)); }

    inline std::string CurrentFormatted()
    { return std::format(cTimeFormat, std::chrono::current_zone()->to_local(SYSTEM_NOW)); }
}

#undef STEADY_NOW
#undef SYSTEM_NOW

#endif // CCARGO_TIME_H
