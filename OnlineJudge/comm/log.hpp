#pragma once

#include <string>
#include <iostream>

#include "util.hpp"

namespace ns_log
{
    using namespace ns_util;
    enum
    {
        INFO,
        DEBUG,
        WARNING,
        ERROR,
        FATAL
    };

    inline std::ostream &Log(const std::string &level, const std::string &filename, const int line)
    {
        std::string message = "[";
        message += level;
        message += "]";

        message += "[";
        message += filename;
        message += "]";

        message += "[";
        message += std::to_string(line);
        message += "]";

        message += "[";
        message += TimeUtil::GetTimeStamp();
        message += "]";

        std::cout<<message;
        return std::cout;
    }

    #define LOG(level) Log(#level,__FILE__,__LINE__)
}