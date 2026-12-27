#include "filesystem.hpp"
#include "logger.hpp"
#include <fstream>

static std::filesystem::path sInitialWorkingDirectory{std::filesystem::current_path()};

//////////
// FILE //
//////////

File File::open_file(const std::string& inPath, bool inCreateFile)
{ return File{inPath, (inCreateFile) ? OPEN_OR_CREATE : OPEN, RETURN}; }

File File::create_file(const std::string& inPath, FileOverwriteAction inOverwriteAction)
{ return File{inPath, CREATE, inOverwriteAction}; }

File::File(const std::string& inPath, FileOperation inOperation, FileOverwriteAction inOverwriteAction): path{inPath}
{
    if(inPath.empty())
    {
        _status = ERR_INVALID_PATH;
        return;
    }
    else if(FileSystem::dir_exists(inPath) == OK)
    {
        _status = ERR_FILEPATH_IS_DIRECTORY;
        return;
    }
    else if(FileSystem::file_exists(inPath) == OK)
    {
        if(inOperation == OPEN or inOperation == OPEN_OR_CREATE)
        {
            _status = OK;
            return;
        }
        switch(inOverwriteAction)
        {
        case RETURN:
            path = "";
            _status = ERR_FILE_EXISTS;
            return;
        case RENAME:
        {
            int i{0};
            std::string _path = inPath;
            do { _path = std::format("{}_{}", inPath, ++i); }
            while(std::filesystem::exists(_path));
            path = _path;
            return;
        }
        case REPLACE:
            clear();
            return;
        }
    }
    else if(inOperation == OPEN)
    {
        _status = ERR_FILE_NOT_FOUND;
        path = "";
        return;
    }
    std::ofstream file{inPath};
    file.close();
}

Error File::status() const noexcept
{
    if(path.empty())
        { return ERR_EMPTY; }
    else if(not std::filesystem::exists(path))
        { return ERR_INVALID_FILE; }
    else if(std::filesystem::is_directory(path))
        { return ERR_FILEPATH_IS_DIRECTORY; }
    return OK;
}

const std::filesystem::path& File::filepath() const noexcept
{ return path; }

bool File::exists() const noexcept
{ return not path.empty() and std::filesystem::exists(path) and not std::filesystem::is_directory(path); }

void File::remove()
{
    std::filesystem::remove(path);
    _status = ERR_INVALID_FILE;
}

Error File::clear()
{ return write(""); }

Error File::read(std::string& outData)
{
    std::ifstream file{path};
    if(not file.is_open())
        { return FAILED; }
    std::ostringstream _stream{};
    _stream << file.rdbuf();
    file.close();
    outData = _stream.str();
    return OK;
}

Error File::write(const std::string& inData)
{
    std::ofstream file{path};
    if(not file.is_open())
        { return FAILED; }
    file << inData.data();
    file.close();
    return OK;
}

Error File::append(const std::string& inData)
{
    std::fstream file{path, std::fstream::out | std::fstream::app};
    if(not file.is_open())
        { return FAILED; }
    file << inData.data();
    file.close();
    return OK;
}

///////////////
// DIRECTORY //
///////////////

Directory Directory::open_directory(const std::string& inPath, bool inCreateNewDirIfNecessary)
{ return Directory(inPath, true, inCreateNewDirIfNecessary); }

Directory Directory::create_directory(const std::string& inPath)
{ return Directory(inPath, false, false); }

Directory::Directory(const std::string& inPath, bool inIsActionOpen, bool inCreateOnOpenBad): path{inPath}
{
    if(inPath.empty())
    {
        _status = ERR_INVALID_PATH;
        return;
    }
    else if(FileSystem::file_exists(inPath) == OK)
    {
        _status = ERR_DIRPATH_IS_FILE;
        return;
    }
    else if(FileSystem::dir_exists(inPath) == OK)
    {
        _status = (inIsActionOpen) ? OK : ERR_ALREADY_EXISTS;
        return;
    }
    else if(inIsActionOpen and not inCreateOnOpenBad)
    {
        _status = ERR_FILE_NOT_FOUND;
        path = "";
        return;
    }
    std::filesystem::create_directory(path);
}

Error Directory::status() const noexcept
{ return _status; }

const std::filesystem::path Directory::dirpath() const noexcept
{ return path; }

bool Directory::exists() const noexcept
{ return not path.empty() and std::filesystem::exists(path) and std::filesystem::is_directory(path); }

Error Directory::remove(bool inFailIfNotEmpty)
{
    if(_status != OK)
        { return _status; }
    else if(not std::filesystem::is_empty(path))
        { return ERR_DIRECTORY_NOT_EMPTY; }
    std::filesystem::remove(path);
    _status = ERR_INVALID_DIR;
    return OK;
}

File Directory::create_file(const std::string& inRelativePath, FileOverwriteAction inOverwriteAction)
{ return File::create_file(path.string() + inRelativePath, inOverwriteAction); }

File Directory::open_file(const std::string& inRelativePath, bool inCreateNewFileIfNecessary)
{ return File::open_file(path.string() + inRelativePath, inCreateNewFileIfNecessary); }

File Directory::find_file(const std::string& inRelativePath)
{
    if(status() != OK)
        { return {}; }
    for(const auto& dir_entry : std::filesystem::directory_iterator{path})
    {
        if(dir_entry.exists() and
            not dir_entry.is_directory() and
            dir_entry.path().filename() == std::filesystem::path{inRelativePath}.filename())
        {
            Logger::log_debug("found file " + inRelativePath);
            return File::open_file(dir_entry.path());
        }
    }
    Logger::log(std::format("unable to find {}/{}", path, inRelativePath));
    return File{};
}


std::vector<File> Directory::find_files_by_extension(const std::string& inExtension)
{
    std::vector<File> _output{};
    if(status() == OK)
    {
        std::string _extension{inExtension};
        if(not _extension.starts_with("."))
            { _extension = "." + inExtension; }
        for(const auto& dir_entry : std::filesystem::directory_iterator{path})
        {
            if(dir_entry.exists() and
                not dir_entry.is_directory() and
                dir_entry.path().filename().string().ends_with(_extension))
            {
                Logger::log_debug("found file " + dir_entry.path().string());
                _output.push_back(File::open_file(dir_entry.path()));
            }
        }
    }
    return _output;
}

////////////////
// FILESYSTEM //
////////////////

Error FileSystem::file_exists(const std::string& inPath)
{
    if(std::filesystem::exists(inPath))
    {
        if(std::filesystem::is_directory(inPath))
            { return ERR_FILEPATH_IS_DIRECTORY; }
        return OK;
    }
    return ERR_FILE_NOT_FOUND;
}

Error FileSystem::dir_exists(const std::string& inPath)
{
    switch(file_exists(inPath))
    {
    case ERR_FILE_NOT_FOUND:
        return ERR_DIR_NOT_FOUND;
    case ERR_FILEPATH_IS_DIRECTORY:
        return OK;
    case OK:
        return ERR_DIRPATH_IS_FILE;
    default:
        return FAILED;
    }
}

File FileSystem::try_find_file_in_dir(const std::string& inFile, const std::string& inDir)
{
    if(dir_exists(inDir) != OK)
        { return File{}; }
    for(const auto& dir_entry : std::filesystem::directory_iterator{inDir})
    {
        if(dir_entry.exists() and
            not dir_entry.is_directory() and
            dir_entry.path().filename() == std::filesystem::path{inFile}.filename())
        {
            Logger::log_debug("found file " + inFile);
            return File::open_file(dir_entry.path());
        }
    }
    Logger::log(std::format("unable to find ", inDir, inFile));
    return File{};
}

const std::filesystem::path& FileSystem::initial_working_directory()
{ return sInitialWorkingDirectory; }
