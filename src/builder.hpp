#ifndef CCARGO_BUILDER_H
#define CCARGO_BUILDER_H

#include "core.hpp"
#include "logger.hpp"

namespace CCargo
{
    inline constinit const char* DEFAULT_CONFIG_PATH{"./CCargo.toml"};

    Error try_parse_config(const std::string& inFilePath = DEFAULT_CONFIG_PATH);
    StringList_t get_target_names();
    Error build_target(const std::string& inTargetName);

    template<String_t... Args>
        Error build_targets(Args... inTargetNames)
        {
            for(const auto& target_name : {inTargetNames...})
            {
                if(Error _status{Logger::log_status(build_target(target_name))}; _status != OK)
                    { return _status; }
            }
            return OK;
        }
};

#endif // CCARGO_BUILDER_H
