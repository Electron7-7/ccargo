#ifndef CCARGO_FILESYSTEM_H
#define CCARGO_FILESYSTEM_H

#include "error.hpp"
#include <filesystem>

enum FileOverwriteAction : ushort
{
    REPLACE, // Overwrite the file if it exists
    RENAME,  // Rename the file if it exists
    RETURN,  // Do nothing (and usually return 'false')
};

class File
{
public:
    static File open_file(const std::string& inPath, bool inCreateNewFileIfNecessary = false);
    static File create_file(const std::string& inPath, FileOverwriteAction inOverwriteAction = RETURN);

    File() = default;
    File(Error inErrCode): _status{inErrCode} {}

    Error status() const noexcept;
    const std::filesystem::path& filepath() const noexcept;
    bool exists() const noexcept;
    void remove();
    Error clear();
    Error read(std::string& outData);
    Error write(const std::string& inData);
    Error append(const std::string& inData);

private:
    enum FileOperation { OPEN, CREATE, OPEN_OR_CREATE };

    File(const std::string& inPath, FileOperation, FileOverwriteAction);

    std::filesystem::path path{};
    Error _status{FAILED};
};

struct FileSystem
{
    static File try_find_file_in_dir(const std::string& inFile, const std::string& inDir = "./");
    static Error file_exists(const std::string& inPath);
    static Error dir_exists(const std::string& inPath);
};

#endif // CCARGO_FILESYSTEM_H