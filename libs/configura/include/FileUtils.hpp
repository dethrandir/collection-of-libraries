//FileUtils.hpp

#pragma once

#include <unordered_map>
#include <string>
#include <vector>

namespace FileUtils
{

    bool checkFile(const std::string& filePath);
    bool createFile(const std::string& filePath);
    bool saveBackup(const std::string& filePath);
    bool writeConfigFile(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config, const std::string& filePath);
    std::vector<std::string> readFile(const std::string& filePath);
    std::unordered_map<std::string, std::vector<std::string>> parseSections(const std::vector<std::string>& lines);
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> parseLines(const std::unordered_map<std::string, std::vector<std::string>>& parsedSections);


} //namespace FileUtils