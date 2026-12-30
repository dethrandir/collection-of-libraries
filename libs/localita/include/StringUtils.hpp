#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace StringUtils 
{

    std::string trim(const std::string& s);
    std::string stripQuotesIfWrapped(const std::string& s); 
    void parseLine(const std::string& line, std::unordered_map<std::string, std::string>& locale);
    void parseLines(const std::vector<std::string>& lines, std::unordered_map<std::string, std::string>& locale);

}
