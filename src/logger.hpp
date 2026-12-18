#ifndef CCARGO_LOG_H
#define CCARGO_LOG_H

#include "error.hpp"
#include <string>

namespace Logger
{
	inline constinit const char
		*DEFAULT_LOGFILE_PATH{"ccargo_log"},
		*LABEL_NOTIF{"(NOTIFICATION)"},
		*LABEL_WARNING{"(WARNING)"},
		*LABEL_ERROR{"(ERROR)"},
		*LABEL_DEBUG{"(DEBUG)"};

	enum LogLevel: unsigned short
	{
		NOTIFICATION=0,
		WARNING=1,
		ERROR=2,
		DEBUG=3,
	};

	enum FileOverwriteType
	{
		REPLACE, // Overwrite the file if it exists
		RENAME,  // Rename the file if it exists
		RETURN,  // Do nothing (and usually return 'false')
	};

	const std::string& get_logfile_path();
	Error try_set_logfile_path(std::string inPath, FileOverwriteType inOverwriteType) noexcept;
	void log(const std::string& inMessage, LogLevel inLevel = NOTIFICATION, bool inWriteToLogfile = true);
};

#endif // CCARGO_LOG_H