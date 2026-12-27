#include "builder.hpp"
#include "registry.hpp"
#include "filesystem.hpp"
#include "toml/toml.hpp"

struct Target
{
    std::string name{};
    toml::table table{};
};

using namespace CCargo;

using CommandFunction_t = Error(*)(const toml::value&);

static RMutex sMutex{};
static toml::value sInput{};
static bool sIsGoodParse{false};
static StringList_t sTargetNames{};
static std::vector<Target> sTargets{};
static Registry<std::string, CommandFunction_t> sBuildCommands{};
static Registry<std::string, toml::value> sDefaultValues{
    {
        {"cpp_source_ext", "cpp"},
        {"c_source_ext", toml::array{"c", "cc"}},
    }
};

Error CCargo::try_parse_config(const std::string& inFilePath)
{
    LOCK_RMUTEX(sMutex);
    auto _value{toml::try_parse(inFilePath)};
    if(not (sIsGoodParse = _value.is_ok()))
    {
        Logger::log("Unable to parse TOML file at: " + inFilePath, Logger::ERROR);
        return FAILED;
    }
    sInput = _value.unwrap();
    const auto& _targets{sInput.at("targets")};
    Directory main_dir{Directory::open_directory("./src")};

    if(_targets.is_empty())
        { return ERR_EMPTY; }
    else if(not main_dir.exists())
        { return ERR_DIR_NOT_FOUND; }

    for(const auto& target : _targets.as_array())
    {
        if(target.is_table())
        {
            Target _target{"", target.as_table()};
            if(_target.table.contains("name")
                and not _target.table.at("name").is_empty()
                and _target.table.at("name").is_string())
                { _target.name = _target.table.at("name").as_string(); }
            else if(_target.table.contains("root")
                and not _target.table.at("root").is_empty()
                and _target.table.at("root").is_string())
            {
                std::filesystem::path _path{_target.table.at("root").as_string()};
                if(_path.has_filename())
                    { _target.name = _path.filename().string(); }
                else
                {
                    bool _ends_with_slash{_path.string().ends_with("/")};
                    auto _last_dir_index{_path.string().find_last_of("/",
                        (_ends_with_slash) ? _path.string().length() - 2 : _path.string().length() - 1)};
                    _target.name = _path.string().substr(_last_dir_index + 1);
                    if(_ends_with_slash and _target.name.length() > 1)
                        { _target.name.pop_back(); }
                }
                Logger::log_debug("target has no name; setting name to root: " + _target.name);
            }
            else
            {
                Logger::log(std::format("Invalid target has no name and no root"), Logger::ERROR);
                continue;
            }
            Logger::log_debug("Found target: " + _target.name);
            sTargets.push_back(_target);
        }
    }

    auto _cpp_source_files{main_dir.find_files_by_extensions("cpp")};

    return OK;
}

StringList_t CCargo::get_target_names()
{ return sTargetNames; }

Error CCargo::build_target(const std::string& inTargetName)
{ return OK; }
