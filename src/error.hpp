#ifndef CCARGO_ERROR_H
#define CCARGO_ERROR_H

enum Error: int
{
	OK=0,
	FAILED,
	ERR_FILE_EXISTS,
	ERR_NOT_FOUND,
	ERR_ALREADY_EXISTS,
	ERR_NULLPTR,
	ERR_INVALID_PATH,
	ERR_INVALID_FILE,
	ERR_INVALID_DIR,
	ERR_FILEPATH_IS_DIRECTORY,
	ERR_DIRPATH_IS_FILE,
    ERR_DIRECTORY_NOT_EMPTY,
	ERR_FILE_NOT_FOUND,
	ERR_DIR_NOT_FOUND,
	ERR_EMPTY,
};

#define Case(ERROR, MESSAGE) \
    case ERROR: return #ERROR" (" MESSAGE ")";

inline const char* get_error_message(Error error)
{
    switch(error)
    {
    default: return "well, congrats, you've managed to royally fuck up the error-printing function (you probably just passed it a raw ushort value instead of an Error enum value... somehow)";
    case OK: return "OK";
    Case(FAILED, "generic/default error")
    Case(ERR_FILE_EXISTS, "file already exists")
    Case(ERR_NOT_FOUND, "unable to find requested data")
    Case(ERR_ALREADY_EXISTS, "attempted to clobber existing data")
    Case(ERR_NULLPTR, "generic error for 'nullptr' pointer")
    Case(ERR_INVALID_PATH, "invalid filepath (e.g. an empty string)")
    Case(ERR_INVALID_FILE, "file does not exist")
    Case(ERR_INVALID_DIR, "directory does not exist")
    Case(ERR_FILEPATH_IS_DIRECTORY, "requested file but given path is a directory instead")
    Case(ERR_DIRECTORY_NOT_EMPTY, "given directory is not empty (mainly thrown when attempting to delete a non-empty directory)")
    Case(ERR_DIRPATH_IS_FILE, "requested directory but given path is a file instead")
    Case(ERR_FILE_NOT_FOUND, "unable to find requested file")
    Case(ERR_DIR_NOT_FOUND, "unable to find requested directory")
    Case(ERR_EMPTY, "generic error for empty data")
    }
}

#undef Case

#endif // CCARGO_ERROR_H
