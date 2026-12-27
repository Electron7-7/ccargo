#ifndef CCARGO_FILESYSTEM_H
#define CCARGO_FILESYSTEM_H

#include "error.hpp"
#include "core.hpp"
#include <filesystem>
#include <vector>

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

class Directory
{
public:
    static Directory open_directory(const std::string& inPath, bool inCreateNewDirIfNecessary = false);
    static Directory create_directory(const std::string& inPath);

    Directory() = default;
    Directory(Error inErrCode): _status{inErrCode} {}

    Error status() const noexcept;
    const std::filesystem::path dirpath() const noexcept;
    bool exists() const noexcept;
    Error remove(bool inFailIfNotEmpty = true);
    File create_file(const std::string& inRelativePath, FileOverwriteAction inOverwriteAction = RETURN);
    File open_file(const std::string& inRelativePath, bool inCreateNewFileIfNecessary = false);
    File find_file(const std::string& inRelativePath);

    template<CCargo::String_t... Extensions>
        std::vector<File> find_files_by_extensions(Extensions... inExtensions)
        {
            std::vector<File> _out{};
            for(const auto& extension : {inExtensions...})
                { _out.append_range(find_files_by_extension(extension)); }
            return _out;
        }

private:
    Directory(const std::string& inPath, bool inIsActionOpen, bool inCreateOnOpenBad);

    std::filesystem::path path{};
    Error _status{FAILED};

    std::vector<File> find_files_by_extension(const std::string& inExtension);
};

struct FileSystem
{
    static File try_find_file_in_dir(const std::string& inFileName, const std::string& inDirectory = "./");
    static Error file_exists(const std::string& inPath);
    static Error dir_exists(const std::string& inPath);
    static const std::filesystem::path& initial_working_directory();
};

#endif // CCARGO_FILESYSTEM_H
