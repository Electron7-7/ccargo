#include "logger.hpp"
#include "time.hpp"
#include "filesystem.hpp"
#include <print>

static File logfile{};
static const char* const labels[4]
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

#ifdef CCARGO_DEBUG
void Logger::log_debug(const std::string& inMessage, bool inWriteToLogfile, const std::source_location inLocation)
{
    log_raw(std::format("[{} {}] {} {}({}:{}) `{}`: {}",
            Runtime::CurrentDateFormatted(),
            Runtime::CurrentFormatted(),
            labels[0],
            inLocation.file_name(),
            inLocation.column(),
            inLocation.line(),
            inLocation.function_name(),
            inMessage),
        inWriteToLogfile);
}
#endif