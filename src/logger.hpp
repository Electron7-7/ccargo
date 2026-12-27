#ifndef CCARGO_LOG_H
#define CCARGO_LOG_H

#include "error.hpp"
#include <string>

#ifdef CCARGO_DEBUG
#	include <source_location>
#endif

namespace Logger
{
	inline constexpr const char
#ifdef CCARGO_DEBUG
		*DEFAULT_LOGFILE_PATH{"ccargo_debug_log"},
#else
		*DEFAULT_LOGFILE_PATH{"ccargo_log"},
#endif
		*LABEL_NOTIF{"(NOTIFICATION)"},
		*LABEL_WARNING{"(WARNING)"},
		*LABEL_ERROR{"(ERROR)"},
		*LABEL_DEBUG{"(DEBUG)"};

	enum LogLevel: unsigned short
	{
		NOTIFICATION=1,
		WARNING=2,
		ERROR=3,
	};

	std::string get_logfile_path();
	Error try_set_logfile_path(const std::string& inPath) noexcept;
	void log_raw(const std::string& inMessage, bool inWriteToLogFile);

#ifdef CCARGO_DEBUG
	void log(const std::string& inMessage, LogLevel inLevel = NOTIFICATION, bool inWriteToLogfile = true, const std::source_location inLocation = std::source_location::current());
    Error log_status(Error inStatus, bool inOnlyLogErrors = true, bool inWriteToLogfile = true, const std::source_location inLocation = std::source_location::current());
	void log_debug(const std::string& inMessage, bool inWriteToLogFile = true, const std::source_location inLocation = std::source_location::current());
#else
    void log(const std::string& inMessage, LogLevel inLevel = NOTIFICATION, bool inWriteToLogfile = true);
    Error log_status(Error inStatus, bool inOnlyLogErrors = true, bool inWriteToLogfile = true);
	inline void log_debug(const std::string& inMessage, bool inWriteToLogFile = true) {}
#endif
};

#endif // CCARGO_LOG_H
