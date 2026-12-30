#pragma once

#include <string>
#include <filesystem>
#include <fstream>
#include <vector>
#include <unordered_map>

namespace ConfigUtils
{
    bool checkConfigFileExists(const std::string& path);
    bool createConfigFile(const std::string& path);
    std::unordered_map<std::string, std::string> LoadConfig(const std::string& configFilePath);
    bool SaveConfig(const std::string& configFilePath, const std::unordered_map<std::string, std::string>& configData);
    std::vector<std::string> GetConfigKeys(const std::unordered_map<std::string, std::string>& configData);
    std::string GetConfigValue(const std::unordered_map<std::string, std::string>& configData, const std::string& key);
} // namespace ConfigUtils