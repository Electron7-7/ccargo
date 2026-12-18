#ifndef CCARGO_FILESYSTEM_H
#define CCARGO_FILESYSTEM_H

#include "result.hpp"
#include <filesystem>
#include <fstream>

class File
{
public:
    File() = default;
    File(const std::string& inPath, bool inCreateNewFile = true):
        path{inPath}
    {
        if(not exists() and inCreateNewFile)
        {
            std::ofstream file{path};
            if(file.is_open())
                { file.close(); }
        }
    }

    Error status() const noexcept
    {
        if(path.empty())
            { return ERR_EMPTY; }
        else if(not std::filesystem::exists(path))
            { return ERR_INVALID_FILE; }
        return OK;
    }

    bool exists() const noexcept
    { return status() == OK; }

    void remove()
    { std::filesystem::remove(path); }

    Error clear()
    { return write(""); }

    Error read(std::string& outData)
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

    Error write(const std::string& inData)
    {
        std::ofstream file{path};
        if(not file.is_open())
            { return FAILED; }
        file << inData.data();
        file.close();
        return OK;
    }

    Error append(const std::string& inData)
    {
        std::fstream file{path, std::fstream::out | std::fstream::app};
        if(not file.is_open())
            { return FAILED; }
        file << inData.data();
        file.close();
        return OK;
    }

private:
    std::filesystem::path path{};
};

namespace FileSystem
{
    inline Result<File> try_find_file(const std::string& inFile, const std::string& inDir = "./")
    {

        if(not std::filesystem::is_directory(inDir))
            { return ERR_INVALID_DIR; }
        for(const auto& dir_entry 
            : std::filesystem::directory_iterator{inDir})
        {
            if(dir_entry.exists() and
                not dir_entry.is_directory() and
                dir_entry.path().filename() == std::filesystem::path{inFile}.filename())
            { return File{dir_entry.path()}; }
        }
        return ERR_FILE_NOT_FOUND;
    }
};

#endif // CCARGO_FILESYSTEM_H