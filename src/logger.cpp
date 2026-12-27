#include "logger.hpp"
#include "time.hpp"
#include "filesystem.hpp"
#include <print>

#ifdef CCARGO_DEBUG
#define DEBUG_LOG(LEVEL, MESSAGE, LOCATION_VAR, LOGFILE_VAR) log_raw(std::format("[{} {}] {} {}({}:{}) `{}`: {}", \
        Runtime::CurrentDateFormatted(), \
        Runtime::CurrentFormatted(), \
        labels[LEVEL], \
        LOCATION_VAR.file_name(), \
        LOCATION_VAR.column(), \
        LOCATION_VAR.line(), \
        LOCATION_VAR.function_name(), \
        MESSAGE), \
        LOGFILE_VAR)
#endif

static File logfile{};
static constinit const char* const labels[4]
{
    Logger::LABEL_DEBUG,
    Logger::LABEL_NOTIF,
    Logger::LABEL_WARNING,
    Logger::LABEL_ERROR,
};

std::string Logger::get_logfile_path()
{ return logfile.filepath().string(); }

Error Logger::try_set_logfile_path(const std::string& inPath) noexcept
{
    if(inPath.empty())
        { return ERR_INVALID_FILE; }
    auto _result{File::open_file(inPath, true)};
    if(_result.status() != OK)
        { return _result.status(); }
    logfile = _result;
    return OK;
}

void Logger::log_raw(const std::string& inMessage, bool inWriteToLogfile)
{
    std::println("{}", inMessage);
    if(not inWriteToLogfile)
        { return; }
    else if(not logfile.exists())
        { try_set_logfile_path(DEFAULT_LOGFILE_PATH); }
    if(logfile.append(inMessage + "\n") != OK)
    {
        log(std::format("Logfile '{}' failed to open!", logfile.filepath()), ERROR, false);
        try_set_logfile_path(DEFAULT_LOGFILE_PATH);
        return;
    }
}

#ifdef CCARGO_DEBUG
void Logger::log(const std::string& inMessage, LogLevel inLevel, bool inWriteToLogfile, const std::source_location inLocation)
{
    if((unsigned short)inLevel > 3)
    {
        log(std::format("Received invalid LogLevel value ({}) for log message '{}'. It will be changed to LogLevel::ERROR", (unsigned short)inLevel, inMessage));
        inLevel = ERROR;
    }
    if(inLevel == ERROR)
    {
        DEBUG_LOG(inLevel, inMessage, inLocation, inWriteToLogfile);
        return;
    }
    log_raw(std::format("[{} {}] {} {}",
        Runtime::CurrentDateFormatted(),
        Runtime::CurrentFormatted(),
        labels[inLevel],
        inMessage),
    inWriteToLogfile);
}
#else
void Logger::log(const std::string& inMessage, LogLevel inLevel, bool inWriteToLogfile)
{
    if((unsigned short)inLevel > 3)
    {
        log(std::format("Received invalid LogLevel value ({}) for log message '{}'. It will be changed to LogLevel::ERROR", (unsigned short)inLevel, inMessage));
        inLevel = ERROR;
    }
    log_raw(std::format("[{} {}] {} {}",
            Runtime::CurrentDateFormatted(),
            Runtime::CurrentFormatted(),
            labels[inLevel],
            inMessage),
        inWriteToLogfile);
}
#endif // CCARGO_DEBUG

#ifdef CCARGO_DEBUG
Error Logger::log_status(Error inStatus, bool inOnlyLogErrors, bool inWriteToLogfile, const std::source_location inLocation)
{
    if(inStatus != OK or not inOnlyLogErrors)
    {
        DEBUG_LOG((inStatus == OK) ? NOTIFICATION : ERROR, get_error_message(inStatus), inLocation, inWriteToLogfile);
    }
    return inStatus;
}
#else
Error Logger::log_status(Error inStatus, bool inOnlyLogErrors, bool inWriteToLogfile)
{
    if(inStatus != OK or not inOnlyLogErrors)
        { log(get_error_message(inStatus), (inStatus == OK) ? NOTIFICATION : ERROR, inWriteToLogfile); }
    return inStatus;
}
#endif // CCARGO_DEBUG

#ifdef CCARGO_DEBUG
void Logger::log_debug(const std::string& inMessage, bool inWriteToLogfile, const std::source_location inLocation)
{
    DEBUG_LOG(0, inMessage, inLocation, inWriteToLogfile);
}
#endif
