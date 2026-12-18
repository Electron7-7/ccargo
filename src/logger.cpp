#include "logger.hpp"
#include "time.hpp"
#include "filesystem.hpp"
#include <print>

static std::filesystem::path logfile_path{Logger::DEFAULT_LOGFILE_PATH};
static std::string logfile_path_str{Logger::DEFAULT_LOGFILE_PATH};
static const char* const labels[4]
{
    Logger::LABEL_NOTIF,
    Logger::LABEL_WARNING,
    Logger::LABEL_ERROR,
    Logger::LABEL_DEBUG
};


const std::string& Logger::get_logfile_path()
{
    if(logfile_path.empty())
        { try_set_logfile_path(DEFAULT_LOGFILE_PATH, REPLACE); }
    logfile_path_str = logfile_path.string();
    return logfile_path_str;
}

Error Logger::try_set_logfile_path(std::string inPath, FileOverwriteType inOverwriteType) noexcept
{
    if(inPath.empty())
        { return ERR_INVALID_FILE; }
    std::filesystem::path _path{inPath};
    if(std::filesystem::exists(_path))
    {
        int i{0};
        switch(inOverwriteType)
        {
        case RETURN:
            return ERR_FILE_EXISTS;
        case RENAME:
            do { _path = std::format("{}_{}", inPath, ++i); }
            while(std::filesystem::exists(_path));
            break;
        case REPLACE:
            break;
        }
    }
    logfile_path = _path;
    logfile_path_str = _path.string();
    return OK;
}

void Logger::log(const std::string& inMessage, LogLevel inLevel, bool inWriteToLogfile)
{
    if((unsigned short)inLevel > 3)
    {
        log(std::format("Received invalid LogLevel value ({}) for log message '{}'. It will be changed to LogLevel::ERROR", (unsigned short)inLevel, inMessage));
        inLevel = ERROR;
    }
    std::println("{} {}", labels[inLevel], inMessage);
    if(not inWriteToLogfile)
        { return; }
 
    File file{logfile_path};
    if(not file.is_ok() or
        file.append(std::format("[{}] {} {}\n", Runtime::CurrentFormatted(), labels[inLevel], inMessage).data()) != OK)
    {
        log(std::format("Logfile '{}' failed to open!", logfile_path), ERROR, false);
        try_set_logfile_path(DEFAULT_LOGFILE_PATH, REPLACE);
        return;
    }
}