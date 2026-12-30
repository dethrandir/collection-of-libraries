//StringUtils.hpp

#pragma once

#include <string>
#include <unordered_map>

namespace StringUtils
{
    std::string trim(const std::string& str);

    void parseLine(const std::string& line, std::unordered_map<std::string, std::string>& config);
} //namespace StringUtils